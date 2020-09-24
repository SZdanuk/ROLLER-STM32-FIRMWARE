#include "led.h"
#include "main.h"
#include <stdbool.h>




uint8_t led_infra_state(int state)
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
			/*
			if(global_blink == 1)
			{

				if(i>50)
				{
					LED_INFRA_BLINK;
					i = 0;
				}

			}
			i++;
			*/
		}
		break;

	}

return infra_blink;
}
/*
void led_infra_blink(bool state)
{
	static uint8_t i = 0;

	if(state == true)
	{
		if(i > 50)
		{
			LED_INFRA_BLINK;
			i = 0;
		}
	i++;
	}
}
*/
