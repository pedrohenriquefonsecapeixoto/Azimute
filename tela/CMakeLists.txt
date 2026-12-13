cmake_minimum_required(VERSION 3.16)

project(Tela LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC_SEARCH_PATHS
    "${CMAKE_CURRENT_SOURCE_DIR}/UI"
)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Tudo vai para a pasta bin da raiz do projeto (junto com a negocio.dll)
set(BIN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../bin")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${BIN_DIR}")

foreach(CONFIG Debug Release RelWithDebInfo MinSizeRel)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CONFIG} "${BIN_DIR}")
endforeach()

option(SO_TELAS "Gera somente a telas.dll (nao precisa da negocio.dll)" OFF)
option(TESTES_GUI "Compila a suite QTest de aceitacao da GUI" OFF)

file(GLOB GUI_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Include/*.h"
)

file(GLOB GUI_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp"
)
list(REMOVE_ITEM GUI_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/main.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/aplicacao.cpp"
)

file(GLOB GUI_FORMS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/UI/*.ui"
)

# telas.dll: todas as telas. Usa só o Qt e as interfaces (Include/I*.h),
# por isso NÃO depende da negocio.dll.
qt_add_library(telas SHARED
    ${GUI_HEADERS}
    ${GUI_SOURCES}
    ${GUI_FORMS}
)
set_target_properties(telas PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)

# Include = cabeçalhos das telas; ../include = interfaces da lógica de negócio
target_include_directories(telas PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Include"
    "${CMAKE_CURRENT_SOURCE_DIR}/../include"
)

target_link_libraries(telas PUBLIC
    Qt6::Widgets
)

if(NOT SO_TELAS)
    # Tela.exe: o main é quem liga as três DLLs.
    if(NOT EXISTS "${BIN_DIR}/negocio.dll")
        message(FATAL_ERROR "Não encontrei bin/negocio.dll (rode mingw32-make dll_negocio)")
    endif()

    qt_add_executable(Tela
        "${CMAKE_CURRENT_SOURCE_DIR}/Source/main.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/Source/aplicacao.cpp"
    )
    set_target_properties(Tela PROPERTIES WIN32_EXECUTABLE TRUE)
    target_include_directories(Tela PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../banco/include")

    # O MinGW linka direto na DLL, não precisa do libnegocio.dll.a
    target_link_libraries(Tela PRIVATE
        telas
        "${BIN_DIR}/negocio.dll"
        "${BIN_DIR}/banco.dll"
    )

    if(TESTES_GUI)
        enable_testing()
        find_package(Qt6 REQUIRED COMPONENTS Test)
        qt_add_executable(aceitacao_gui
            "${CMAKE_CURRENT_SOURCE_DIR}/../test/gui/aceitacao_gui.cpp"
            "${CMAKE_CURRENT_SOURCE_DIR}/Source/aplicacao.cpp"
        )
        target_include_directories(aceitacao_gui PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../banco/include")
        target_link_libraries(aceitacao_gui PRIVATE
            telas Qt6::Test "${BIN_DIR}/negocio.dll" "${BIN_DIR}/banco.dll"
        )
        add_test(NAME aceitacao_gui COMMAND aceitacao_gui
            -o "${CMAKE_CURRENT_BINARY_DIR}/resultado-qtest.txt,txt"
        )
        set_tests_properties(aceitacao_gui PROPERTIES TIMEOUT 90)
    endif()
endif()
