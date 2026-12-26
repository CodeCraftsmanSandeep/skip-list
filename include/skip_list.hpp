#pragma once

#include <random>

// Ordered set implemented as a circular skip list.
//
// Each level is a circular doubly linked list. Level 0 holds every key in
// sorted order. Higher levels hold a random subset of those keys and act as
// express lanes, which gives expected O(log n) insert, search, and remove.
//
// Duplicate keys are ignored, matching std::set.
class SkipList {
public:
    // probability is the chance that a node is promoted one more level.
    // 0.5 is the usual choice. seed makes the level assignment reproducible.
    explicit SkipList(double probability = 0.5, unsigned seed = std::random_device{}());
    ~SkipList();

    SkipList(const SkipList&) = delete;
    SkipList& operator=(const SkipList&) = delete;

    // Inserts key if it is not already present.
    // Returns true when the key was added, false when it was already present.
    bool insert(long long key);

    // Returns true when key is present.
    bool search(long long key) const;

    // Removes key if it is present. Missing keys are ignored.
    void remove(long long key);

    bool empty() const;

    // Smallest key. The caller must check empty() first.
    long long min() const;

    // Prints every level from the bottom up. Useful for demos and debugging.
    void print() const;

private:
    struct Node {
        long long key;
        Node* up;
        Node* down;
        Node* left;
        Node* right;
    };

    Node* head_;          // A node on the highest level; search starts here.
    Node* min_;           // Smallest key on level 0.
    double probability_;
    std::mt19937 rng_;
    std::uniform_real_distribution<double> unit_interval_;

    static Node* make_node(long long key);
    static void link_after(Node* left, Node* node);
    static void unlink(Node* node);

    // Walks left on the current level until a node with an up pointer is found.
    Node* left_parent(Node* node) const;

    // Promotes node upward while successive random draws stay below probability_.
    void promote(Node* node);

    // Deletes the tower that starts at node, then repairs head_ if needed.
    void erase_tower(Node* node);

    void refresh_head();
    void clear();

    // Shared walk used by search, insert, and remove.
    // Returns the node with the given key, or nullptr if the key is absent.
    Node* find_node(long long key) const;
};
