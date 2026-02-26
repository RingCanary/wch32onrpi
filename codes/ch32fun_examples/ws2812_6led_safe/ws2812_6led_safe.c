#include "ch32fun.h"
#include <stdio.h>
#include <stdint.h>

#define WS2812DMA_IMPLEMENTATION
#define WSGRB
#define WS2812B_RESET_PERIOD 10
#define NR_LEDS 6
#define MAX_BRIGHTNESS 32
#define MIN_VISIBLE_V 72

#include "ws2812b_dma_spi_led_driver.h"
#include "color_utilities.h"

static volatile uint32_t frame = 0;
static volatile uint8_t pattern = 0;

static inline uint8_t scale8(uint8_t v)
{
	return (uint8_t)(((uint16_t)v * (uint16_t)MAX_BRIGHTNESS + 127u) / 255u);
}

static inline uint32_t scale_color(uint32_t c)
{
	uint8_t r = (uint8_t)(c & 0xffu);
	uint8_t g = (uint8_t)((c >> 8) & 0xffu);
	uint8_t b = (uint8_t)((c >> 16) & 0xffu);
	r = scale8(r);
	g = scale8(g);
	b = scale8(b);
	return (uint32_t)r | ((uint32_t)g << 8) | ((uint32_t)b << 16);
}

static inline uint32_t hsv_dim(uint8_t h, uint8_t v)
{
	return scale_color(EHSVtoHEX(h, 255, v));
}

static inline int mirror_dist(int idx)
{
	// For 6 LEDs: pairs (0,5), (1,4), (2,3)
	int d = idx;
	if (d > (NR_LEDS - 1 - d)) d = NR_LEDS - 1 - d;
	return d; // 0,1,2 by distance from nearest end
}

uint32_t WS2812BLEDCallback(int ledno)
{
	if (frame < 3u)
	{
		(void)ledno;
		return 0;
	}

	uint32_t f = frame;
	int d = mirror_dist(ledno);

	switch (pattern)
	{
		case 0: // Mirror rainbow (symmetric from both ends)
		{
			uint8_t hue = (uint8_t)(f * 2u + (uint32_t)d * 42u);
			return hsv_dim(hue, 255);
		}

		case 1: // Center-out pulse (symmetric)
		{
			int step = (int)((f / 18u) % 6u);
			int active_d = (step < 3) ? step : (5 - step); // 0,1,2,2,1,0
			uint8_t v = (d == active_d) ? 255 : (uint8_t)(MIN_VISIBLE_V + 28u * (2 - d));
			return hsv_dim((uint8_t)(24u + (uint32_t)step * 17u), v);
		}

		case 2: // Breathing wave mirrored by distance
		{
			uint8_t w = sintable[(uint8_t)(f * 3u + (uint32_t)d * 64u)];
			uint8_t v = (uint8_t)(MIN_VISIBLE_V + (w >> 1));
			uint8_t hue = (uint8_t)(150u + (uint32_t)d * 18u + (f >> 3));
			return hsv_dim(hue, v);
		}

		default: // Mirrored sparkle ring
		{
			uint8_t seed = rands[(uint8_t)((d * 33 + (int)(f >> 1)) & 0xff)];
			uint8_t tw = (uint8_t)(seed + (uint8_t)(f * 11u));
			if ((tw & 0xe0u) == 0xe0u)
			{
				return hsv_dim((uint8_t)(f + seed), 255);
			}
			return hsv_dim((uint8_t)(205u + d * 14), MIN_VISIBLE_V);
		}
	}
}

int main(void)
{
	SystemInit();
	Delay_Ms(100);

	printf("\r\nws2812_6led_safe start\r\n");
	printf("DATA pin: PC6 (WS2812 DIN), LED_COUNT=%u\r\n", (unsigned)NR_LEDS);
	printf("MAX_BRIGHTNESS=%u/255, MIN_VISIBLE_V=%u\r\n", (unsigned)MAX_BRIGHTNESS, (unsigned)MIN_VISIBLE_V);
	printf("Mode: mirrored patterns (symmetric 0<->5,1<->4,2<->3)\r\n");
	printf("Patterns cycle every ~10s\r\n");

	WS2812BDMAInit();

	while (1)
	{
		while (WS2812BLEDInUse) { }
		WS2812BDMAStart(NR_LEDS);
		Delay_Ms(12);
		frame++;
		if ((frame % 900u) == 0u)
		{
			pattern = (uint8_t)((pattern + 1u) & 0x03u);
			printf("pattern=%u\r\n", (unsigned)pattern);
		}
	}
}
