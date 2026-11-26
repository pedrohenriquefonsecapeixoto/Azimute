CXX ?= g++
CPPFLAGS += -Iinclude -Isrc/moduloConcre
CXXFLAGS ?= -std=c++14 -Wall -Wextra -pedantic

ifeq ($(OS),Windows_NT)
SHELL := cmd.exe
EXE = .exe
else
EXE =
endif

MODULO = $(wildcard src/moduloConcre/*.cpp)
APP = bin/azimute$(EXE)
UNITARIO = bin/teste_unitario$(EXE)
FUNCIONAL = bin/teste_funcional$(EXE)

build: | bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(wildcard src/*.cpp) $(MODULO) -o $(APP)

run: build
	./$(APP)

build_func: | bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(wildcard test/funcional/*.cpp) $(MODULO) -o $(FUNCIONAL)

run_func: build_func
	./$(FUNCIONAL)

build_unit: | bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(wildcard test/unit/*.cpp) $(MODULO) -o $(UNITARIO)

run_unit: build_unit
	./$(UNITARIO)

all: build build_func build_unit

test: run_func run_unit

bin:
	mkdir bin

clean:
ifeq ($(OS),Windows_NT)
	powershell -NoProfile -NonInteractive -Command "foreach ($$arquivo in @('$(APP)', '$(FUNCIONAL)', '$(UNITARIO)')) { if (Test-Path -LiteralPath $$arquivo) { Remove-Item -LiteralPath $$arquivo -Force -ErrorAction Stop } }"
else
	$(RM) $(APP) $(FUNCIONAL) $(UNITARIO)
endif

.PHONY: all build run build_func run_func build_unit run_unit test clean
