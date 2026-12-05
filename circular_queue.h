// Q2(c) Boarding line: fixed-capacity circular-buffer queue class template.
// Name: ______________   Reg No: ______________
#ifndef CIRCULAR_QUEUE_H
#define CIRCULAR_QUEUE_H
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
class CircularQueue {
    std::unique_ptr<T[]> buf_;      // freed automatically
    std::size_t cap_;
    std::size_t head_ = 0;          // index of the FRONT element
    std::size_t tail_ = 0;          // index where the NEXT element will be stored
    std::size_t count_ = 0;         // count_ distinguishes full from empty (head_==tail_ in both)

public:
    explicit CircularQueue(std::size_t capacity) : buf_(), cap_(capacity) {
        if (capacity == 0) throw std::invalid_argument("CircularQueue: capacity must be > 0");
        buf_.reset(new T[capacity]);
    }

    // Refuses (returns false, state unchanged) when the bus is full.  O(1)
    bool enqueue(const T& v) {
        if (full()) return false;
        buf_[tail_] = v;
        tail_ = (tail_ + 1) % cap_;
        ++count_;
        return true;
    }

    T dequeue() {                                                  // O(1)
        if (empty()) throw std::underflow_error("CircularQueue::dequeue: the line is empty");
        T value = std::move(buf_[head_]);
        head_ = (head_ + 1) % cap_;
        --count_;
        return value;
    }

    const T& front() const {
        if (empty()) throw std::underflow_error("CircularQueue::front: the line is empty");
        return buf_[head_];
    }

    bool empty() const { return count_ == 0; }
    bool full() const { return count_ == cap_; }
    std::size_t size() const { return count_; }
    std::size_t capacity() const { return cap_; }
    std::size_t head() const { return head_; }     // exposed for the trace and the tests
    std::size_t tail() const { return tail_; }

    std::vector<T> snapshot() const {                              // front to back
        std::vector<T> out;
        for (std::size_t i = 0; i < count_; ++i) out.push_back(buf_[(head_ + i) % cap_]);
        return out;
    }
};
#endif
