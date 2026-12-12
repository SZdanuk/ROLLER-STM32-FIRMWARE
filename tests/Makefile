# Host-side unit tests for the ROLLER STM32 firmware.
#
#   make test               build and run every test binary
#   make test KNOWN_BUGS=1  also run the tests that document known bugs (they fail)
#   make clean
#
# Needs only a host C compiler (gcc or clang) and make.

CC      ?= gcc
FW_DIR  := ../ROLLER_STM32_V01/Core
BUILD   := build

INCLUDES := -Istubs -Ifakes -Isupport -Ivendor/unity -I$(FW_DIR)/Inc

# -fcommon: main.h / massage.h define globals in the header (tentative
#           definitions); arm-none-eabi-gcc used to accept that by default.
COMMON_FLAGS := -std=gnu99 -g -O0 -fcommon $(INCLUDES)
COMMON_FLAGS += -fsanitize=address,undefined -fno-omit-frame-pointer
LDFLAGS      := -fsanitize=address,undefined

ifeq ($(KNOWN_BUGS),1)
COMMON_FLAGS += -DRUN_KNOWN_BUGS
endif

# Firmware sources are compiled as-is; their warnings are not ours to fix here.
FW_CFLAGS   := $(COMMON_FLAGS) -w
TEST_CFLAGS := $(COMMON_FLAGS) -Wall -Wextra -Wno-unused-parameter

FW_SRCS := led.c buttons.c display.c machine_driver.c eeprom.c user_rtc.c tim.c gpio.c
FW_OBJS := $(addprefix $(BUILD)/fw/,$(FW_SRCS:.c=.o))

SUPPORT_SRCS := fakes/fake_hal.c fakes/i2c_bus_sim.c support/test_support.c vendor/unity/unity.c
SUPPORT_OBJS := $(addprefix $(BUILD)/,$(SUPPORT_SRCS:.c=.o))

TEST_SRCS := $(wildcard test_*.c)
TEST_BINS := $(addprefix $(BUILD)/,$(TEST_SRCS:.c=))

.PHONY: all test clean
.SECONDARY:
all: $(TEST_BINS)

$(BUILD)/fw/%.o: $(FW_DIR)/Src/%.c $(wildcard $(FW_DIR)/Inc/*.h) stubs/stm32f0xx_hal.h
	@mkdir -p $(dir $@)
	$(CC) $(FW_CFLAGS) -c $< -o $@

$(BUILD)/%.o: %.c $(wildcard fakes/*.h support/*.h stubs/*.h)
	@mkdir -p $(dir $@)
	$(CC) $(TEST_CFLAGS) -c $< -o $@

$(BUILD)/test_%: test_%.c $(FW_OBJS) $(SUPPORT_OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(TEST_CFLAGS) $^ -o $@ $(LDFLAGS) -lm

test: $(TEST_BINS)
	@failed=0; \
	for t in $(TEST_BINS); do \
	  echo "=== $$t"; \
	  ./$$t || failed=1; \
	done; \
	if [ $$failed -ne 0 ]; then echo "SOME TESTS FAILED"; exit 1; fi; \
	echo "ALL TEST BINARIES PASSED"

clean:
	rm -rf $(BUILD)
