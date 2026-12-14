XOVI_REPO ?= ../../xovi
# aarch64 (Paper Pro, Move, Paper Pure) or arm32 (rM1, rM2)
XOVI_ARCH ?= aarch64
CC ?= gcc
CFLAGS += -D_GNU_SOURCE -fPIC -O2 -Wall -Wextra
name = russian-handwriting
BUILD = build-$(XOVI_ARCH)

.PHONY: all clean
all: $(name).so

$(BUILD)/xovi.c $(BUILD)/xovi.h: $(name).xovi
	mkdir -p $(BUILD)
	python3 $(XOVI_REPO)/util/xovigen.py -a $(XOVI_ARCH) -o $(BUILD)/xovi.c -H $(BUILD)/xovi.h $<

$(name).so: main.c $(BUILD)/xovi.c $(BUILD)/xovi.h
	$(CC) $(CFLAGS) -shared -I$(BUILD) -o $@ main.c $(BUILD)/xovi.c

clean:
	rm -rf build-* $(name).so
