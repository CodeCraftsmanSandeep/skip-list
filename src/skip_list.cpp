#include "skip_list.hpp"

#include <iostream>
#include <stdexcept>

// Implementation of the circular skip list declared in skip_list.hpp.

SkipList::Node* SkipList::make_node(long long key) {
    Node* node = new Node;
    node->key = key;
    node->up = nullptr;
    node->down = nullptr;
    // A new node starts as a one-element circular list.
    node->left = node;
    node->right = node;
    return node;
}

void SkipList::link_after(Node* left, Node* node) {
    node->left = left;
    node->right = left->right;
    left->right->left = node;
    left->right = node;
}

void SkipList::unlink(Node* node) {
    node->left->right = node->right;
    node->right->left = node->left;
}

SkipList::SkipList(double probability, unsigned seed)
    : head_(nullptr),
      min_(nullptr),
      probability_(probability),
      rng_(seed),
      unit_interval_(0.0, 1.0) {
    if (probability_ <= 0.0 || probability_ >= 1.0) {
        throw std::invalid_argument("probability must be in (0, 1)");
    }
}

SkipList::~SkipList() {
    clear();
}

void SkipList::clear() {
    if (min_ == nullptr) {
        return;
    }

    Node* current = min_;
    do {
        Node* next = current->right;
        Node* tower = current;
        while (tower != nullptr) {
            Node* up = tower->up;
            delete tower;
            tower = up;
        }
        current = next;
    } while (current != min_);

    head_ = nullptr;
    min_ = nullptr;
}

bool SkipList::empty() const {
    return min_ == nullptr;
}

long long SkipList::min() const {
    if (min_ == nullptr) {
        throw std::runtime_error("min() called on an empty skip list");
    }
    return min_->key;
}

SkipList::Node* SkipList::left_parent(Node* node) const {
    Node* current = node;
    while (current->up == nullptr) {
        current = current->left;
        if (current == node) {
            return nullptr;
        }
    }
    return current->up;
}

void SkipList::promote(Node* node) {
    Node* current = node;
    while (unit_interval_(rng_) < probability_) {
        Node* parent = left_parent(current);
        Node* raised = make_node(current->key);
        current->up = raised;
        raised->down = current;

        if (parent != nullptr) {
            link_after(parent, raised);
        } else {
            // No node on this level yet, so the new node becomes the head.
            head_ = raised;
        }
        current = raised;
    }
}

void SkipList::refresh_head() {
    if (min_ == nullptr) {
        head_ = nullptr;
        return;
    }

    // Search may start from any node on the highest level. Pick the tallest tower.
    Node* best = min_;
    int best_height = 0;
    Node* current = min_;
    do {
        Node* tower = current;
        int height = 0;
        while (tower->up != nullptr) {
            tower = tower->up;
            ++height;
        }
        if (height > best_height) {
            best_height = height;
            best = tower;
        }
        current = current->right;
    } while (current != min_);

    head_ = best;
}

void SkipList::erase_tower(Node* node) {
    // Climb to the top of this key, then delete downward.
    while (node->up != nullptr) {
        node = node->up;
    }

    bool removed_head = false;
    while (node != nullptr) {
        Node* below = node->down;
        if (node == head_) {
            removed_head = true;
        }
        if (node->left != node) {
            unlink(node);
        }
        delete node;
        node = below;
    }

    if (removed_head) {
        refresh_head();
    }
}

SkipList::Node* SkipList::find_node(long long key) const {
    if (head_ == nullptr) {
        return nullptr;
    }
    if (key < min_->key || key > min_->left->key) {
        return nullptr;
    }

    Node* current = head_;
    // Drop through levels that currently hold only one node.
    while (current->left == current && current->down != nullptr) {
        current = current->down;
    }

    while (true) {
        if (current->key == key) {
            return current;
        }

        if (current->key < key) {
            // right wraps to the minimum, so a smaller right key means the level ended.
            if (key <= current->right->key) {
                if (current->down != nullptr) {
                    current = current->down;
                } else if (current->right->key == key) {
                    return current->right;
                } else {
                    return nullptr;
                }
            } else if (current->right->key > current->key) {
                current = current->right;
            } else if (current->down != nullptr) {
                current = current->down;
            } else {
                return nullptr;
            }
        } else {
            if (current->left->key < current->key) {
                current = current->left;
            } else if (current->down != nullptr) {
                current = current->down;
            } else {
                return nullptr;
            }
        }
    }
}

bool SkipList::search(long long key) const {
    return find_node(key) != nullptr;
}

bool SkipList::insert(long long key) {
    if (head_ == nullptr) {
        Node* node = make_node(key);
        min_ = node;
        head_ = node;
        promote(node);
        return true;
    }

    if (search(key)) {
        return false;
    }

    Node* node = make_node(key);

    if (key < min_->key) {
        // New minimum: place it immediately before the old minimum.
        link_after(min_->left, node);
        min_ = node;
        promote(node);
        return true;
    }

    if (key > min_->left->key) {
        // New maximum: the maximum sits immediately left of the minimum.
        link_after(min_->left, node);
        promote(node);
        return true;
    }

    // Walk from the head toward the insertion point, dropping a level whenever
    // the next node on this level would pass the key.
    Node* current = head_;
    while (current->left == current && current->down != nullptr) {
        current = current->down;
    }

    while (true) {
        if (current->key < key &&
            (key <= current->right->key || current->right->key < current->key)) {
            if (current->down != nullptr) {
                current = current->down;
                continue;
            }
            link_after(current, node);
            promote(node);
            return true;
        }

        if (current->key < key && current->right->key > current->key) {
            current = current->right;
        } else if (current->key > key && current->left->key < current->key) {
            current = current->left;
        } else if (current->down != nullptr) {
            current = current->down;
        } else {
            link_after(current, node);
            promote(node);
            return true;
        }
    }
}

void SkipList::remove(long long key) {
    Node* node = find_node(key);
    if (node == nullptr) {
        return;
    }

    // Move to the bottom copy of this key so min_ can be updated first.
    while (node->down != nullptr) {
        node = node->down;
    }

    if (node->left == node) {
        clear();
        return;
    }

    if (min_ == node) {
        min_ = node->right;
    }

    erase_tower(node);
}

void SkipList::print() const {
    if (head_ == nullptr) {
        std::cout << "Empty skip list\n";
        return;
    }

    std::cout << "Skip list levels from bottom to top:\n";
    Node* level_start = min_;
    int level = 0;
    while (level_start != nullptr) {
        std::cout << "Level " << level << " : ";
        Node* current = level_start;
        do {
            std::cout << current->key << " ";
            current = current->right;
        } while (current != level_start);
        std::cout << "\n";

        // Move to any node on the next level up.
        Node* next_level = nullptr;
        current = level_start;
        do {
            if (current->up != nullptr) {
                next_level = current->up;
                break;
            }
            current = current->right;
        } while (current != level_start);

        level_start = next_level;
        ++level;
    }
}
