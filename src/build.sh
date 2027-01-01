#!/usr/bin/env bash
set -euo pipefail

read_number() {
    local -n result=$1
    local prompt=$2
    local min=$3
    local max=$4

    while true; do
        read -r -p "$prompt: " result || exit 1

        if [[ $result =~ ^[1-9][0-9]*$ ]] &&
           (( result >= min && result <= max )); then
            return 0
        fi

        echo "Invalid input. Enter a number between $min and $max." >&2

        # Exit on invalid non-interactive input, e.g. GitHub Actions
        if [[ ! -t 0 ]]; then
            exit 1
        fi
    done
}

read_number playerCount "Player Count (1-4)" 1 4
read_number speed "Speed (1-5)" 1 5
read_number width "Width (14 recommended)" 12 100
read_number height "Height (14 recommended)" 12 100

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