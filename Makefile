.PHONY: help routine clean lint format docs run run/cli test test/ai test/core test/cli test/gui
# Crossy
# 	A simple cross-platform game
#
# This is the Makefile for the project.
# It is used to compile the project and run it.
#
# Brought to you by the Serre-Câble team
# (c) 2025, Serre-Câble
# Version 1.0
# MIT License

CC = clang
FLAGS = -Wall -Wextra -Wpedantic -std=c99 -fsanitize=address -g

help:
	@echo "$(shell tput sitm 2>/dev/null || tput sgr0)Crossy Makefile$(shell tput sgr0)"
	@echo ""
	@echo "Usage:"
	@echo "  $(shell tput bold)make$(shell tput sgr0) <command>"
	@echo ""
	@echo "Available commands:"
	@echo "  all:       Compile everything"
	@echo "  run:       Run the game"
	@echo "  run/cli:   Run the CLI version of the game"
	@echo "  docs:      Generate the documentation"
	@echo "  lint:      Run the linters"
	@echo "  clean:     Clean up the codebase"
	@echo "  $(shell tput bold)test:      Run the tests$(shell tput sgr0)"
	@echo "  $(shell tput bold)routine:   Routine checks$(shell tput sgr0) $(shell tput bold; if [ $$(tput colors 2>/dev/null || echo 0) -ge 256 ]; then tput setaf 244; else tput setaf 0; fi)(clean, format, docs, lint)$(shell tput sgr0)"
	@echo ""
	@echo "Available test commands (make test/...):"
	@echo "  test/ai:		Run only the AI tests"
	@echo "  test/core:    	Run only the core tests"
	@echo "  test/cli:  	Run only the CLI tests"
	@echo "  test/gui:    	Run only the GUI tests"
	@echo ""
	@echo "For more information, visit the repository at"
	@echo "  $(shell tput smul)https://gibson.telecomnancy.univ-lorraine.fr/projets/2425/ppii-s6/ppii-s6-grp-29$(shell tput sgr0)"


all: core ai ui

routine: clean format docs lint

clean:
	@echo "Cleaning up the directory..."
	@rm obj/*.o || true
	@rm -r obj/*.dSYM || true

lint:
	@echo "Linting the code..."
	@clang-tidy **/*.c **/*.h

format:
	@echo "Formatting the code..."
	@clang-format -i **/*.c **/*.h

docs:
	@echo "Generating the documentation..."
	@doxygen Doxyfile

# Compilers

core:
	@echo "Compiling the core..."
	$(CC) $(FLAGS) -c -o obj/core.o src/core/core.c

ai:
	@echo "Compiling the AI..."
	$(CC) $(FLAGS) -c -o obj/ai.o src/ai/ai.c

ui: cli gui

cli:
	$(CC) $(FLAGS) -c -o obj/cli_main.o src/ui/cli/main.c
	$(CC) $(FLAGS) -o bin/cli obj/core.o obj/ai.o obj/cli_main.o

gui:
	$(CC) $(FLAGS) -c -o obj/gui_main.o src/ui/gui/main.c
	$(CC) $(FLAGS) -o bin/gui obj/core.o obj/ai.o obj/gui_main.o

# Runners

run:
	@./bin/gui

run/cli:
	@./bin/cli

# Testing

test: test/ai test/core test/cli test/gui

test/ai:
	@echo "Testing the AI..."
	make ai
	$(CC) $(FLAGS) -c -o obj/test_ai.o tests/ai/main.c
	$(CC) $(FLAGS) -o bin/test_ai obj/test_ai.o obj/ai.o
	./bin/test_ai
	make clean

test/core:
	@echo "Testing the core..."
	make core
	$(CC) $(FLAGS) -c -o obj/test_core.o tests/core/main.c
	$(CC) $(FLAGS) -o bin/test_core obj/test_core.o obj/core.o
	./bin/test_core
	make clean

test/cli:
	@echo "Testing the CLI..."
	make core
	make ai
	make cli
	$(CC) $(FLAGS) -c -o obj/test_cli.o tests/ui/cli/main.c
	$(CC) $(FLAGS) -o bin/test_cli obj/test_cli.o obj/core.o obj/ai.o
	./bin/test_cli
	make clean

test/gui:
	@echo "Testing the GUI..."
	make core
	make ai
	make gui
	$(CC) $(FLAGS) -c -o obj/test_gui.o tests/ui/gui/main.c
	$(CC) $(FLAGS) -o bin/test_gui obj/test_gui.o obj/core.o obj/ai.o
	./bin/test_gui
	make clean
