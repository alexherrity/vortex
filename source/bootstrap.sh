#!/bin/bash
# Invoke from any directory. All project dependencies stay in this checkout.
set -eu
cd "$(dirname "$0")"
mkdir -p .tools build dist
fetch_checked(){
    if [ ! -f ".tools/$1" ]; then
        curl -fsSL "$3" -o ".tools/$1.part"
        mv ".tools/$1.part" ".tools/$1"
    fi
    printf '%s  %s\n' "$2" ".tools/$1" | shasum -a 256 -c -
}
fetch_checked cc65.tgz 157b8051aed7f534e5093471e734e7a95e509c577324099c3c81324ed9d0de77 https://codeload.github.com/cc65/cc65/tar.gz/refs/tags/V2.19
if [ ! -d .tools/cc65-2.19 ]; then tar xzf .tools/cc65.tgz -C .tools; fi
make -C .tools/cc65-2.19 -j4 ca65 ld65
