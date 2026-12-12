# Testy jednostkowe firmware'u (host-side)

Testy kompilują **niezmienione** pliki z `ROLLER_STM32_V01/Core/Src` zwykłym `gcc`
na PC i uruchamiają je bez płytki. Sprzęt zastępują atrapy:

| Element | Plik | Co robi |
|---|---|---|
| HAL STM32F0 | `stubs/stm32f0xx_hal.h`, `fakes/fake_hal.c` | GPIO trzyma stan pinów (przyciski ustawiane z testu), timery zapamiętują start/stop, `HAL_Delay` przesuwa wirtualny zegar, `NVIC_SystemReset` może wrócić do testu przez `longjmp` |
| Magistrala I2C (PC14/PC15) | `fakes/i2c_bus_sim.c` | Symulator na poziomie bitów: obserwuje zbocza SCL/SDA generowane przez `user_rtc.c` i odpowiada jak 24LC16B (EEPROM, 8×256 B, ACK polling) oraz RTC typu DS1307 pod 0xD0 |
| Framework | `vendor/unity` | [Unity](https://github.com/ThrowTheSwitch/Unity) v2.6.0 (MIT) |

Dzięki symulatorowi I2C testy EEPROM i motogodzin przechodzą przez prawdziwy
kod bit-bangingu, a nie przez mock funkcji `eeprom_write/read`.

## Uruchomienie

```sh
make -C tests test               # build + wszystkie testy (ASan + UBSan)
make -C tests test KNOWN_BUGS=1  # dodatkowo testy znanych błędów (te nie przechodzą)
make -C tests clean
```

Wymagane tylko `gcc` (lub `clang`) i `make`. Na GitHubie to samo robi
workflow `.github/workflows/host-tests.yml`.

## Co jest pokryte

| Plik testu | Moduł | Zakres |
|---|---|---|
| `test_led.c` | `led.c` | ON / OFF / BLINK, flagi migania, wartości spoza zakresu |
| `test_buttons.c` | `buttons.c` | wykrycie wciśnięcia, debounce (ponowne uzbrojenie po dokładnie 2000 wywołaniach), drgania styków, buzzer |
| `test_display.c` | `display.c` | wzory segmentów dla cyfr, liter i paska postępu, multipleksowanie cyfr, animacja „kręciołka” `*` / `+` |
| `test_eeprom.c` | `eeprom.c` + `user_rtc.c` | zapis/odczyt bajtów i bloków, ACK polling, timeout, sloty pamięci programów (układ wg mapy pamięci), `reset_memory` |
| `test_machine_driver.c` | `machine_driver.c` | `roller_driver` (przekaźniki, kierunek, PWM), `unlinear_time_factor`, parzystość, zapis/odczyt motogodzin, `mtrh_time_update`, `mtrh_display` (z resetem), `pause_and_on_off` (STOP i wznowienie) |
| `test_tim_isr.c` | `tim.c` | przerwanie 5 ms: buzzer 1/2/3×, `display_timer`, multipleksowanie, miganie LED, długie przytrzymanie ON/OFF; TIM16 stoper; TIM14 PWM grzałki infra; TIM3 liczenie motogodzin |
| `test_user_rtc.c` | `user_rtc.c` | ACK/NACK, odczyt MSB-first, `rtc_set` (BCD), `rtc_get_and_display`, rejestry MODER |

`main.c` nie jest kompilowany (zawiera `main()` i nieskończoną pętlę menu);
logika z niego, która da się wydzielić, to kandydat na kolejny krok.

## Testy znanych błędów (`KNOWN_BUG`)

Testy z `KNOWN_BUG` w nazwie opisują, jak kod **powinien** działać. Domyślnie
są raportowane jako `IGNORE`, żeby zestaw był zielony. Po naprawieniu błędu
wystarczy usunąć linijkę `KNOWN_BUG(...)` z testu.

## Dodawanie testu

1. Utwórz `tests/test_<nazwa>.c` z `setUp()`, `tearDown()` i `main()` w stylu Unity.
2. W `setUp()` wywołaj `test_reset_all()` (zeruje atrapy i globalne zmienne z `main.h`).
3. `make -C tests test` sam znajdzie nowy plik.
