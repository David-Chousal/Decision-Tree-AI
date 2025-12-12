import sys
import re

class DecisionRule: # A decision rule with conditions and category.
    def __init__(self, conditions, category):
        self.conditions = conditions  # List of (attr_index, operator, value)
        self.category = category
    
    def matches(self, record):
        """Check if record matches all conditions."""
        for attr_idx, op, value in self.conditions:
            if op == "<=" and record[attr_idx] > value:
                return False
            elif op == ">" and record[attr_idx] <= value:
                return False
        return True

def parse_tree(tree_text): # Parse the tree output into a list of rules.
    rules = []
    
    # Split into sentences
    for line in tree_text.split('\n'):
        line = line.strip()
        if not line or line.startswith("Set size:") or line == "Empty tree.":
            continue
        
        # Handle "The category is..." (single category case)
        if line.startswith("The category is"):
            cat = re.search(r'(\w+)\.?$', line).group(1).capitalize()
            rules.append(DecisionRule([], cat))
            continue
        
        # Extract category
        cat_match = re.search(r'the category is (\w+)', line, re.I)
        if not cat_match:
            continue
        
        category = cat_match.group(1).capitalize()
        
        # Extract conditions (everything before "the category is")
        cond_text = line[:cat_match.start()].strip()
        cond_text = re.sub(r'^(If|Otherwise,\s*if)\s+', '', cond_text, flags=re.I)
        cond_text = cond_text.rstrip(',').strip()
        
        # Parse conditions
        conditions = []
        if cond_text:
            for part in re.split(r'\s+and\s+', cond_text, flags=re.I):
                # Match: "attribute X is [operator] Y"
                m = re.search(r'attribute\s+(\d+)\s+is\s+(less\s+than\s+or\s+equal\s+to|greater\s+than)\s+(\d+)', part, re.I)
                if m:
                    attr_idx = int(m.group(1))
                    op_text = m.group(2).lower()
                    value = int(m.group(3))
                    op = "<=" if "less than or equal to" in op_text else ">"
                    conditions.append((attr_idx, op, value))
        
        rules.append(DecisionRule(conditions, category))
    
    return rules

def read_records(lines): # Read the records from the input lines.
    records = []
    for line in lines:
        parts = [p.strip() for p in line.split(',')]
        if len(parts) >= 3:
            try:
                attrs = [int(parts[0]), int(parts[1]), int(parts[2])]
                cat = parts[3].strip().capitalize() if len(parts) > 3 else None
                records.append((attrs, cat))
            except ValueError:
                pass
    return records

def main():
    # Read tree file
    if len(sys.argv) < 2:
        print("Usage: decider.py <tree_file>", file=sys.stderr)
        sys.exit(1)
    
    with open(sys.argv[1], 'r') as f:
        tree_text = f.read()
    
    rules = parse_tree(tree_text)
    if not rules:
        print("Error: No rules found", file=sys.stderr)
        sys.exit(1)
    
    # Read test records from stdin
    test_lines = sys.stdin.readlines()
    records = read_records(test_lines)
    
    if not records:
        print("Error: No records provided", file=sys.stderr)
        sys.exit(1)
    
    # Make predictions
    correct = 0
    total_labeled = 0
    
    for attrs, actual in records:
        # Find first matching rule
        predicted = None
        for rule in rules:
            if rule.matches(attrs):
                predicted = rule.category
                break
        
        if not predicted:
            predicted = rules[0].category  # Default fallback
        
        # Output prediction
        attrs_str = ", ".join(str(a) for a in attrs)
        if actual:
            total_labeled += 1
            match = "Y" if predicted == actual else "N"
            if predicted == actual:
                correct += 1
            print(f"{attrs_str} -> {predicted} (actual: {actual}) {match}")
        else:
            print(f"{attrs_str} -> {predicted}")
    
    # Show accuracy
    if total_labeled > 0:
        accuracy = (correct / total_labeled) * 100.0
        print(f"\nAccuracy: {correct}/{total_labeled} = {accuracy:.2f}%")
        # Output PASS or FAIL summary
        if accuracy == 100.0:
            print("PASS")
        else:
            print("FAIL")

if __name__ == "__main__":
    main()
