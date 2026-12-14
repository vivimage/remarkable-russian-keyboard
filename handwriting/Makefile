XOVI_REPO ?= ../../xovi
CC_AARCH64 ?= aarch64-linux-gnu-gcc
CFLAGS = -D_GNU_SOURCE -fPIC -O2 -Wall -Wextra
name = russian-handwriting
BUILD = build-aarch64

.PHONY: all clean
all: $(name)-aarch64.so

$(BUILD)/xovi.c $(BUILD)/xovi.h: $(name).xovi
	mkdir -p $(BUILD)
	python3 $(XOVI_REPO)/util/xovigen.py -a aarch64 -o $(BUILD)/xovi.c -H $(BUILD)/xovi.h $<

$(name)-aarch64.so: main.c $(BUILD)/xovi.c $(BUILD)/xovi.h
	$(CC_AARCH64) $(CFLAGS) -shared -I$(BUILD) -o $@ main.c $(BUILD)/xovi.c

clean:
	rm -rf $(BUILD) $(name)-aarch64.so
