#!/bin/sh
# Usage: ./run_bend.sh <year> <day> [test]
# Runs <year>/dayNN/main.bend on input.in (or input_test.in when "test" is given).
set -e
cd "$(dirname "$0")"
day=$(printf "%02d" "$2")
input=input.in
[ "$3" = "test" ] && input=input_test.in
exec bend "$1/day$day/main.bend" "$1/day$day/$input"
