// Q2(b)/(e): reproduces the recorded trip and shows the two ways to print the boot.
// Build: g++ -std=c++17 -Wall -Wextra -fsanitize=address,undefined q2_trace.cpp -o q2_trace
#include <iostream>
#include <string>
#include "stack.h"
#include "circular_queue.h"

template <typename T>
void showBoot(const Stack<T>& s, const std::string& op) {
    std::cout << "  " << op << " -> boot (bottom..top): [";
    bool first = true;
    s.forEachBottomToTop([&](const T& v) { std::cout << (first ? "" : ", ") << v; first = false; });
    std::cout << "]\n";
}

void showLine(const CircularQueue<std::string>& q, const std::string& op) {
    std::cout << "  " << op << " -> head=" << q.head() << " tail=" << q.tail() << " count=" << q.size()
              << " line (front..back): [";
    auto v = q.snapshot();
    for (std::size_t i = 0; i < v.size(); ++i) std::cout << (i ? ", " : "") << v[i];
    std::cout << "]\n";
}

// Way 1 to print bottom-to-top: move everything to a helper stack (reverses it),
// print while moving back. 2n pushes + 2n pops, O(n) extra space, boot is
// temporarily "unloaded".
template <typename T>
void printViaHelperStack(Stack<T>& s) {
    Stack<T> helper;
    while (!s.empty()) helper.push(s.pop());       // helper now has bottom on top
    std::cout << "  helper-stack print: [";
    bool first = true;
    while (!helper.empty()) { T v = helper.pop(); std::cout << (first ? "" : ", ") << v; first = false; s.push(v); }
    std::cout << "]\n";                            // s restored in original order
}

int main() {
    std::cout << "Luggage boot\n";
    Stack<std::string> boot;
    boot.push("P1"); showBoot(boot, "load P1");
    boot.push("P2"); showBoot(boot, "load P2");
    boot.push("P3"); showBoot(boot, "load P3");
    boot.push("P4"); showBoot(boot, "load P4");
    std::cout << "  removed: " << boot.pop() << "\n"; showBoot(boot, "unload");
    std::cout << "  removed: " << boot.pop() << "\n"; showBoot(boot, "unload");
    boot.push("P5"); showBoot(boot, "load P5");

    std::cout << "Boarding line (capacity 4)\n";
    CircularQueue<std::string> line(4);
    showLine(line, "start");
    line.enqueue("A"); showLine(line, "join A");
    line.enqueue("B"); showLine(line, "join B");
    line.enqueue("C"); showLine(line, "join C");
    std::cout << "  boarded: " << line.dequeue() << "\n"; showLine(line, "board");
    line.enqueue("D"); showLine(line, "join D");
    line.enqueue("E"); showLine(line, "join E");
    bool ok = line.enqueue("F");
    showLine(line, std::string("join F (") + (ok ? "accepted" : "REFUSED - line full") + ")");
    std::cout << "  boarded: " << line.dequeue() << "\n"; showLine(line, "board");

    std::cout << "Printing the boot without losing parcels\n";
    printViaHelperStack(boot);
    showBoot(boot, "after helper-stack print (unchanged)");
    return 0;
}
