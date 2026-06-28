# Makefile for cpp-move-semantics-and-variadics
#
# Targets:
#   make        compile every src/*.cpp into bin/
#   make run    compile, then run each program in order with a banner
#   make clean  remove bin/
#
# Requires a C++23 compiler. Written and tested with g++ 13.3.

CXX      ?= g++
CXXFLAGS ?= -std=c++23 -O2 -Wall -Wextra

SRCS := $(sort $(wildcard src/*.cpp))
BINS := $(patsubst src/%.cpp,bin/%,$(SRCS))

.PHONY: all run clean

all: $(BINS)

bin/%: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -o $@ $<

run: all
	@for b in $(BINS); do \
	  echo ""; \
	  echo "==================================================================="; \
	  echo "  $$b"; \
	  echo "==================================================================="; \
	  ./$$b; \
	done

clean:
	rm -rf bin
