# ---------------------------------------------------------------------------
# Makefile для config-translator
# Среда: Windows + PowerShell + MSYS2 UCRT64
# Запуск: mingw32-make test
# ---------------------------------------------------------------------------

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra
INCLUDES := -Igenerated -Isrc -Itests -IC:/msys64/ucrt64/include/antlr4-runtime
LDFLAGS  := -LC:/msys64/ucrt64/lib -lantlr4-runtime

ANTLR_JAR := antlr-4.13.1-complete.jar
GRAMMAR   := grammar/ConfigLang.g4
GEN_DIR   := generated

SRCS     := src/main.cpp src/Translator.cpp src/Value.cpp
GEN_SRCS := $(GEN_DIR)/ConfigLangLexer.cpp $(GEN_DIR)/ConfigLangParser.cpp

TEST_SRCS := tests/test_basic.cpp \
             tests/test_arrays.cpp \
             tests/test_dicts.cpp \
             tests/test_consts.cpp \
             tests/test_errors.cpp \
             src/Translator.cpp \
             src/Value.cpp

EXE      := translator.exe
TEST_EXE := tests_runner.exe

.PHONY: all grammar build test run clean

all: grammar build

grammar:
	@if not exist "$(GEN_DIR)" mkdir "$(GEN_DIR)"
	java -jar $(ANTLR_JAR) -Dlanguage=Cpp -visitor -no-listener -o $(GEN_DIR) $(GRAMMAR)

build: $(SRCS) $(GEN_SRCS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $^ -o $(EXE) $(LDFLAGS)

test: grammar
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(TEST_SRCS) $(GEN_SRCS) -o $(TEST_EXE) $(LDFLAGS)
	$(TEST_EXE)

run: build
	$(EXE) --input tests/examples/server_config.conf --output out.json
	type out.json

clean:
	@if exist "$(GEN_DIR)" rmdir /S /Q "$(GEN_DIR)"
	@if exist "$(EXE)" del /Q "$(EXE)"
	@if exist "$(TEST_EXE)" del /Q "$(TEST_EXE)"
	@if exist "out.json" del /Q "out.json"