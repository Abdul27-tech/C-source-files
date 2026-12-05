// Q2(d): test plan implementation for Stack<T> and CircularQueue<T>.
// Build: g++ -std=c++17 -Wall -Wextra -g -fsanitize=address,undefined q2_tests.cpp -o q2_tests
// AddressSanitizer includes LeakSanitizer: any node not freed is reported at exit.
#include <iostream>
#include <stdexcept>
#include <string>
#include "stack.h"
#include "circular_queue.h"

static int failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::cout << "    FAILED: " #cond " (line " << __LINE__ << ")\n"; ++failures; } } while (0)

template <typename F> bool throwsUnderflow(F f) {
    try { f(); } catch (const std::underflow_error&) { return true; } catch (...) { return false; }
    return false;
}

// Element type that counts how many objects are alive, to prove destruction.
struct Tracked {
    static long alive;
    int v;
    Tracked(int x = 0) : v(x) { ++alive; }
    Tracked(const Tracked& o) : v(o.v) { ++alive; }
    Tracked& operator=(const Tracked&) = default;
    ~Tracked() { --alive; }
};
long Tracked::alive = 0;

void T1_stack_lifo() {
    std::cout << "T1 stack LIFO order, size, top\n";
    Stack<int> s;
    CHECK(s.empty());
    for (int i = 1; i <= 4; ++i) s.push(i);
    CHECK(s.size() == 4 && s.top() == 4);
    CHECK(s.pop() == 4); CHECK(s.pop() == 3);
    CHECK(s.size() == 2 && s.top() == 2);
    s.push(5);
    CHECK(s.pop() == 5); CHECK(s.pop() == 2); CHECK(s.pop() == 1);
    CHECK(s.empty());
}
void T2_stack_empty_errors() {
    std::cout << "T2 removing from an EMPTY boot reports an error\n";
    Stack<std::string> s;
    CHECK(throwsUnderflow([&] { s.pop(); }));
    CHECK(throwsUnderflow([&] { s.top(); }));
    s.push("P1"); s.pop();                       // becomes empty again
    CHECK(throwsUnderflow([&] { s.pop(); }));
    s.push("P9");                                // still usable afterwards
    CHECK(s.top() == "P9" && s.size() == 1);
}
void T3_queue_fifo() {
    std::cout << "T3 queue FIFO order\n";
    CircularQueue<char> q(4);
    CHECK(q.empty() && !q.full());
    q.enqueue('A'); q.enqueue('B'); q.enqueue('C');
    CHECK(q.front() == 'A');
    CHECK(q.dequeue() == 'A'); CHECK(q.dequeue() == 'B'); CHECK(q.dequeue() == 'C');
    CHECK(q.empty());
}
void T4_queue_full_refused() {
    std::cout << "T4 joining a FULL line is refused and changes nothing\n";
    CircularQueue<char> q(4);
    CHECK(q.enqueue('A') && q.enqueue('B') && q.enqueue('C') && q.enqueue('D'));
    CHECK(q.full());
    std::size_t h = q.head(), t = q.tail();
    CHECK(!q.enqueue('F'));
    CHECK(q.size() == 4 && q.head() == h && q.tail() == t);
    auto v = q.snapshot();
    CHECK(v.size() == 4 && v[0] == 'A' && v[3] == 'D');
}
void T5_queue_wraparound() {
    std::cout << "T5 circular wrap-around of head and tail\n";
    CircularQueue<char> q(4);
    q.enqueue('A'); q.enqueue('B'); q.enqueue('C');   // tail 3
    CHECK(q.dequeue() == 'A');                         // head 1
    q.enqueue('D');                                    // tail wraps to 0
    CHECK(q.tail() == 0 && q.head() == 1 && q.size() == 3);
    q.enqueue('E');                                    // tail 1, full
    CHECK(q.tail() == 1 && q.full());
    auto v = q.snapshot();                             // must read across the array end
    CHECK(v.size() == 4 && v[0] == 'B' && v[1] == 'C' && v[2] == 'D' && v[3] == 'E');
    CHECK(q.dequeue() == 'B'); CHECK(q.dequeue() == 'C'); CHECK(q.dequeue() == 'D');
    CHECK(q.head() == 0);                              // head wrapped too
    CHECK(q.dequeue() == 'E' && q.empty());
}
void T6_queue_empty_error_and_bad_capacity() {
    std::cout << "T6 dequeue from an empty line; capacity 0 rejected\n";
    CircularQueue<int> q(2);
    CHECK(throwsUnderflow([&] { q.dequeue(); }));
    CHECK(throwsUnderflow([&] { q.front(); }));
    bool rejected = false;
    try { CircularQueue<int> bad(0); } catch (const std::invalid_argument&) { rejected = true; }
    CHECK(rejected);
}
void T7_stack_frees_everything() {
    std::cout << "T7 stack frees all memory: 100000 nodes, clear(), destructor, move\n";
    {
        Stack<Tracked> s;
        for (int i = 0; i < 100000; ++i) s.push(Tracked(i));
        CHECK(Tracked::alive == 100000);              // only the nodes' copies are alive
        s.pop();
        CHECK(Tracked::alive == 99999);
    }                                                  // destructor runs here
    CHECK(Tracked::alive == 0);                        // every element destroyed
    {
        Stack<Tracked> a;
        for (int i = 0; i < 10; ++i) a.push(Tracked(i));
        Stack<Tracked> b(std::move(a));                // ownership moves, no double free
        CHECK(a.empty() && b.size() == 10);
        b.clear();
        CHECK(b.empty() && Tracked::alive == 0);
    }
    CHECK(Tracked::alive == 0);
    // Leftover nodes at exit would be reported by LeakSanitizer as a non-zero exit.
}

int main() {
    T1_stack_lifo(); T2_stack_empty_errors(); T3_queue_fifo(); T4_queue_full_refused();
    T5_queue_wraparound(); T6_queue_empty_error_and_bad_capacity(); T7_stack_frees_everything();
    std::cout << (failures == 0 ? "ALL 7 TESTS PASSED" : "TESTS FAILED") << " (failed checks: " << failures << ")\n";
    return failures == 0 ? 0 : 1;
}
