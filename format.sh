#!/bin/bash
find src/ -name "*.c" -o -name "*.cpp" -o -name "*.h" -o -name "*.hpp" | xargs nix run ./clang-format -- -i
