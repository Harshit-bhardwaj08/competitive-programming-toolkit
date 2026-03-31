/**
 * Algorithm: Treap (Tree + Heap = Randomized BST)
 *
 * Description:
 *   A balanced binary search tree where each node has:
 *     - A key (maintains BST property: left < node < right)
 *     - A random priority (maintains heap property: node > children)
 *
 *   The randomized priorities keep the tree balanced in expectation,
 *   giving O(log N) operations without complex rebalancing logic.
 *
 *   Supports:
 *     - insert(key)       → insert a key
 *     - erase(key)        → remove a key
 *     - contains(key)     → check membership
 *     - split(t, key)     → split into [≤key] and [>key] parts
 *     - merge(left, right)→ merge two treaps (all keys of left < all of right)
 *
 * When to use:
 *   - Ordered set/multiset with split & merge (hard to do with std::set)
 *   - Implicit treap (key = index) for sequence problems
 *   - When you need both BST ordering and fast splits
 *
 * Time Complexity:  O(log N) expected per operation
 * Space Complexity: O(N)
 */

#pragma once
#include "../template.h"

struct TreapNode {
    int key;
    int priority;          // Random priority for heap property
    int subtreeSize;       // Number of nodes in subtree (for k-th element queries)
    TreapNode* left;
    TreapNode* right;

    TreapNode(int key)
        : key(key),
          priority(rand()),
          subtreeSize(1),
          left(nullptr),
          right(nullptr) {}
};

// Returns the size of a subtree (handles null)
int treeSize(TreapNode* node) {
    return node ? node->subtreeSize : 0;
}

// Recalculate subtreeSize after changes
void updateSize(TreapNode* node) {
    if (node)
        node->subtreeSize = 1 + treeSize(node->left) + treeSize(node->right);
}

// Split tree rooted at 'node' into:
//   left:  all keys ≤ splitKey
//   right: all keys >  splitKey
void split(TreapNode* node, int splitKey, TreapNode*& leftTree, TreapNode*& rightTree) {
    if (!node) {
        leftTree = rightTree = nullptr;
        return;
    }
    if (node->key <= splitKey) {
        split(node->right, splitKey, node->right, rightTree);
        leftTree = node;
    } else {
        split(node->left, splitKey, leftTree, node->left);
        rightTree = node;
    }
    updateSize(node);
}

// Merge two treaps into one. All keys in 'leftTree' must be < all keys in 'rightTree'.
TreapNode* merge(TreapNode* leftTree, TreapNode* rightTree) {
    if (!leftTree)  return rightTree;
    if (!rightTree) return leftTree;
    if (leftTree->priority > rightTree->priority) {
        leftTree->right = merge(leftTree->right, rightTree);
        updateSize(leftTree);
        return leftTree;
    } else {
        rightTree->left = merge(leftTree, rightTree->left);
        updateSize(rightTree);
        return rightTree;
    }
}

struct Treap {
    TreapNode* root = nullptr;

    // Insert key into the treap
    void insert(int key) {
        TreapNode* left = nullptr, *right = nullptr;
        split(root, key - 1, left, right);      // Split so key goes in the right place
        root = merge(merge(left, new TreapNode(key)), right);
    }

    // Remove one occurrence of key from the treap
    void erase(int key) {
        TreapNode* left = nullptr, *mid = nullptr, *right = nullptr;
        split(root, key - 1, left, right);
        split(right, key, mid, right);
        // Delete exactly one node from mid
        TreapNode* toDelete = mid;
        mid = merge(mid ? mid->left : nullptr, mid ? mid->right : nullptr);
        delete toDelete;
        root = merge(merge(left, mid), right);
    }

    // Returns true if key exists in the treap
    bool contains(int key) {
        TreapNode* node = root;
        while (node) {
            if (node->key == key) return true;
            node = (key < node->key) ? node->left : node->right;
        }
        return false;
    }

    // Returns the k-th smallest key (1-indexed)
    int kthSmallest(int k) {
        TreapNode* node = root;
        while (node) {
            int leftSize = treeSize(node->left);
            if (k == leftSize + 1) return node->key;
            if (k <= leftSize) node = node->left;
            else { k -= leftSize + 1; node = node->right; }
        }
        return -1;  // k out of range
    }
};

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    Treap t;
    t.insert(5);
    t.insert(2);
    t.insert(8);
    t.insert(1);

    cout << t.contains(2)       << "\n";  // 1 (true)
    cout << t.kthSmallest(2)    << "\n";  // 2 (2nd smallest: 1, 2, 5, 8)
    t.erase(2);
    cout << t.contains(2)       << "\n";  // 0 (false)
    cout << t.kthSmallest(2)    << "\n";  // 5 (2nd smallest: 1, 5, 8)
}
*/
