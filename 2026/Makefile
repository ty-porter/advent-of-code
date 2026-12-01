ifeq ($(origin CXX),default)
CXX = clang++
endif
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
RUNNER = build/runner.exe
GEN = days.gen.hpp

ifeq ($(OS),Windows_NT)
MKDIR = cmd /c mkdir
RM_RUNNER = cmd /c if exist $(subst /,\,$(RUNNER)) del $(subst /,\,$(RUNNER))
else
MKDIR = mkdir
RM_RUNNER = rm -f $(RUNNER)
endif

# --- Day discovery ---
ALL_DAYS := 01 02 03 04 05 06 07 08 09 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25
DAYS := $(sort $(wildcard [0-9][0-9]))
NEXT := $(firstword $(filter-out $(DAYS),$(ALL_DAYS)))

define NL


endef

# Generated header: includes + DAYS map built from the day folders on disk.
GEN_BODY := $(foreach d,$(DAYS),#include "$(d)/solution.hpp"$(NL))$(NL)const std::map<int, std::function<void()>> DAYS = {$(NL)$(foreach d,$(DAYS),  {$(patsubst 0%,%,$(d)), []() { day$(d)::run(); }},$(NL))};
ifneq ($(if $(wildcard $(GEN)),$(file <$(GEN))),$(GEN_BODY))
$(file >$(GEN),$(GEN_BODY))
endif

.PHONY: help build run new scaffold clean

help:
	$(info Usage:)
	$(info $(NULL)  make new          - Generate a new solution from template)
	$(info $(NULL)  make build        - Build solution runner)
	$(info $(NULL)  make run          - Run all solutions with benchmarking)
	$(info $(NULL)  make run DAY=N    - Run specific day N with benchmarking)
	$(info $(NULL)  make clean        - Clean build artifacts)
	@

$(RUNNER): main.cpp $(GEN) $(wildcard common/*.hpp) $(wildcard [0-9][0-9]/solution.hpp)
	$(CXX) $(CXXFLAGS) -Icommon main.cpp -o $(RUNNER)

build: $(RUNNER)

run: $(RUNNER)
	$(RUNNER) $(DAY)

# Two steps: the directory must exist before $(file) can write into it, and
# make expands every line of a recipe before running any of them.
new:
	$(MKDIR) $(NEXT)
	$(MAKE) --no-print-directory scaffold NEXT=$(NEXT)

scaffold:
	$(file >$(NEXT)/solution.hpp,$(subst {{DAY}},$(NEXT),$(file <solution.hpp.tpl)))
	$(file >$(NEXT)/prompt.txt)
	$(info AoC 2026 Day $(NEXT) created! Good luck!)
	@

clean:
	$(RM_RUNNER)
