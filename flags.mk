CFLAGS := -std=c++23

##CFLAGS += -fdiagnostics-generate-patch
##CFLAGS += -fno-builtin
##CFLAGS += -fno-tree-loop-distribute-patterns
##CFLAGS += -fanalyzer
# CFLAGS += -fsanitize=address,leak,undefined

# CFLAGS += -flto=auto   # Commented out to avoid potential issues with -O3, test thoroughly
# CFLAGS += -fno-stack-protector
# CFLAGS += -ffast-math
CFLAGS += -O3
# CFLAGS += -Wno-format-security
CFLAGS += -march=native
CFLAGS += -mtune=native

CFLAGS += -Wall
CFLAGS += -Wextra
CFLAGS += -Winit-self
CFLAGS += -Winline
CFLAGS += -Wredundant-decls
CFLAGS += -Wshadow
CFLAGS += -Wstrict-overflow=2
CFLAGS += -Wundef
CFLAGS += -Wunreachable-code
CFLAGS += -Wwrite-strings
CFLAGS += -pedantic

# CFLAGS += -g
CFLAGS += -iquote include
CFLAGS += -iquote .

LDFLAGS := -lconfig++

# Add pkg-config flags for gtk4, mpv, and curl
PKGS := gtkmm-4.0 mpv curl gl glu glfw glew

# Validate each package with pkg-config and add flags only if available
VALID_PKGS := $(shell for pkg in $(PKGS); do pkg-config --exists $$pkg && echo $$pkg; done)
CFLAGS += $(shell pkg-config --cflags $(VALID_PKGS))
LDFLAGS += $(shell pkg-config --libs $(VALID_PKGS))
