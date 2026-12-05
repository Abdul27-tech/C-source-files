// Control experiment: a stack whose destructor forgets to free nodes. Used only
// to show that AddressSanitizer/LeakSanitizer really reports such a defect.
struct Node { int v; Node* next; };
struct LeakyStack {
    Node* head = nullptr;
    void push(int x) { head = new Node{x, head}; }
    // BUG on purpose: no destructor
};
int main() { LeakyStack s; for (int i = 0; i < 5; ++i) s.push(i); }
