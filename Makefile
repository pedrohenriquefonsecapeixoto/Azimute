CXX ?= g++
ifeq ($(OS),Windows_NT)
QT_ROOT ?= C:/Qt
QT_VERSION ?= 6.11.2
QT_DIR ?= $(QT_ROOT)/$(QT_VERSION)/mingw_64
QT_MINGW_BIN ?= $(QT_ROOT)/Tools/mingw1310_64/bin
CMAKE ?= $(QT_ROOT)/Tools/CMake_64/bin/cmake.exe
CTEST ?= $(QT_ROOT)/Tools/CMake_64/bin/ctest.exe
QT_MINGW_BIN_WIN = $(subst /,\\,$(QT_MINGW_BIN))
CXX := $(QT_MINGW_BIN_WIN)\\g++.exe
export PATH := $(QT_MINGW_BIN);$(PATH)
endif
CPPFLAGS += -Iinclude -Isrc/moduloConcre -Ibanco/include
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

NEGOCIO = $(wildcard src/moduloConcre/*.cpp)
UNITARIO = bin/teste_unitario$(EXE)
FUNCIONAL = bin/teste_funcional$(EXE)

# --- Logica de negocio (DLL) ---
DLL_NEGOCIO = bin/$(LIBPRE)negocio$(LIBEXT)
CAMADAS = $(CPPFLAGS) $(CXXFLAGS) $(SHARED_FLAGS)

dll_negocio: | bin
	$(CXX) $(CAMADAS) -shared $(NEGOCIO) -o $(DLL_NEGOCIO)

# --- Telas (Qt) ---
# telas.dll: so o Qt e as interfaces, nao precisa da negocio.dll.
# Tela.exe: o main liga telas.dll, negocio.dll e banco.dll.
ifeq ($(OS),Windows_NT)
CMAKE_TELA = "$(CMAKE)" -S tela -G "MinGW Makefiles" "-DCMAKE_BUILD_TYPE=Release" "-DCMAKE_PREFIX_PATH=$(QT_DIR)" "-DCMAKE_CXX_COMPILER=$(QT_MINGW_BIN)/g++.exe" "-DCMAKE_MAKE_PROGRAM=$(QT_MINGW_BIN)/mingw32-make.exe"

dll_banco: | bin
	$(CXX) -std=c++17 -Wall -Wextra -shared -Ibanco/include -I"$(QT_DIR)/include" -I"$(QT_DIR)/include/QtCore" -I"$(QT_DIR)/include/QtSql" banco/src/BancoSqlite.cpp -L"$(QT_DIR)/lib" -lQt6Sql -lQt6Core -o bin/banco.dll

dll_telas:
	$(CMAKE_TELA) -B build/telas "-DSO_TELAS=ON"
	"$(CMAKE)" --build build/telas --target telas --parallel 4

build: dll_negocio dll_banco
	$(CMAKE_TELA) -B build/tela "-DSO_TELAS=OFF"
	"$(CMAKE)" --build build/tela --parallel 4

run: build
	set "PATH=$(QT_DIR)/bin;$(QT_MINGW_BIN);%PATH%" && set "QT_PLUGIN_PATH=$(QT_DIR)/plugins" && bin\Tela.exe

.PHONY: runExec
runExec:
	@set "QT_PLUGIN_PATH=%CD%\bin" && set "QT_QPA_PLATFORM_PLUGIN_PATH=%CD%\bin\platforms" && bin\Tela.exe

test_banco: dll_banco
	$(CXX) -std=c++17 -Wall -Wextra -Ibanco/include -I"$(QT_DIR)/include" -I"$(QT_DIR)/include/QtCore" test/banco/funcional_banco.cpp -Lbin -lbanco -L"$(QT_DIR)/lib" -lQt6Core -o bin/teste_banco.exe
	set "PATH=$(QT_DIR)/bin;$(QT_MINGW_BIN);%PATH%" && set "QT_PLUGIN_PATH=$(QT_DIR)/plugins" && bin\teste_banco.exe

test_gui: dll_negocio dll_banco
	$(CMAKE_TELA) -B build/aceitacao "-DSO_TELAS=OFF" "-DTESTES_GUI=ON"
	"$(CMAKE)" --build build/aceitacao --target aceitacao_gui --parallel 4
	set "PATH=$(QT_DIR)/bin;$(QT_MINGW_BIN);%PATH%" && set "QT_PLUGIN_PATH=$(QT_DIR)/plugins" && "$(CTEST)" --test-dir build/aceitacao --output-on-failure -R "^aceitacao_gui$$"
	type build\aceitacao\resultado-qtest.txt
else
dll_telas:
	@echo As telas sao geradas no Windows com o Qt MinGW 64 bits.
	@exit 1

build: dll_negocio

run:
	@echo A tela abre no Windows: mingw32-make run
	@exit 1
endif

# --- Testes ---
unit_camadas: dll_negocio
	$(CXX) $(CAMADAS) $(wildcard test/unit/*.cpp) -Lbin -lnegocio $(LINK_FLAGS) -o $(UNITARIO)

func_camadas: dll_negocio
	$(CXX) $(CAMADAS) $(wildcard test/funcional/*.cpp) -Lbin -lnegocio $(LINK_FLAGS) -o $(FUNCIONAL)

# Roda os dois testes usando a negocio.dll
camadas: unit_camadas func_camadas
	./$(FUNCIONAL)
	./$(UNITARIO)

# Prepara a pasta bin para abrir o Tela.exe com duplo clique:
# copia as DLLs do MinGW e do Qt (windeployqt) e tira a pasta styles.
ifeq ($(OS),Windows_NT)
implantar: build
	powershell -NoProfile -NonInteractive -Command "Copy-Item -LiteralPath '$(QT_MINGW_BIN_WIN)\\libgcc_s_seh-1.dll','$(QT_MINGW_BIN_WIN)\\libstdc++-6.dll','$(QT_MINGW_BIN_WIN)\\libwinpthread-1.dll' -Destination 'bin' -Force"
	"$(QT_DIR)/bin/windeployqt.exe" --no-translations bin/Tela.exe
	powershell -NoProfile -NonInteractive -Command "New-Item -ItemType Directory -Force bin/sqldrivers | Out-Null; Copy-Item -Force -LiteralPath '$(QT_DIR)/bin/Qt6Sql.dll' -Destination 'bin'; Copy-Item -Force -LiteralPath '$(QT_DIR)/plugins/sqldrivers/qsqlite.dll' -Destination 'bin/sqldrivers'"
	powershell -NoProfile -NonInteractive -Command "Remove-Item -LiteralPath 'bin/styles' -Recurse -Force -ErrorAction SilentlyContinue"
else
implantar:
	@echo implantar so se aplica ao Windows.
endif

build_func: | bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(wildcard test/funcional/*.cpp) $(NEGOCIO) -o $(FUNCIONAL)

run_func: build_func
	./$(FUNCIONAL)

build_unit: | bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(wildcard test/unit/*.cpp) $(NEGOCIO) -o $(UNITARIO)

run_unit: build_unit
	./$(UNITARIO)

all: build_func build_unit

test: run_func run_unit

bin:
	mkdir bin

clean:
ifeq ($(OS),Windows_NT)
	powershell -NoProfile -NonInteractive -Command "foreach ($$arquivo in @('$(FUNCIONAL)', '$(UNITARIO)', 'bin/teste_banco.exe')) { if (Test-Path -LiteralPath $$arquivo) { Remove-Item -LiteralPath $$arquivo -Force -ErrorAction Stop } }"
else
	$(RM) $(FUNCIONAL) $(UNITARIO)
endif

.PHONY: dll_negocio dll_telas build run unit_camadas func_camadas camadas implantar build_func run_func build_unit run_unit all test clean
ifeq ($(OS),Windows_NT)
.PHONY: dll_banco test_banco test_gui
endif
