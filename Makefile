# Copyright (c) 2026 The kido contributors
# SPDX-License-Identifier: Apache-2.0 OR MIT

CC ?= cc
AR ?= ar
PREFIX ?= /usr/local
LIBDIR ?= $(PREFIX)/lib
INCLUDEDIR ?= $(PREFIX)/include
VERSION := 1.0.0

CFLAGS ?= -O2
WARN_FLAGS := -std=c11 -fPIC -Wall -Wextra -Werror

.PHONY: all lib test install clean

all: lib

build:
	mkdir -p build

build/kmtl_shm.o: src/kmtl_shm.c include/kmtl_shm.h | build
	$(CC) $(CFLAGS) $(WARN_FLAGS) -Iinclude -c -o $@ $<

build/libkmtl_shm.a: build/kmtl_shm.o
	$(AR) rcs $@ $<

lib: build/libkmtl_shm.a

build/kmtl_proto_abi_test: tests/kmtl_proto_abi_test.c include/kmtl_proto.h | build
	$(CC) $(CFLAGS) $(WARN_FLAGS) -Iinclude -o $@ $<

build/kmtl_shm_test: tests/kmtl_shm_test.c build/libkmtl_shm.a include/kmtl_shm.h | build
	$(CC) $(CFLAGS) $(WARN_FLAGS) -Iinclude -o $@ tests/kmtl_shm_test.c build/libkmtl_shm.a

test: build/kmtl_proto_abi_test build/kmtl_shm_test
	./build/kmtl_proto_abi_test
	./build/kmtl_shm_test

build/kmtl-proto.pc: kmtl-proto.pc.in | build
	sed -e "s|@PREFIX@|$(PREFIX)|g" \
	    -e "s|@LIBDIR@|$(LIBDIR)|g" \
	    -e "s|@INCLUDEDIR@|$(INCLUDEDIR)|g" \
	    -e "s|@VERSION@|$(VERSION)|g" \
	    $< > $@

install: lib build/kmtl-proto.pc
	install -d "$(DESTDIR)$(INCLUDEDIR)" "$(DESTDIR)$(LIBDIR)/pkgconfig"
	install -m 644 include/kmtl_proto.h "$(DESTDIR)$(INCLUDEDIR)/kmtl_proto.h"
	install -m 644 include/kmtl_shm.h "$(DESTDIR)$(INCLUDEDIR)/kmtl_shm.h"
	install -m 644 build/libkmtl_shm.a "$(DESTDIR)$(LIBDIR)/libkmtl_shm.a"
	install -m 644 build/kmtl-proto.pc "$(DESTDIR)$(LIBDIR)/pkgconfig/kmtl-proto.pc"

clean:
	rm -rf build
