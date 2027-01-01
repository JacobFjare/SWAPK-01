#!/usr/bin/env bash
set -euo pipefail

read -p "Player Count (1-4): " playerCount
read -p "Speed (1-5): " speed
read -p "Width (14 recommended): " width
read -p "Height (14 recommended): " height

if [[ ! $playerCount =~ ^[1-9][0-9]*$ ||
      ! $speed =~ ^[1-5]$ ||
      ! $width =~ ^(0|[1-9][0-9]*)$ ||
      ! $height =~ ^(0|[1-9][0-9]*)$ ]]; then
    echo "Invalid configuration"
    exit 1
fi

names=()
for ((i = 1; i <= playerCount; i++)); do
    IFS= read -r -p "Player $i name: " name
    if [[ -z $name || $name == *[[:cntrl:]]* ]]; then
        echo "Names must be nonempty and cannot contain commas or double quotes." >&2
        exit 1
    fi
    names+=("$name")
done

{
    printf '%s\n' '#pragma once' '#include <string_view>'
    printf 'static constexpr int playerCount = %s;\n' "$playerCount"
    printf 'static constexpr int speed = %s;\n' "$speed"
    printf 'static constexpr int width = %s;\n' "$width"
    printf 'static constexpr int height = %s;\n' "$height"

    printf '%s\n' 'static constexpr std::string_view playerNames[] = {'
    for name in "${names[@]}"; do
        name=${name//\\/\\\\}
        name=${name//\"/\\\"}
        printf '    "%s",\n' "$name"
    done
    printf '%s\n' '};'
} > config.hpp

g++ -std=c++20 -O3 -pthread main.cpp -o program -lncursesw

echo "Build complete."