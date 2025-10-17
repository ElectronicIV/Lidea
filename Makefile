.POSIX:
.SUFFIXES:

CC := g++

include flags.mk

vpath %.cpp $(VPATH)

SRC_DIR   := src/
BUILD_DIR := .build

NAME := lidea

SRC := $(shell find $(SRC_DIR) -type f -name '*.cpp')
OBJ := $(SRC:%.cpp=$(BUILD_DIR)/%.o)

RM ?= rm -f

GRE := \033[0;32m
GRA := \033[0;37m
BLU := \033[0;34m

.DEFAULT_GOAL := all

check-submodules:
	@ if [ ! -f "sqlite_orm/include/sqlite_orm/sqlite_orm.h" ]; then \
		echo "Error: sqlite_orm submodule is not initialized or missing required files."; \
		echo "Please run 'git submodule update --init --recursive' and try again."; \
		exit 1; \
	fi

all: check-submodules
	@ start=$$(date +%s%3N); \
		$(MAKE) $(NAME) -j --no-print-directory; \
		end=$$(date +%s%3N); \
		elapsed=$$((end - start)); \
		echo -e "$(BLU)===--- $(GRE)Compiled [$(BLU)$$((elapsed)) \
	ms$(GRE)]$(GRA) < $(NAME) > $(BLU)---===$(GRA)"
.PHONY: all

$(NAME): $(OBJ)
	@ $(CC) -o $@ $^ $(LDFLAGS)

# temporary file to store the start time
# / are replaced by _ to avoid issues with the file name
TIME_FILE = $(BUILD_DIR)/.time_start_$(subst /,_,$@)

$(BUILD_DIR)/%.o: %.cpp
	@ mkdir -p $(dir $@)
	@ echo "$$(date +%s%3N)" > $(TIME_FILE)
	@ $(CC) $(CFLAGS) -o $@ -c $<
	@ start_time=$$(cat $(TIME_FILE)); \
	duration_ms=$$(( $$(date +%s%3N) - $$start_time )); \
	echo -e "$(GRE)Compiled [$(BLU)$$duration_ms ms$(GRE)]$(GRA) $<"; \
	rm -f $(TIME_FILE)

clean:
	@ find $(SRC_DIR) -type f -name '*.gcda' -exec $(RM) {} +
	@ find $(SRC_DIR) -type f -name '*.gcno' -exec $(RM) {} +
	@ $(RM) $(OBJ) $(TOBJ)
	@ echo "Cleaned"

fclean: clean
	@ $(RM) $(NAME)
	@ $(RM) -r $(BUILD_DIR)
	@ echo "Force cleaned"

.PHONY: clean fclean

re: fclean all

.PHONY: re
