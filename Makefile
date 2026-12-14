CFLAGS ?= -O2 -Wall -Wextra

.PHONY: all clean
all: .build/libwind_json.a

.build/libwind_json.a: .build/wind_json.o
	$(AR) rcs $@ $^

.build/wind_json.o: native/wind_json.c native/wind_json.h
	@mkdir -p .build
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf .build
