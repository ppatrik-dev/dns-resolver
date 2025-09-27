# Makefile

TARGET=dns
SRCDIR=src
INCDIRS=include include/dns include/exceptions
BUILDDIR=build

CXX=g++
CXXFLAGS=-std=c++20 -Wall -Wextra -std=c++17 $(addprefix -I,$(INCDIRS)) -MMD -MP

SOURCES=$(wildcard $(SRCDIR)/*.cpp)
OBJECTS=$(patsubst $(SRCDIR)/%.cpp,$(BUILDDIR)/%.o,$(SOURCES))
DEPS=$(OBJECTS:.o=.d)

all: $(BUILDDIR) $(TARGET)

$(BUILDDIR):
	@mkdir -p $@

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEPS)

.PHONY: test clean

test: $(TARGET)
	cd test/ && ./test.sh

clean:
	rm -rf $(BUILDDIR) $(TARGET)