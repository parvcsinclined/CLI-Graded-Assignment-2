#!/bin/bash

# Duplicate Submission Detector and Backup Script

SOURCE_DIR="submissions"
BACKUP_DIR="backup_unique"
REPORT_FILE="report.txt"
ERROR_LOG="errors.log"

mkdir -p "$BACKUP_DIR" 2>> "$ERROR_LOG"

# Check if associative arrays are supported (Bash 4+)
USE_ASSOC=0
if declare -A test_assoc 2>/dev/null; then
    USE_ASSOC=1
    declare -A seen_hashes
else
    HASH_LIST=$(mktemp)
    trap 'rm -f "$HASH_LIST"' EXIT
fi

# Determine hashing tool
get_hash() {
    if command -v md5sum >/dev/null 2>&1; then
        md5sum "$1" 2>> "$ERROR_LOG" | awk '{print $1}'
    elif command -v md5 >/dev/null 2>&1; then
        md5 -q "$1" 2>> "$ERROR_LOG"
    else
        shasum "$1" 2>> "$ERROR_LOG" | awk '{print $1}'
    fi
}

processed=0
duplicates=0
backed_up=0

> "$REPORT_FILE"
> "$ERROR_LOG"

for file in "$SOURCE_DIR"/*; do
    if [ -f "$file" ]; then
        processed=$((processed + 1))
        hash=$(get_hash "$file")

        if [ -z "$hash" ]; then
            echo "Error: could not hash $file" >> "$ERROR_LOG"
            continue
        fi

        if [ "$USE_ASSOC" -eq 1 ]; then
            prev_file="${seen_hashes[$hash]}"
        else
            prev_file=$(grep "^$hash " "$HASH_LIST" 2>/dev/null | cut -d' ' -f2-)
        fi

        if [ -n "$prev_file" ]; then
            duplicates=$((duplicates + 1))
            echo "Duplicate found: $file (same as $prev_file)" >> "$REPORT_FILE"
        else
            if [ "$USE_ASSOC" -eq 1 ]; then
                seen_hashes[$hash]="$file"
            else
                echo "$hash $file" >> "$HASH_LIST"
            fi
            cp "$file" "$BACKUP_DIR/" 2>> "$ERROR_LOG"
            backed_up=$((backed_up + 1))
        fi
    fi
done

{
    echo "===== Submission Processing Report ====="
    echo "Files Processed: $processed"
    echo "Duplicates Found: $duplicates"
    echo "Files Backed Up: $backed_up"
} >> "$REPORT_FILE"

echo "Done. See $REPORT_FILE and $ERROR_LOG for details."
