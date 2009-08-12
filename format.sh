#!/bin/bash

echo "looking for tabs and trailing whitespace..."

find . -maxdepth 1 -type f \( -name "*.c" -o -name "*.h" \) | while read -r file; do
    echo "  -> cleaning source: $file"
    sed -i -e 's/\t/    /g' -e 's/[[:space:]]*$//' "$file"
done

find . -maxdepth 1 -type f -iname "makefile" | while read -r file; do
    echo "  -> cleaning Makefile:  $file"
    sed -i -e 's/[[:space:]]*$//' "$file"
done

echo "done!"
