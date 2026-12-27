CC ?= gcc
override CFLAGS += -O2 -Wall -Wextra -I.
LDLIBS += -lgpiod -lpthread

GAME_OBJS = main.o game.o scanner.o debounce.o evq.o rt.o latency.o \
            game_fsm.o rules.o ai.o leds.o board_io.o ws2812_spi.o
HWTEST_OBJS = tools/hwtest.o board_io.o ws2812_spi.o
HEADERS = $(wildcard *.h)

# On the Pi (built by Buildroot): the game and the hardware test tool
all: tictactoe tictactoe-hwtest

tictactoe: $(GAME_OBJS)
	$(CC) $(LDFLAGS) -o $@ $(GAME_OBJS) $(LDLIBS)

tictactoe-hwtest: $(HWTEST_OBJS)
	$(CC) $(LDFLAGS) -o $@ $(HWTEST_OBJS) $(LDLIBS)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c -o $@ $<

# On the VM: unit tests T-1, T-2, T-3. Binaries go to /tmp so src stays clean.
HOSTCC = gcc
TESTDIR = /tmp/tictactoe-tests

test:
	mkdir -p $(TESTDIR)
	$(HOSTCC) -O2 -Wall -I. -o $(TESTDIR)/test_fsm tests/test_fsm.c game_fsm.c rules.c ai.c && $(TESTDIR)/test_fsm
	$(HOSTCC) -O2 -Wall -I. -o $(TESTDIR)/test_ai tests/test_ai.c rules.c ai.c && $(TESTDIR)/test_ai
	$(HOSTCC) -O2 -Wall -I. -o $(TESTDIR)/test_ws tests/test_ws.c ws2812_spi.c && $(TESTDIR)/test_ws
	$(HOSTCC) -O2 -Wall -I. -o $(TESTDIR)/test_leds tests/test_leds.c leds.c game_fsm.c rules.c ai.c && $(TESTDIR)/test_leds
	$(HOSTCC) -O2 -Wall -I. -o $(TESTDIR)/test_debounce tests/test_debounce.c debounce.c && $(TESTDIR)/test_debounce

clean:
	rm -f *.o tools/*.o tictactoe tictactoe-hwtest

.PHONY: all test clean
