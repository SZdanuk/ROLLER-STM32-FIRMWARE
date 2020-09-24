#include "led.h"
#include "main.h"
#include <stdbool.h>




uint8_t led_infra_state(uint8_t state)
{

	switch(state)
	{

		case 0:
		{
			LED_INFRA_OFF;
			infra_blink = 0;
		}
		break;

		case 1:
		{
			LED_INFRA_ON;
			infra_blink = 0;
		}
		break;

		case 2:
		{
			infra_blink = 1;
		}
		break;

		default:
		{

		}
		break;

	}

return infra_blink;
}

uint8_t led_collagen_state(uint8_t state)
{

	switch(state)
	{

		case 0:
		{
			LED_COLLAGEN_OFF;
			collagen_blink = 0;
		}
		break;

		case 1:
		{
			LED_COLLAGEN_ON;
			collagen_blink = 0;
		}
		break;

		case 2:
		{
			collagen_blink = 1;
		}
		break;

		default:
		{

		}
		break;

	}

return collagen_blink;
}

uint8_t led_on_off_state(uint8_t state)
{

	switch(state)
	{

		case 0:
		{
			LED_ON_OFF_OFF;
			on_off_blink = 0;
		}
		break;

		case 1:
		{
			LED_ON_OFF_ON;
			on_off_blink = 0;
		}
		break;

		case 2:
		{
			on_off_blink = 1;
		}
		break;

		default:
		{

		}
		break;

	}

return on_off_blink;
}
