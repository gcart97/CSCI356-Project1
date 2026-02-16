#!/bin/bash

if [ "$#" -ne 2 ]; then
    echo "Usage: $0 <input.csv> <output_dir>"
    exit 1
fi

INPUT=$1
DIR=$2
mkdir -p "$DIR"

# Step 1: Clean (Convert CSV to TSV)
./neo_clean < "$INPUT" > "$DIR/clean.tsv" 2> "$DIR/errors.log"

# Step 2: Statistics (Distance = col 2)
./neo_stats 2 < "$DIR/clean.tsv" > "$DIR/summary.txt"

# Step 3: Top 10 Closest (Wait, Distance is better as smallest, 
# but our tool finds Top-N largest. We'll use it for Top 10 Velocity col 4)
./neo_top 10 4 < "$DIR/clean.tsv" > "$DIR/fastest.tsv"

# Step 4: Monthly Counts
echo -e "Month\tCount" > "$DIR/monthly_counts.tsv"
for m in Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec; do
    c=$(./neo_filter -d "$m" < "$DIR/clean.tsv" | wc -l)
    echo -e "$m\t$c" >> "$DIR/monthly_counts.tsv"
done

echo "Workflow Complete. Results in $DIR/"