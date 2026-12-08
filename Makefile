CXX ?= g++
CPPFLAGS += -Iinclude -Isrc/moduloConcre
CXXFLAGS ?= -std=c++14 -Wall -Wextra -pedantic

ifeq ($(OS),Windows_NT)
SHELL := cmd.exe
EXE = .exe
LIBPRE =
LIBEXT = .dll
else
EXE =
LIBPRE = lib
LIBEXT = .so
SHARED_FLAGS = -fPIC
LINK_FLAGS = -Wl,-rpath,'$$ORIGIN'
endif

MODULO = $(wildcard src/moduloConcre/*.cpp)
APP = bin/azimute$(EXE)
UNITARIO = bin/teste_unitario$(EXE)
FUNCIONAL = bin/teste_funcional$(EXE)

# --- Arquitetura em camadas (DLLs) ---
NEGOCIO = $(filter-out src/moduloConcre/Menu.cpp,$(MODULO))
DLL_NEGOCIO = bin/$(LIBPRE)negocio$(LIBEXT)
DLL_APP = bin/$(LIBPRE)aplicacao$(LIBEXT)
CAMADAS = $(CPPFLAGS) $(CXXFLAGS) $(SHARED_FLAGS)

dll_negocio: | bin
	$(CXX) $(CAMADAS) -shared $(NEGOCIO) -o $(DLL_NEGOCIO)

dll_app: | bin
	$(CXX) $(CAMADAS) -shared src/moduloConcre/Menu.cpp -o $(DLL_APP)

exe_camadas: dll_app dll_negocio
	$(CXX) $(CAMADAS) src/main.cpp -Lbin -laplicacao -lnegocio $(LINK_FLAGS) -o bin/azimute$(EXE)

unit_camadas: dll_negocio
	$(CXX) $(CAMADAS) $(wildcard test/unit/*.cpp) -Lbin -lnegocio $(LINK_FLAGS) -o bin/teste_unitario$(EXE)

func_camadas: dll_negocio
	$(CXX) $(CAMADAS) $(wildcard test/funcional/*.cpp) -Lbin -lnegocio $(LINK_FLAGS) -o bin/teste_funcional$(EXE)

camadas: exe_camadas unit_camadas func_camadas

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

.PHONY: dll_negocio dll_app exe_camadas unit_camadas func_camadas camadas all build run build_func run_func build_unit run_unit test clean
