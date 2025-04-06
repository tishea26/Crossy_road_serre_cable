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


######################################
#              VARIABLES             #
######################################

# Compiler and flags
CC = clang
CFLAGS = -Wall -Wextra -Wpedantic -std=c99 -Isrc/
DEBUGFLAGS = -fsanitize=address -g

# Binary name
PROJECT = crossy
VERSION = 1.0

# Directory structure
SRC_DIR = src
TEST_DIR = tests
OBJ_DIR = obj
BIN_DIR = bin
DOC_DIR = docs

# Source directories
CORE_DIR = $(SRC_DIR)/core
AI_DIR = $(SRC_DIR)/ai
UI_DIR = $(SRC_DIR)/ui
CLI_DIR = $(UI_DIR)/cli
GUI_DIR = $(UI_DIR)/gui

# Test directories
TEST_CORE_DIR = $(TEST_DIR)/core
TEST_AI_DIR = $(TEST_DIR)/ai
TEST_CLI_DIR = $(TEST_DIR)/ui/cli
TEST_GUI_DIR = $(TEST_DIR)/ui/gui

# Test object directories
TESTING_OBJ_DIR = $(OBJ_DIR)/testing
TEST_OBJ_DIR = $(TESTING_OBJ_DIR)/tests
TEST_SRC_OBJ_DIR = $(TESTING_OBJ_DIR)/src

######################################
#             LIBRARIES              #
######################################

# SDL2
ifndef SDL2_CFLAGS
ifeq ($(shell command -v sdl2-config  2>&1 >/dev/null && echo yes || echo no),yes)
SDL2_CFLAGS = $(shell sdl2-config --cflags)
else ifeq ($(shell pkg-config --exists sdl2 && echo yes || echo no),yes)
SDL2_CFLAGS = $(shell pkg-config --cflags sdl2)
else
$(error "SDL2 not found. Please install it or provide the `SDL2_CFLAGS` flag manually.")
endif
endif

ifndef SDL2_LDFLAGS
ifeq ($(shell command -v sdl2-config  2>&1 >/dev/null && echo yes || echo no),yes)
SDL2_LDFLAGS = $(shell sdl2-config --libs)
else ifeq ($(shell pkg-config --exists sdl2 && echo yes || echo no),yes)
SDL2_LDFLAGS = $(shell pkg-config --libs sdl2)
else
$(error "SDL2 not found. Please install it or provide the `SDL2_LDFLAGS` manually.")
endif
endif


######################################
#               CHECKS               #
######################################

# Create necessary directories
$(shell mkdir -p $(OBJ_DIR) $(TEST_OBJ_DIR) $(TEST_SRC_OBJ_DIR) $(BIN_DIR) $(DOC_DIR))

# Build type configuration (debug by default)
BUILD_TYPE ?= debug

ifeq ($(BUILD_TYPE),release)
    CFLAGS += -O3 -DNDEBUG
else
    CFLAGS += $(DEBUGFLAGS)
endif

# Detect platform
UNAME := $(shell uname)
ifeq ($(UNAME), Darwin)
    PLATFORM ?= macos
else ifeq ($(UNAME), Linux)
    PLATFORM ?= linux
else
    PLATFORM ?= windows
endif

ifeq ($(PLATFORM), windows)
	TARGET_EXTENSION = ".exe"
else
	TARGET_EXTENSION = ""
endif

# Version information from git (if available)
GIT_VERSION := $(shell git describe --tags --always 2>/dev/null || echo "unknown")
BUILD_DATE := $(shell date +"%Y-%m-%d")
CFLAGS += -DVERSION=\"$(VERSION)-$(GIT_VERSION)\" -DBUILD_DATE=\"$(BUILD_DATE)\" -DPLATFORM=\"$(PLATFORM)\"

# Add TESTING flag to test objects
TEST_CFLAGS = $(CFLAGS) -DTESTING

# Source files
CORE_SRC = $(wildcard $(CORE_DIR)/*.c) $(wildcard $(CORE_DIR)/**/*.c)
AI_SRC = $(wildcard $(AI_DIR)/*.c) $(wildcard $(AI_DIR)/**/*.c)
CLI_SRC = $(wildcard $(CLI_DIR)/*.c) $(wildcard $(CLI_DIR)/**/*.c)
GUI_SRC = $(wildcard $(GUI_DIR)/*.c) $(wildcard $(GUI_DIR)/**/*.c)

# Object files
CORE_OBJ = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(CORE_SRC))
AI_OBJ = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(AI_SRC))
CLI_OBJ = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(CLI_SRC))
GUI_OBJ = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(GUI_SRC))

# Test source files
TEST_CORE_SRC = $(wildcard $(TEST_CORE_DIR)/*.c)
TEST_AI_SRC = $(wildcard $(TEST_AI_DIR)/*.c)
TEST_CLI_SRC = $(wildcard $(TEST_CLI_DIR)/*.c)
TEST_GUI_SRC = $(wildcard $(TEST_GUI_DIR)/*.c)

# Test object files
TEST_CORE_OBJ = $(patsubst $(TEST_DIR)/%.c,$(TEST_OBJ_DIR)/%.o,$(TEST_CORE_SRC))
TEST_AI_OBJ = $(patsubst $(TEST_DIR)/%.c,$(TEST_OBJ_DIR)/%.o,$(TEST_AI_SRC))
TEST_CLI_OBJ = $(patsubst $(TEST_DIR)/%.c,$(TEST_OBJ_DIR)/%.o,$(TEST_CLI_SRC))
TEST_GUI_OBJ = $(patsubst $(TEST_DIR)/%.c,$(TEST_OBJ_DIR)/%.o,$(TEST_GUI_SRC))

# Source objects compiled with TESTING flag for test builds
TEST_CORE_SRC_OBJ = $(patsubst $(SRC_DIR)/%.c,$(TEST_SRC_OBJ_DIR)/%.o,$(CORE_SRC))
TEST_AI_SRC_OBJ = $(patsubst $(SRC_DIR)/%.c,$(TEST_SRC_OBJ_DIR)/%.o,$(AI_SRC))
TEST_CLI_SRC_OBJ = $(patsubst $(SRC_DIR)/%.c,$(TEST_SRC_OBJ_DIR)/%.o,$(CLI_SRC))
TEST_GUI_SRC_OBJ = $(patsubst $(SRC_DIR)/%.c,$(TEST_SRC_OBJ_DIR)/%.o,$(GUI_SRC))

# Targets
TARGET_PREFIX = $(BIN_DIR)/$(PROJECT)
TARGET_SUFFIX = $(VERSION)-$(GIT_VERSION)-$(PLATFORM)-$(BUILD_TYPE)$(TARGET_EXTENSION)
CLI_TARGET = $(TARGET_PREFIX)-cli-$(TARGET_SUFFIX)
GUI_TARGET = $(TARGET_PREFIX)-gui-$(TARGET_SUFFIX)
TEST_CORE_TARGET = $(TARGET_PREFIX)-test-core-$(TARGET_SUFFIX)
TEST_AI_TARGET = $(TARGET_PREFIX)-test-ai-$(TARGET_SUFFIX)
TEST_CLI_TARGET = $(TARGET_PREFIX)-test-cli-$(TARGET_SUFFIX)
TEST_GUI_TARGET = $(TARGET_PREFIX)-test-gui-$(TARGET_SUFFIX)

######################################
#                HELP                #
######################################

# Default target
.PHONY: all
all: core ai cli gui

# Silent mode toggle
ifndef VERBOSE
    SILENT = @
endif

# Help command
.PHONY: help
help:
	@echo "$(shell tput sitm 2>/dev/null || tput sgr0)Crossy Makefile$(shell tput sgr0)"
	@echo ""
	@echo "Usage:"
	@echo "  $(shell tput bold)make$(shell tput sgr0) <command> [BUILD_TYPE=debug|release] [VERBOSE=1]"
	@echo ""
	@echo "Build types:"
	@echo "  debug:     Build with debug info (default)"
	@echo "  release:   Build optimized version"
	@echo ""
	@echo "Available commands:"
	@echo "  $(shell tput bold)all:        Compile everything$(shell tput sgr0)"
	@echo "  $(shell tput bold)run:        Run the game (GUI)$(shell tput sgr0)"
	@echo "  $(shell tput bold)run/cli:    Run the CLI version$(shell tput sgr0)"
	@echo "  $(shell tput bold)test:       Run all tests$(shell tput sgr0)"
	@echo "  $(shell tput bold)routine:    Run routine checks$(shell tput sgr0) $(shell tput bold; if [ $$(tput colors 2>/dev/null || echo 0) -ge 256 ]; then tput setaf 244; else tput setaf 0; fi)(clean, format, docs, lint)$(shell tput sgr0)"
	@echo ""
	@echo "Available test commands:"
	@echo "  $(shell tput bold)test/ai:     Test AI component$(shell tput sgr0)"
	@echo "  $(shell tput bold)test/core:   Test core component$(shell tput sgr0)"
	@echo "  $(shell tput bold)test/cli:    Test CLI interface$(shell tput sgr0)"
	@echo "  $(shell tput bold)test/gui:    Test GUI interface$(shell tput sgr0)"
	@echo ""
	@echo "Other commands:"
	@echo "  $(shell tput bold)info:         	Show build configuration$(shell tput sgr0)"
	@echo "  $(shell tput bold)docs:			Generate documentation$(shell tput sgr0)"
	@echo "  $(shell tput bold)clean:		Clean build files$(shell tput sgr0)"
	@echo "  $(shell tput bold)clean/all:		Clean everything$(shell tput sgr0)"
	@echo "  $(shell tput bold)lint:			Run linters$(shell tput sgr0)"
	@echo "  $(shell tput bold)lint/tests:		Lint test code$(shell tput sgr0)"
	@echo "  $(shell tput bold)format:		Format code$(shell tput sgr0)"
	@echo "  $(shell tput bold)format/tests: 	Format test code$(shell tput sgr0)"
	@echo ""
	@echo "Current configuration:"
	@echo "  $(shell tput bold)Platform:    $(PLATFORM)$(shell tput sgr0)"
	@echo "  $(shell tput bold)Build type:  $(BUILD_TYPE)$(shell tput sgr0)"
	@echo "  $(shell tput bold)Version:     $(VERSION)-$(GIT_VERSION)$(shell tput sgr0)"
	@echo "  $(shell tput bold)Build date:  $(BUILD_DATE)$(shell tput sgr0)"
	@echo ""
	@echo "For more information, visit the repository at"
	@echo "  $(shell tput smul)https://gibson.telecomnancy.univ-lorraine.fr/projets/2425/ppii-s6/ppii-s6-grp-29$(shell tput sgr0)"

# Info command
.PHONY: info
info:
	@echo "$(shell tput bold)🔍 Build Configuration:$(shell tput sgr0)"
	@echo "  $(shell tput bold)Platform:    $(PLATFORM)$(shell tput sgr0)"
	@echo "  $(shell tput bold)Build type:  $(BUILD_TYPE)$(shell tput sgr0)"
	@echo "  $(shell tput bold)Version:     $(VERSION)-$(GIT_VERSION)$(shell tput sgr0)"
	@echo "  $(shell tput bold)Build date:  $(BUILD_DATE)$(shell tput sgr0)"
	@echo "  $(shell tput bold)Compiler:    $(CC)$(shell tput sgr0)"
	@echo "  $(shell tput bold)CFLAGS:      $(CFLAGS)$(shell tput sgr0)"

######################################
#          ROUTINE UTILITIES         #
######################################

# Routine command
.PHONY: routine
routine: clean format docs lint

# Clean commands
.PHONY: clean clean/all
clean:
	@echo "$(shell tput bold)🧹 Cleaning build files...$(shell tput sgr0)"
	$(SILENT)rm -rf $(OBJ_DIR)

clean/all: clean
	@echo "$(shell tput bold)🧹 Performing deep clean...$(shell tput sgr0)"
	$(SILENT)rm -rf $(BIN_DIR)
	$(SILENT)rm -rf $(DOC_DIR)

# Linting commands
.PHONY: lint lint/tests
lint:
	@echo "$(shell tput bold)🔍 Linting the code...$(shell tput sgr0)"
	$(SILENT)clang-tidy $(CORE_SRC) $(AI_SRC) $(CLI_SRC) $(GUI_SRC)

lint/tests:
	@echo "$(shell tput bold)🧪 Linting the tests...$(shell tput sgr0)"
	$(SILENT)clang-tidy $(TEST_CORE_SRC) $(TEST_AI_SRC) $(TEST_CLI_SRC) $(TEST_GUI_SRC)

# Formatting commands
.PHONY: format format/tests
format:
	@echo "$(shell tput bold)✨ Formatting the code...$(shell tput sgr0)"
	$(SILENT)clang-format -i $(CORE_SRC) $(AI_SRC) $(CLI_SRC) $(GUI_SRC) $(CORE_DIR)/*.h $(AI_DIR)/*.h $(CLI_DIR)/*.h $(GUI_DIR)/*.h || true

format/tests:
	@echo "$(shell tput bold)🧪 Formatting the tests...$(shell tput sgr0)"
	$(SILENT)clang-format -i $(TEST_CORE_SRC) $(TEST_AI_SRC) $(TEST_CLI_SRC) $(TEST_GUI_SRC) $(TEST_CORE_DIR)/*.h $(TEST_AI_DIR)/*.h $(TEST_CLI_DIR)/*.h $(TEST_GUI_DIR)/*.h || true

# Documentation command
.PHONY: docs
docs:
	@echo "$(shell tput bold)📚 Generating the documentation...$(shell tput sgr0)"
	$(SILENT)doxygen Doxyfile



######################################
#             COMPILATION            #
######################################

# Source files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(SILENT)mkdir -p $(dir $@)
	$(SILENT)if [ -n "$(filter $<,$(CORE_SRC))" ]; then \
		echo "$(shell tput bold)🔨 (core) Compiling $<...$(shell tput sgr0)"; \
		$(CC) $(CFLAGS) -MMD -MP -c $< -o $@; \
	elif [ -n "$(filter $<,$(AI_SRC))" ]; then \
		echo "$(shell tput bold)🔨 (ai) Compiling $<...$(shell tput sgr0)"; \
		$(CC) $(CFLAGS) -MMD -MP -c $< -o $@; \
	elif [ -n "$(filter $<,$(CLI_SRC))" ]; then \
		echo "$(shell tput bold)🔨 (cli) Compiling $<...$(shell tput sgr0)"; \
		$(CC) $(CFLAGS) -MMD -MP -c $< -o $@; \
	elif [ -n "$(filter $<,$(GUI_SRC))" ]; then \
		echo "$(shell tput bold)🔨 (gui) Compiling $<...$(shell tput sgr0)"; \
		$(CC) $(CFLAGS) $(SDL2_CFLAGS) -MMD -MP -c $< -o $@; \
	else \
		echo "$(shell tput bold)🔨 Compiling $<...$(shell tput sgr0)"; \
		$(CC) $(CFLAGS) -MMD -MP -c $< -o $@; \
	fi

# Include generated dependencies
-include $(OBJ_DIR)/*.d $(TEST_OBJ_DIR)/*.d

# Component build targets
.PHONY: core ai ui cli gui
core: $(CORE_OBJ)
	@echo "$(shell tput bold)⚙️ Core module ready$(shell tput sgr0)"

ai: $(AI_OBJ)
	@echo "$(shell tput bold)🧠 AI module ready$(shell tput sgr0)"

ui: cli gui

cli: $(CLI_TARGET)
	@echo "$(shell tput bold)📝 CLI interface ready$(shell tput sgr0)"

gui: $(GUI_TARGET)
	@echo "$(shell tput bold)🖌️ GUI interface ready$(shell tput sgr0)"

# Binary targets
$(CLI_TARGET): $(CORE_OBJ) $(AI_OBJ) $(CLI_OBJ)
	@echo "$(shell tput bold)🔗 Linking CLI interface...$(shell tput sgr0)"
	$(SILENT)$(CC) $(CFLAGS) -o $@ $^

$(GUI_TARGET): $(CORE_OBJ) $(AI_OBJ) $(GUI_OBJ)
	@echo "$(shell tput bold)🔗 Linking GUI interface...$(shell tput sgr0)"
	$(SILENT)$(CC) $(CFLAGS) $(SDL2_LDFLAGS) -o $@ $^

######################################
#              RUNNING               #
######################################

# Run targets
.PHONY: run run/cli
run: $(GUI_TARGET)
	@echo "$(shell tput bold)🎮 Running the game...$(shell tput sgr0)"
	$(SILENT)$(GUI_TARGET)

run/cli: $(CLI_TARGET)
	@echo "$(shell tput bold)🖥️  Running the CLI version...$(shell tput sgr0)"
	$(SILENT)$(CLI_TARGET)

######################################
#               TESTING              #
######################################

# Source files with `TESTING` enabled
$(TEST_SRC_OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@echo "$(shell tput bold)🧪 Compiling $< with TESTING flag...$(shell tput sgr0)"
	$(SILENT)mkdir -p $(dir $@)
	$(SILENT)$(CC) $(TEST_CFLAGS) -MMD -MP -c $< -o $@

# Test files
$(TEST_OBJ_DIR)/%.o: $(TEST_DIR)/%.c
	@echo "$(shell tput bold)🧪 Compiling test $<...$(shell tput sgr0)"
	$(SILENT)mkdir -p $(dir $@)
	$(SILENT)$(CC) $(TEST_CFLAGS) -MMD -MP -c $< -o $@

# Test targets
.PHONY: test test/core test/ai test/cli test/gui
test: test/core test/ai test/cli test/gui
	@echo "$(shell tput bold)✅ All tests completed$(shell tput sgr0)"

test/core: $(TEST_CORE_TARGET)
	@echo "$(shell tput bold)🧪 Testing the core...$(shell tput sgr0)"
	$(SILENT)$(TEST_CORE_TARGET)
	@echo "$(shell tput bold)✅ Core tests completed$(shell tput sgr0)"

test/ai: $(TEST_AI_TARGET)
	@echo "$(shell tput bold)🧪 Testing the AI...$(shell tput sgr0)"
	$(SILENT)$(TEST_AI_TARGET)
	@echo "$(shell tput bold)✅ AI tests completed$(shell tput sgr0)"

test/cli: $(TEST_CLI_TARGET)
	@echo "$(shell tput bold)🧪 Testing the CLI...$(shell tput sgr0)"
	$(SILENT)$(TEST_CLI_TARGET)
	@echo "$(shell tput bold)✅ CLI tests completed$(shell tput sgr0)"

test/gui: $(TEST_GUI_TARGET)
	@echo "$(shell tput bold)🧪 Testing the GUI...$(shell tput sgr0)"
	$(SILENT)$(TEST_GUI_TARGET)
	@echo "$(shell tput bold)✅ GUI tests completed$(shell tput sgr0)"

# Test binary targets
$(TEST_CORE_TARGET): $(TEST_CORE_OBJ) $(TEST_CORE_SRC_OBJ)
	@echo "$(shell tput bold)🔗 Linking core tests...$(shell tput sgr0)"
	$(SILENT)$(CC) $(TEST_CFLAGS) -o $@ $^

$(TEST_AI_TARGET): $(TEST_AI_OBJ) $(TEST_AI_SRC_OBJ) $(TEST_CORE_SRC_OBJ)
	@echo "$(shell tput bold)🔗 Linking AI tests...$(shell tput sgr0)"
	$(SILENT)$(CC) $(TEST_CFLAGS) -o $@ $^

$(TEST_CLI_TARGET): $(TEST_CLI_OBJ) $(TEST_CLI_SRC_OBJ) $(TEST_AI_SRC_OBJ)  $(TEST_CORE_SRC_OBJ)
	@echo "$(shell tput bold)🔗 Linking CLI tests...$(shell tput sgr0)"
	$(SILENT)$(CC) $(TEST_CFLAGS) -o $@ $^

$(TEST_GUI_TARGET): $(TEST_GUI_OBJ) $(TEST_GUI_SRC_OBJ) $(TEST_AI_SRC_OBJ) $(TEST_CORE_SRC_OBJ)
	@echo "$(shell tput bold)🔗 Linking GUI tests...$(shell tput sgr0)"
	$(SILENT)$(CC) $(TEST_CFLAGS) -o $@ $^
