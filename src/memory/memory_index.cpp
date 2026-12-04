// src/memory/memory_index.cpp — YOU IMPLEMENT. Spec §4.3.

#include "memory/memory_index.h"

MemoryIndex::~MemoryIndex() {
    destroy(root_);
    // done: free every node (post-order: both children before the node).
    //(void)root_;
}

bool MemoryIndex::insert(MemoryRecord rec) {
    if(root_ == nullptr) {
        root_ = new Node{std::move(rec), nullptr, nullptr};
        count_ += 1;
        return true;
    }
    Node* cur = root_;
    for (;;) {
        if (rec.id == cur->rec.id) return false;
        if (rec.id < cur->rec.id) {
            if (cur->left == nullptr) {
                cur->left =new Node{std::move(rec), nullptr, nullptr};
                ++count_;
                return true;
        }
        cur = cur->left;
    } else {
        if (cur->right == nullptr) {
            cur->right = new Node{std::move(rec), nullptr, nullptr};
            ++count_;
            return true;
        }
        cur = cur->right;
    }
    }
    // dpne: walk down from root_ (smaller ids left, larger right). Equal id:
    // return false and change nothing. Otherwise attach a new Node where the
    // walk fell off the tree, ++count_, return true.
    // Clue: memory ids arrive as 1, 2, 3, ..., so the tree is one long right
    // spine. A loop handles 5,000 nodes easily; so does recursion.
    //(void)rec;
    //return false;
}

const MemoryRecord* MemoryIndex::find(std::uint64_t id) const {
    const Node* cur = root_;
    while (cur != nullptr) {
        if (id == cur->rec.id) return &cur->rec;
        if (id < cur->rec.id) {
            cur = cur->left;
        } else {
        cur = cur->right;
        }
    }
    return nullptr;
    //(void)id;
    //return nullptr;
}







MemoryIndex::Node* MemoryIndex::remove_node(Node* n, std::uint64_t id, bool* removed) {
    if (n == nullptr) return nullptr;
    if (id < n->rec.id) {
        n->left = remove_node(n->left, id, removed);
        return n;
    }
    if (id > n->rec.id) {
        n->right = remove_node(n->right, id, removed);
        return n;
    }
    *removed = true;
    if (n->left ==nullptr) {
        Node* r = n->right;
        delete n;
        return r;
    }
    if (n->right == nullptr) {
        Node* l = n->left;
        delete n;
        return l;
    }
    Node* succ = n->right;
    while (succ->left != nullptr) succ = succ->left;
    n->rec = succ->rec;
    bool temp = false;
    n->right = remove_node(n->right, succ->rec.id, &temp);
    return n;
}
    bool MemoryIndex::remove(std::uint64_t id) {
        bool removed =false;
        root_ = remove_node(root_, id, &removed);
        if (removed) count_ -= 1;
        return removed;

    // done: leaf, one child, two children (use the in-order successor or
    // predecessor). Spec Appendix C draws all three.
    // Clue: the successor (leftmost node of the right subtree) has no left
    // child but MAY have a right child: that child takes its place.
    // Clue: --count_ exactly once per successful remove. Counting inside
    // the helper AND here double-counts the two-children case.
    // Clue: when the removed node is the root, root_ itself must change.
    //(void)id;
    //return false;
}
    


std::size_t MemoryIndex::size() const noexcept { return count_; }

std::size_t MemoryIndex::height_of(const Node* n) {
    if (n == nullptr) return 0;
    std::size_t l = height_of(n->left);
    std::size_t r = height_of(n->right);
    if (l > r) {
        return 1 + l;
    } else {
        return 1 + r;
    }
    // done: empty tree = 0, one node = 1, otherwise 1 + the taller child.
    //return 0;
}

std::size_t MemoryIndex::height() const { return height_of(root_); }
void MemoryIndex::destroy(Node* n) {
    if (n == nullptr) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}
void MemoryIndex::in_order(const Node* n,const std::function<void(const MemoryRecord&)>& fn) {
    if (n == nullptr) return;
    in_order(n->left, fn);
    fn(n->rec);
    in_order(n->right, fn);
}
void MemoryIndex::for_each_in_order(const std::function<void(const MemoryRecord&)>& fn) const {
    in_order(root_, fn);
    // done: left subtree, then fn(node->rec), then right subtree.
    //(void)fn;
}

void MemoryIndex::clear() {
    destroy(root_);
    root_ = nullptr;
    count_ = 0;
    // done
    // Clue: after freeing the nodes, set root_ = nullptr and count_ = 0, or
    // the destructor frees them a second time.
}
