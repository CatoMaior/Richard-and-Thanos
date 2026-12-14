#!/usr/bin/env bash
for file in CppSources/*.cpp; do
    g++ "$file" -o "$(basename "$file" .cpp)"
done
