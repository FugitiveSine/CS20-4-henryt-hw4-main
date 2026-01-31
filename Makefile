CXX=g++
CXXFLAGS=-std=c++17

SRCDIR=src
BUILDDIR=build
BINDIR=bin
INCLUDEDIR=include

SRCS=$(shell find $(SRCDIR) -name "*.cpp")
OBJS=$(SRCS:$(SRCDIR)/%.cpp=$(BUILDDIR)/%.o)
DEPS=$(OBJS:.o=.d)

TARGET=$(BINDIR)/main

$(TARGET): $(OBJS)
	@mkdir -p $(BINDIR)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -I $(INCLUDEDIR) -MMD -c -o $@ $<

.PHONY: clean run all

all: $(TARGET)

clean:
	rm -rf $(BUILDDIR) $(BINDIR)

run: $(TARGET)
	$(TARGET) scripts/

-include $(DEPS)