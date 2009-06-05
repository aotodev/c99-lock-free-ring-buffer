#!/bin/bash

echo "looking for tabs and trailing whitespace..."

find . -maxdepth 1 -type f \( -name "*.c" -o -name "*.h" -o -iname "makefile" \) | while read -r file; do
    echo "  -> cleaning $file"
    sed -i -e 's/\t/    /g' -e 's/[[:space:]]*$//' "$file"
done

echo "done!"
