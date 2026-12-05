// Q2(c) Luggage boot: linked-list stack class template.
// Name: ______________   Reg No: ______________
#ifndef STACK_H
#define STACK_H
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
class Stack {
    struct Node {
        T value;
        Node* next;
        Node(const T& v, Node* n) : value(v), next(n) {}
    };
    Node* head_ = nullptr;      // head_ is the TOP of the stack
    std::size_t size_ = 0;

public:
    Stack() = default;
    // Copying would make two stacks free the same nodes (double free), so it is
    // disabled; moving is allowed and leaves the source empty.
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    Stack(Stack&& o) noexcept : head_(o.head_), size_(o.size_) { o.head_ = nullptr; o.size_ = 0; }
    Stack& operator=(Stack&& o) noexcept {
        if (this != &o) { clear(); head_ = o.head_; size_ = o.size_; o.head_ = nullptr; o.size_ = 0; }
        return *this;
    }
    ~Stack() { clear(); }       // frees EVERY node

    void push(const T& v) { head_ = new Node(v, head_); ++size_; }          // O(1)

    T pop() {                                                                 // O(1)
        if (!head_) throw std::underflow_error("Stack::pop: the luggage boot is empty");
        Node* old = head_;
        T value = std::move(old->value);
        head_ = old->next;
        delete old;
        --size_;
        return value;
    }

    T& top() {                                                                // O(1)
        if (!head_) throw std::underflow_error("Stack::top: the luggage boot is empty");
        return head_->value;
    }
    const T& top() const {
        if (!head_) throw std::underflow_error("Stack::top: the luggage boot is empty");
        return head_->value;
    }

    std::size_t size() const { return size_; }
    bool empty() const { return head_ == nullptr; }

    // Iterative on purpose: a recursive destructor would overflow the call
    // stack on a very long list.
    void clear() {
        while (head_) { Node* nx = head_->next; delete head_; head_ = nx; }
        size_ = 0;
    }

    // Non-destructive bottom-to-top visit (way 2 in Q2(e)): O(n) time, O(n) space.
    template <typename F>
    void forEachBottomToTop(F visit) const {
        std::vector<const Node*> nodes;
        nodes.reserve(size_);
        for (const Node* p = head_; p; p = p->next) nodes.push_back(p);
        for (std::size_t i = nodes.size(); i-- > 0;) visit(nodes[i]->value);
    }
};
#endif
