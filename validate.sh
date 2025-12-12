# Tests the decider with training data to check accuracy
if [ $# -lt 1 ]; then
    echo "Usage: $0 <data_file>"
    exit 1
fi

DATA_FILE="$1"
TREE_OUTPUT="tree_output_$$.txt"

echo "Generating decision tree from $DATA_FILE..."
./decisionTree < "$DATA_FILE" > "$TREE_OUTPUT" 2>&1

echo ""
echo "Testing decider with training data..."
cat "$DATA_FILE" | python3 decider.py "$TREE_OUTPUT"

rm -f "$TREE_OUTPUT"

