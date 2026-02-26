#include "ch32fun.h"
#include <stdio.h>

int main(void)
{
	SystemInit();

	// Ensure RX pin (PD6) is configured as floating input.
	RCC->APB2PCENR |= RCC_APB2Periph_GPIOD;
	GPIOD->CFGLR &= ~(0xf << (4 * 6));
	GPIOD->CFGLR |= (GPIO_CNF_IN_FLOATING << (4 * 6));

	// Enable USART1 receiver in addition to TX configured by ch32fun.
	USART1->CTLR1 |= USART_CTLR1_RE;

	printf("\\r\\nuart_pd5_pd6_diag start\\r\\n");
	printf("baud=115200 tx=PD5 rx=PD6\\r\\n");

	uint32_t hb = 0;
	while (1)
	{
		if (USART1->STATR & USART_FLAG_RXNE)
		{
			uint8_t c = (uint8_t)USART1->DATAR;
			char printable = (c >= 32 && c <= 126) ? (char)c : '.';
			printf("RX 0x%02x %c\\r\\n", c, printable);
		}

		if ((++hb % 80) == 0)
		{
			printf("HB %lu\\r\\n", hb / 80);
		}

		Delay_Ms(10);
	}
}
