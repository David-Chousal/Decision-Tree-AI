/*
 * Sin-Yaw Wang <swang24@scu.edu
 */
#include <iostream>
#include <iomanip>
#include <vector>
#include <memory>   // std::make_shared
#include <new>      // std::bad_alloc
#include <map>
#include <string>
#include "record.h"
#include "treedata.h"
namespace csen79 {
using namespace std;

// Helper function to print tree recursively (friend of TreeData)
void printTreeRecursiveHelper(ostream &os, const TreeData &node, const string &conditions, bool isFirst) {
        // If this is a leaf node
        if (node.splitAttr == Record::NOATTR || node.records.empty()) {
            // Get majority category
            map<Record::Category, int> counter;
            for (const auto &rec : node.records) {
                counter[rec->getCategory()]++;
            }
            Record::Category majority = (counter[Record::BLUE] > counter[Record::RED]) ? Record::BLUE : Record::RED;
            
            if (isFirst) {
                os << "If " << conditions << ", ";
            } else {
                os << "Otherwise, if " << conditions << ", ";
            }
            os << "the category is " << (majority == Record::RED ? "Red" : "Blue") << "." << endl;
            return;
        }
        
        // Build condition strings for left and right children
        string leftCondition = conditions;
        string rightCondition = conditions;
        
        if (!leftCondition.empty()) {
            leftCondition += " and ";
        }
        if (!rightCondition.empty()) {
            rightCondition += " and ";
        }
        
        leftCondition += "attribute " + to_string(node.splitAttr) + " is less than or equal to " + to_string(node.splitAt);
        rightCondition += "attribute " + to_string(node.splitAttr) + " is greater than " + to_string(node.splitAt);
        
        // Print left subtree
        if (node.left) {
            printTreeRecursiveHelper(os, *node.left, leftCondition, isFirst);
        }
        
        // Print right subtree
        if (node.right) {
            printTreeRecursiveHelper(os, *node.right, rightCondition, false);
        }
}

// This is the real "constructor".
// Read data from stream and initialize the tree structure to start
istream & operator>>(istream &is, TreeData &t) {
    // Reset container state in case this TreeData is reused
    t.records.clear();
    t.availableAttr.clear();

    Record buf;
    while (is >> buf)  {
        // Student implement
        t.records.push_back(make_shared<Record>(buf));
    }

    if (!t.records.empty()) {
        for (int i = 0; i < Record::NATTRIBUTES; ++i)
            t.availableAttr.push_back(i);
        t.selfImpurity = t.doImpurity();
    }
    return is;
}

ostream & operator<<(ostream &os, const TreeData &t) { 
    // Student implement
    if (t.records.empty()) {
        os << "Empty tree." << endl;
        return os;
    }
    
    // If root is a leaf (no split)
    if (t.splitAttr == Record::NOATTR) {
        // Get majority category
        map<Record::Category, int> counter;
        for (const auto &rec : t.records) {
            counter[rec->getCategory()]++;
        }
        Record::Category majority = (counter[Record::BLUE] > counter[Record::RED]) ? Record::BLUE : Record::RED;
        os << "The category is " << (majority == Record::RED ? "Red" : "Blue") << "." << endl;
        return os;
    }
    
    // Print tree recursively
    printTreeRecursiveHelper(os, t, "", true);
    return os;
}

/*
 * Hunt for optimal split point on attribute whichAttr
 * Return a pair of (split value, impurity)
 * 
 * To find a inflection point, we need to observe a downward tick followed by an upward.
 * This means we must have 3 data points seperated, each, by a step difference.
 * We use a circular buffer to store the 3 points, and keep replacing the oldest point
 * with a new point until we find an inflection.  Continue for more, in case of local optima
 * until the end of the range.
 */
const TreeData::HuntType TreeData::huntSplit(const int whichAttr) const {
    // Student implement
    double bestImpurity = 1.0;
    Record::AttrType bestSplit = Record::MIN;
    
    // Try all possible split points from MIN to MAX
    for (Record::AttrType splitVal = Record::MIN; splitVal <= Record::MAX; ++splitVal) {
        double impurity = combineImpurity(whichAttr, splitVal);
        if (impurity < bestImpurity) {
            bestImpurity = impurity;
            bestSplit = splitVal;
        }
    }
    
    return make_pair(bestSplit, bestImpurity);
}

// Make decision tree, recursively descend
void TreeData::makeTree() {
    // Student implement
    // If no records or all records are in same category, this is a leaf node
    if (records.empty() || selfImpurity == 0.0) {
        return;
    }
    
    // If no available attributes, this is a leaf node
    if (availableAttr.empty()) {
        return;
    }
    
    // Find the best split across all available attributes
    int bestAttr = Record::NOATTR;
    Record::AttrType bestSplitVal = Record::MIN;
    double bestImpurity = 1.0;
    
    for (int attr : availableAttr) {
        auto huntResult = huntSplit(attr);
        if (huntResult.second < bestImpurity) {
            bestImpurity = huntResult.second;
            bestSplitVal = huntResult.first;
            bestAttr = attr;
        }
    }
    
    // If no improvement or best split is invalid, stop
    if (bestAttr == Record::NOATTR || bestImpurity >= selfImpurity) {
        return;
    }
    
    // Perform the split
    splitAttr = bestAttr;
    splitAt = bestSplitVal;
    improvedImpurity = bestImpurity;
    
    auto splitResult = split(bestAttr, bestSplitVal);
    
    // Create child nodes
    if (!splitResult.first.records.empty()) {
        left = make_shared<TreeData>(splitResult.first);
        left->makeTree();
    }
    
    if (!splitResult.second.records.empty()) {
        right = make_shared<TreeData>(splitResult.second);
        right->makeTree();
    }
}

// return a pair of TreeData separated by the split value on the given attribute
TreeData::TreePair TreeData::split(const int i, const Record::AttrType d) const {
    // Student implement
    TreeData left, right;
    
    // Split records based on attribute i and threshold d
    // Left: attribute <= d, Right: attribute > d
    for (const auto &rec : records) {
        if (rec->getAttribute(i) <= d) {
            left.records.push_back(rec);
        } else {
            right.records.push_back(rec);
        }
    }
    
    // Copy available attributes to children
    left.availableAttr = availableAttr;
    right.availableAttr = availableAttr;
    
    // Set level for children
    left.level = level + 1;
    right.level = level + 1;
    
    // Compute impurities
    if (!left.records.empty()) {
        left.selfImpurity = left.doImpurity();
    }
    if (!right.records.empty()) {
        right.selfImpurity = right.doImpurity();
    }
    
    return make_pair(left, right);
}

}   // namespace
