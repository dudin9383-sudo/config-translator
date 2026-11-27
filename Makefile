CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Igenerated -Isrc -I/usr/include/antlr4-runtime
LDFLAGS  := -lantlr4-runtime

ANTLR    := java -jar /usr/local/lib/antlr-4.13.1-complete.jar
GRAMMAR  := grammar/ConfigLang.g4
GEN_DIR  := generated

SRCS     := src/main.cpp src/Translator.cpp src/Value.cpp
GEN_SRCS := $(GEN_DIR)/ConfigLangLexer.cpp $(GEN_DIR)/ConfigLangParser.cpp

TEST_SRCS := tests/test_basic.cpp src/Translator.cpp src/Value.cpp

.PHONY: all grammar build test run clean

all: grammar build

grammar:
	mkdir -p $(GEN_DIR)
	$(ANTLR) -Dlanguage=Cpp -visitor -no-listener -o $(GEN_DIR) $(GRAMMAR)

build: $(SRCS) $(GEN_SRCS)
	$(CXX) $(CXXFLAGS) $^ -o translator $(LDFLAGS)

test: grammar
	$(CXX) $(CXXFLAGS) $(TEST_SRCS) $(GEN_SRCS) -o tests_runner $(LDFLAGS)
	./tests_runner

run: build
	./translator --input tests/examples/server_config.conf --output out.json
	cat out.json

clean:
	rm -rf $(GEN_DIR) translator tests_runner out.json