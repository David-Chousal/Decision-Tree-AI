# Decision Tree Classifier

A decision tree implementation that builds a binary classification tree from training data to categorize records as Red or Blue.

## Building

```bash
make
```

This creates the `decisionTree` executable.

## Usage

### Generate Decision Tree

```bash
./decisionTree < dataX.txt
```

Input format: `attr1, attr2, attr3, category` (one record per line)

### Test with Decider

The `decider.py` script uses the generated tree to make predictions:

```bash
# Generate tree and save to file
./decisionTree < data1.txt > tree.txt

# Test predictions (must pipe data to stdin)
cat data#.txt | python3 decider.py tree.txt

# Example to test:
./decisionTree < data1.txt > tree1.txt 
./decisionTree < data4.txt > tree4.txt 
./decisionTree < data5.txt > tree5.txt 

cat data1.txt | python3 decider.py tree1.txt
cat data4.txt | python3 decider.py tree4.txt
cat data5.txt | python3 decider.py tree5.txt
```
The outputs to these tests should give 100% accuracy unless trees and data sets are mixed and matched. 


### Validate Accuracy

Use `validate.sh` to test the decider with training data

```bash
./validate.sh data1.txt
```

## Files

- `decisionTree` - Main program that builds decision trees
- `decider.py` - Python script that makes predictions using tree output
- `validate.sh` - Script to validate accuracy on training data
- `data*.txt` - Training data files

## Example

```bash
# Build tree from training data
./decisionTree < data1.txt > tree.txt

# Make predictions
echo "50, 60, 70, Red" | python3 decider.py tree.txt
```

## REQUIREMENTS IMPLEMENTED

### Decision Tree Generation from Training Data
- `operator>>` reads training data from input stream
- `makeTree()` builds the binary decision tree recursively

### Record Structure (3 attributes, integers, red/blue category)
- `Record` class handles 3 attributes (integers in range 0-100) and RED/BLUE categories

### Binary Tree Structure with Gini Impurity
- Binary tree structure with `left` and `right` children (`shared_ptr<TreeData>`)
- Gini Impurity calculation in `doImpurity()` method
- Combined impurity calculation in `combineImpurity()` method
- Optimal split finding in `huntSplit()` method

### Functions in `treedata.cxx` and `treeio.cxx`
All functions marked "Student implement" have been implemented:
- `operator>>` - reads records from input stream, fills records using `shared_ptr`
- Destructor is appropriate for ``shared_ptr` usage
- `operator<<` - prints tree in human-readable format
- `huntSplit()` - finds optimal split point for an attribute, returns `HuntType` pair
- `makeTree()` - builds the decision tree recursively
- `split()` - splits data into left/right subsets without modifying the object

Furthermore,
- No class structure changes (or none highlighted)
- main and record unchanged

### Formatted Output Operator (<<)
- Prints decision tree in human-readable sentence format
- If attribute X is less than or equal to Y and attribute Z is greater than W, the category is Red/Blue."
- Uses "less than or equal to" and "greater than" to match the split logic (<= and >)

### Decider Program
- `decider.py` program exists and works correctly
- Parses tree output and makes predictions for new data points
- Validates predictions against actual categories and shows accuracy

#### The decider validates decisions, it:
- Compares each prediction to the actual category
- Shows "Y" (correct) or "N" (incorrect) for each record
- Calculates and displays overall accuracy
- Prints "PASS" if accuracy is 100%, "FAIL" otherwise

### Testing with Training Data
- `validate.sh` script tests the decider with training data
- Can cross-check predictions with training data categories

All requirements have been successfully implemented. The code generates decision trees using Gini Impurity minimization, outputs trees in human-readable format, includes a working decider program, and provides testinG with training data.

