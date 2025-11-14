# Top-level BSD wrapper for GNU Make

.PHONY: all clean test rebuild

all:
	@gmake -f real.mk all

rebuild:
	@gmake -f real.mk rebuild

test:
	@gmake -f real.mk test

clean:
	@gmake -f real.mk clean
