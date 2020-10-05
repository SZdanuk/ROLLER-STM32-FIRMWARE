#include "buttons.h"
#include "main.h"


bool on_off_button_state()
{

	static uint16_t button_delay = 0;

		if(!button_delay && (BUTTON_CHECK_ON_OFF == PRESSED))
		{

			BUZZER_100ms;

			button_delay = DEBOUNCE_DELAY;

			return 1;

		}
		else if(button_delay && BUTTON_CHECK_ON_OFF == NOT_PRESSED)button_delay++;

		return 0;
}

bool infra_button_state()
{

	static uint16_t button_delay = 0;

		if(!button_delay && (BUTTON_CHECK_INFRA == PRESSED))
		{

			BUZZER_100ms;

			button_delay = DEBOUNCE_DELAY;

			return 1;

		}
		else if(button_delay && BUTTON_CHECK_INFRA == NOT_PRESSED)button_delay++;

		return 0;
}

bool collagen_button_state()
{

	static uint16_t button_delay = 0;

		if(!button_delay && (BUTTON_CHECK_COLLAGEN == PRESSED))
		{

			BUZZER_100ms;

			button_delay = DEBOUNCE_DELAY;

			return 1;

		}
		else if(button_delay && BUTTON_CHECK_COLLAGEN == NOT_PRESSED)button_delay++;

		return 0;
}

bool plus_button_state()
{

	static uint16_t button_delay = 0;

		if(!button_delay && (BUTTON_CHECK_PLUS == PRESSED))
		{

			BUZZER_100ms;

			button_delay = DEBOUNCE_DELAY;

			return 1;

		}
		else if(button_delay && BUTTON_CHECK_PLUS == NOT_PRESSED)button_delay++;

		return 0;
}

bool minus_button_state()
{

	static uint16_t button_delay = 0;

		if(!button_delay && (BUTTON_CHECK_MINUS == PRESSED))
		{

			BUZZER_100ms;

			button_delay = DEBOUNCE_DELAY;

			return 1;

		}
		else if(button_delay && BUTTON_CHECK_MINUS == NOT_PRESSED)button_delay++;

		return 0;
}

bool up_button_state()
{

	static uint16_t button_delay = 0;

		if(!button_delay && (BUTTON_CHECK_UP == PRESSED))
		{

			BUZZER_100ms;

			button_delay = DEBOUNCE_DELAY;

			return 1;

		}
		else if(button_delay && BUTTON_CHECK_UP == NOT_PRESSED)button_delay++;

		return 0;
}

bool down_button_state()
{

	static uint16_t button_delay = 0;

		if(!button_delay && (BUTTON_CHECK_DOWN == PRESSED))
		{

			BUZZER_100ms;

			button_delay = DEBOUNCE_DELAY;

			return 1;

		}
		else if(button_delay && BUTTON_CHECK_DOWN == NOT_PRESSED)button_delay++;

		return 0;
}
