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
	@ if [ ! -d "sqlite_orm" ] || [ -z "$$(ls -A sqlite_orm 2>/dev/null)" ]; then \
		echo "Error: sqlite_orm submodule is empty."; \
		read -p "Run 'git submodule update --init --recursive'? (y/N): " answer; \
		if [ "$$answer" = "y" ] || [ "$$answer" = "Y" ]; then \
			git submodule update --init --recursive; \
		else \
			exit 1; \
		fi \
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
