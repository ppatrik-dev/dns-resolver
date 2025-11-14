# Top-level BSD wrapper for GNU Make

# Default target
all:
	@echo "Detected BSD make – switching to GNU make (gmake)..."
	@gmake -f real.mk all

# Catch-all for other targets
%:
	@echo "Detected BSD make – switching to GNU make (gmake)..."
	@gmake -f real.mk $@