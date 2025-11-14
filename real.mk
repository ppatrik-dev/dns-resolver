# Makefile

TARGET=dns
SRCDIR=src
INCDIRS=include include/dns include/exceptions
BUILDDIR=build

CXX=g++
CXXFLAGS=-std=c++20 -g -std=c++17 $(addprefix -I,$(INCDIRS)) -MMD -MP

SOURCES=$(wildcard $(SRCDIR)/*.cpp)
OBJECTS=$(patsubst $(SRCDIR)/%.cpp,$(BUILDDIR)/%.o,$(SOURCES))
DEPS=$(OBJECTS:.o=.d)

all: $(BUILDDIR) $(TARGET)

$(BUILDDIR):
	@mkdir -p $@

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp | $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEPS)

.PHONY: rebuild test clean

rebuild:
	$(MAKE) clean
	$(MAKE) $(TARGET)

test: $(TARGET)
	@cd tests && ./test.sh

clean:
	rm -rf $(BUILDDIR) $(TARGET)