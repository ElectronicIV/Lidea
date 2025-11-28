#!/usr/bin/env python3
import json
import sys

def patch_compile_commands(include_paths):
    """Add missing include directories to compile_commands.json"""
    try:
        with open('build/compile_commands.json', 'r') as f:
            data = json.load(f)

        if not include_paths:
            return

        includes = [f"-I{path}" for path in include_paths if path]

        for entry in data:
            command = entry['command']
            # Add includes after the compiler but before source file
            parts = command.split()
            compiler = parts[0]
            rest = ' '.join(parts[1:])
            entry['command'] = f"{compiler} {' '.join(includes)} {rest}"

        with open('build/compile_commands.json', 'w') as f:
            json.dump(data, f, indent=2)

        print(f"Added {len(includes)} include directories to compile_commands.json")
        print(includes)

    except Exception as e:
        print(f"Error patching compile_commands.json: {e}")

if __name__ == "__main__":
    include_paths = sys.argv[1:] if len(sys.argv) > 1 else []
    patch_compile_commands(include_paths)
