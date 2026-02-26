#include "ch32fun.h"
#include <stdio.h>

#define TICK_MS 10

typedef struct {
	uint8_t led1;
	uint8_t led2;
	uint16_t ms;
} led_step_t;

static const led_step_t pattern_chase[] = {
	{1, 0, 120}, {0, 1, 120}, {1, 0, 120}, {0, 1, 120}, {0, 0, 120}, {1, 1, 300}
};

static const led_step_t pattern_heartbeat[] = {
	{1, 1, 70}, {0, 0, 90}, {1, 1, 70}, {0, 0, 550}
};

static const led_step_t pattern_knight[] = {
	{1, 0, 90}, {1, 1, 90}, {0, 1, 90}, {0, 0, 90}
};

static const led_step_t pattern_siren[] = {
	{1, 0, 40}, {0, 0, 40}, {1, 0, 40}, {0, 0, 40},
	{0, 1, 40}, {0, 0, 40}, {0, 1, 40}, {0, 0, 120}
};

static const char *pattern_name(uint8_t id)
{
	switch (id)
	{
		case 0: return "chase";
		case 1: return "heartbeat";
		case 2: return "knight";
		case 3: return "sparkle";
		case 4: return "siren";
		default: return "unknown";
	}
}

static uint8_t active_low = 1;
static uint8_t pattern_id = 0;
static uint8_t step_id = 0;
static uint16_t hold_ms = 0;
static uint8_t speed_scale = 10;
static uint32_t rng = 0x1a2b3c4d;
static uint8_t sparkle_l1 = 0;
static uint8_t sparkle_l2 = 0;
static uint16_t hb_ticks = 0;
static uint32_t hb_count = 0;

static inline void pc4_write_level(uint8_t high)
{
	if (high) GPIOC->BSHR = (1 << 4);
	else GPIOC->BCR = (1 << 4);
}

static inline void pd0_write_level(uint8_t high)
{
	if (high) GPIOD->BSHR = (1 << 0);
	else GPIOD->BCR = (1 << 0);
}

static void led_apply(uint8_t led1_on, uint8_t led2_on)
{
	uint8_t led1_level = active_low ? (uint8_t)!led1_on : led1_on;
	uint8_t led2_level = active_low ? (uint8_t)!led2_on : led2_on;
	pc4_write_level(led1_level);
	pd0_write_level(led2_level);
}

static uint16_t scaled_ms(uint16_t base)
{
	uint32_t v = (uint32_t)base * (uint32_t)speed_scale;
	v = (v + 5u) / 10u;
	if (v < TICK_MS) v = TICK_MS;
	if (v > 5000u) v = 5000u;
	return (uint16_t)v;
}

static void pattern_reset(void)
{
	step_id = 0;
	hold_ms = 0;
}

static uint8_t prng8(void)
{
	rng ^= rng << 13;
	rng ^= rng >> 17;
	rng ^= rng << 5;
	return (uint8_t)(rng & 0xffu);
}

static void apply_table_step(const led_step_t *steps, uint8_t count)
{
	const led_step_t *st = &steps[step_id % count];
	led_apply(st->led1, st->led2);
	hold_ms = scaled_ms(st->ms);
	step_id = (uint8_t)((step_id + 1u) % count);
}

static void pattern_tick(uint16_t dt_ms)
{
	if (hold_ms > dt_ms)
	{
		hold_ms = (uint16_t)(hold_ms - dt_ms);
		return;
	}

	hold_ms = 0;

	switch (pattern_id)
	{
		case 0:
			apply_table_step(pattern_chase, (uint8_t)(sizeof(pattern_chase) / sizeof(pattern_chase[0])));
			break;
		case 1:
			apply_table_step(pattern_heartbeat, (uint8_t)(sizeof(pattern_heartbeat) / sizeof(pattern_heartbeat[0])));
			break;
		case 2:
			apply_table_step(pattern_knight, (uint8_t)(sizeof(pattern_knight) / sizeof(pattern_knight[0])));
			break;
		case 3:
		{
			uint8_t r = prng8();
			if (r & 0x20) sparkle_l1 ^= 1;
			if (r & 0x80) sparkle_l2 ^= 1;
			led_apply(sparkle_l1, sparkle_l2);
			hold_ms = scaled_ms((uint16_t)(30u + (prng8() & 0x7fu)));
			break;
		}
		case 4:
			apply_table_step(pattern_siren, (uint8_t)(sizeof(pattern_siren) / sizeof(pattern_siren[0])));
			break;
		default:
			pattern_id = 0;
			pattern_reset();
			break;
	}
}

static void print_help(void)
{
	printf("cmd bytes: 0..4=set pattern, n=next, +=faster, -=slower, i=invert, s=status, h=help\\r\\n");
}

static void print_status(void)
{
	printf("status p=%u(%s) speed=%u.%ux active_low=%u\\r\\n",
		(unsigned)pattern_id,
		pattern_name(pattern_id),
		(unsigned)(speed_scale / 10u),
		(unsigned)(speed_scale % 10u),
		(unsigned)active_low);
}

static void uart_handle_byte(uint8_t b)
{
	if (b == 13u || b == 10u) return;

	if (b >= 48u && b <= 52u)
	{
		pattern_id = (uint8_t)(b - 48u);
		pattern_reset();
		printf("ok pattern=%u(%s)\\r\\n", (unsigned)pattern_id, pattern_name(pattern_id));
		return;
	}

	switch (b)
	{
		case 110:
			pattern_id = (uint8_t)((pattern_id + 1u) % 5u);
			pattern_reset();
			printf("ok next=%u(%s)\\r\\n", (unsigned)pattern_id, pattern_name(pattern_id));
			break;
		case 43:
			if (speed_scale > 1u) speed_scale--;
			hold_ms = 0;
			printf("ok speed=%u.%ux\\r\\n", (unsigned)(speed_scale / 10u), (unsigned)(speed_scale % 10u));
			break;
		case 45:
			if (speed_scale < 30u) speed_scale++;
			hold_ms = 0;
			printf("ok speed=%u.%ux\\r\\n", (unsigned)(speed_scale / 10u), (unsigned)(speed_scale % 10u));
			break;
		case 105:
			active_low ^= 1u;
			hold_ms = 0;
			printf("ok active_low=%u\\r\\n", (unsigned)active_low);
			break;
		case 115:
			print_status();
			break;
		case 104:
			print_help();
			break;
		default:
			printf("ignored 0x%02x\\r\\n", (unsigned)b);
			break;
	}
}

static void uart_poll(void)
{
	while (USART1->STATR & USART_FLAG_RXNE)
	{
		uart_handle_byte((uint8_t)(USART1->DATAR & 0xffu));
	}
}

static void io_init(void)
{
	RCC->APB2PCENR |= RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD;

	GPIOC->CFGLR &= ~(0xf << (4 * 4));
	GPIOC->CFGLR |= (GPIO_Speed_10MHz | GPIO_CNF_OUT_PP) << (4 * 4);

	GPIOD->CFGLR &= ~(0xf << (4 * 0));
	GPIOD->CFGLR |= (GPIO_Speed_10MHz | GPIO_CNF_OUT_PP) << (4 * 0);

	GPIOD->CFGLR &= ~(0xf << (4 * 6));
	GPIOD->CFGLR |= (GPIO_CNF_IN_FLOATING << (4 * 6));

	USART1->CTLR1 |= USART_CTLR1_RE;
}

int main(void)
{
	SystemInit();
	Delay_Ms(80);
	io_init();

	printf("\\r\\nled_uart_patterns start\\r\\n");
	printf("pins: LED1=PC4 LED2=PD0 TX=PD5 RX=PD6 baud=115200\\r\\n");
	print_help();
	print_status();

	while (1)
	{
		uart_poll();
		pattern_tick(TICK_MS);

		hb_ticks++;
		if (hb_ticks >= (uint16_t)(1000u / TICK_MS))
		{
			hb_ticks = 0;
			hb_count++;
			printf("hb %lu\\r\\n", hb_count);
		}

		Delay_Ms(TICK_MS);
	}
}
