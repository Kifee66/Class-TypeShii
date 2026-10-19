// ============================================================================
// factorial_stacks.cpp
// ----------------------------------------------------------------------------
// A teaching program about STACKS, using factorial (n!) as the worked example.
//
// Big idea
// --------
// Recursion is already a stack algorithm. Every call pushes an activation
// record (a "stack frame") onto the program's call stack; the base case stops
// the pushing; the returns pop the frames back off. The multiplications happen
// during the POP phase, not the push phase.
//
//   PART 1  recursion            -> the INVISIBLE stack (the call stack)
//   PART 2  Stack<T>             -> the data structure, hand-built, plus std::stack
//   PART 3  explicit stacks      -> FORWARD (1*2*...*n) and BACKWARD (n*...*2*1)
//   PART 4  simulated call stack -> recursion with no recursion
//   PART 5  overflow + depth     -> what C++ forces you to think about
//
// Key property: a stack is LIFO (Last In, First Out), so the POP order is the
// reverse of the PUSH order. That one fact is what lets a single stack produce
// either the forward or the backward product.
//
// Build:  g++ -std=c++17 -Wall -Wextra -O2 -o factorial_stacks factorial_stacks.cpp
// Run:    ./factorial_stacks
// ============================================================================

#include <iostream>     // std::cout, for the push/pop traces
#include <iomanip>      // std::setw, to line the trace output up in columns
#include <vector>       // the contiguous array our hand-built Stack sits on top of
#include <stack>        // std::stack: the standard library's LIFO container ADAPTER
#include <string>       // std::string, used to build the indentation for the trace
#include <stdexcept>    // std::out_of_range / std::domain_error for error signalling
#include <cmath>        // std::log10, to size huge factorials without big-integer maths

// A 64-bit unsigned integer. Unlike Python's ints, this does NOT grow on demand:
// it holds 0 .. 18446744073709551615, so 20! fits and 21! silently wraps around.
// See PART 5 - this limitation is itself a teaching point.
using u64 = unsigned long long;

// ============================================================================
// PART 1 - RECURSION: the stack you do not see
// ============================================================================

u64 factorialRecursive(u64 n, int depth = 0) {             // depth exists only to draw the stack on screen
    std::string indent(depth * 2, ' ');                    // two spaces per frame, so output is shaped like a stack
    std::cout << indent << "PUSH  frame factorialRecursive(" << n << ")\n";   // entering a call == pushing a frame
    if (n == 0 || n == 1) {                                // BASE CASE: the condition that stops the pushing
        std::cout << indent << "BASE  " << n << "! = 1\n"; // 0! and 1! are both defined as 1
        return 1;                                          // returning == popping this frame off the call stack
    }
    u64 smaller = factorialRecursive(n - 1, depth + 1);    // RECURSIVE CASE: push a child frame; THIS frame now waits
    u64 result = n * smaller;                              // runs on the way back UP, after the child frame popped
    std::cout << indent << "POP   frame " << n << " * " << smaller << " = " << result << "\n";
    return result;                                         // hand the value down to the frame beneath us
}                                                          // <- the frame's locals (n, smaller, result) die here

// ============================================================================
// PART 2 - THE STACK DATA STRUCTURE ITSELF
// ============================================================================
//
// A template so one class serves any element type: Stack<u64>, Stack<Frame>, ...
// Backed by std::vector because push_back()/pop_back() work at the END of the
// buffer in amortised O(1). Never build a stack on insert(begin())/erase(begin()):
// those touch the FRONT and cost O(n), since every other element must shuffle.
// ----------------------------------------------------------------------------

template <typename T>
class Stack {
private:
    std::vector<T> items_;                                 // the storage; the LAST element is the TOP of the stack

public:
    void push(const T& item) {                             // add one item to the TOP - O(1) amortised
        items_.push_back(item);                            // push_back writes at the end == the top
    }

    T pop() {                                              // remove AND return the TOP item - O(1)
        if (isEmpty())                                     // popping an empty stack is a classic bug...
            throw std::out_of_range("stack underflow: pop() on an empty stack");  // ...so fail loudly, never silently
        T top = items_.back();                             // back() reads the last element == the top
        items_.pop_back();                                 // pop_back() removes it; note it returns void in the STL
        return top;                                        // returning a copy keeps the caller's value valid
    }

    const T& peek() const {                                // look at the TOP without removing it - O(1)
        if (isEmpty())                                     // same underflow guard as pop()
            throw std::out_of_range("stack underflow: peek() on an empty stack");
        return items_.back();                              // by const reference: no copy, and the caller cannot edit it
    }

    bool isEmpty() const {                                 // the standard loop-termination test for stack algorithms
        return items_.empty();                             // O(1)
    }

    std::size_t size() const {                             // the stack's DEPTH
        return items_.size();                              // depth matters: deep recursion == deep stack == overflow risk
    }

    void print() const {                                   // draw the stack so push/pop order is visible in the demos
        std::cout << "bottom [";                           // leftmost printed element sits at the bottom
        for (std::size_t i = 0; i < items_.size(); ++i) {  // walk from the bottom of the stack upward
            std::cout << items_[i];                        // a real stack would not expose indices; this is for teaching only
            if (i + 1 < items_.size()) std::cout << ", ";  // comma between elements, none after the last
        }
        std::cout << "] top";                              // rightmost printed element is the top, the next one to pop
    }
};

// The standard library already ships a stack, and you should normally use it.
// std::stack is a container ADAPTER: it wraps std::deque (by default) and hides
// every operation that is not LIFO, so there is no way to index into the middle.
// Its API differs from ours in one way worth memorising: top() reads, pop()
// removes and returns nothing - two calls, not one.
void demoStdStack() {
    std::stack<u64> s;                                     // std::stack<u64, std::deque<u64>> by default
    s.push(10);                                            // push == our push
    s.push(20);                                            // 20 is now on top of 10
    s.push(30);                                            // 30 is now the top
    std::cout << "  std::stack size = " << s.size()        // size() == our size()
              << ", top = " << s.top() << "\n";            // top() READS the top; it does not remove it
    std::cout << "  popping: ";
    while (!s.empty()) {                                   // empty() == our isEmpty()
        std::cout << s.top() << " ";                       // step 1: read the top
        s.pop();                                           // step 2: remove it (returns void - a common beginner trap)
    }
    std::cout << " <- 30, 20, 10: LIFO reverses the push order\n";
}

// ============================================================================
// PART 3 - FORWARD vs BACKWARD n! WITH ONE EXPLICIT STACK
// ============================================================================
//
// Same numbers, same product (multiplication is commutative, so both give n!),
// but the MULTIPLICATION ORDER is opposite. The stack is what flips it:
//
//   push n, n-1, ..., 1  ->  pop 1, 2, ..., n    (ascending  = FORWARD)
//   push 1, 2, ..., n    ->  pop n, n-1, ..., 1  (descending = BACKWARD)
// ----------------------------------------------------------------------------

u64 factorialForward(u64 n, bool verbose = true) {         // FORWARD: 1 * 2 * 3 * ... * n
    Stack<u64> stack;                                      // our own stack, standing in for the call stack

    for (u64 value = n; value >= 1; --value) {             // PUSH PHASE: n, n-1, ..., 1 (mirrors the recursive descent)
        stack.push(value);                                 // each push is like entering factorialRecursive(value)
        if (value == 1) break;                             // u64 is UNSIGNED: 1-1 is 0, but 0-1 wraps to a huge number
    }                                                      // ...so we break instead of testing value >= 0, which is always true
    if (verbose) {                                         // show the loaded stack before we unload it
        std::cout << "  after push phase: ";
        stack.print();
        std::cout << "  (depth " << stack.size() << ")\n";
    }

    u64 product = 1;                                       // accumulator; starts at the multiplicative identity
    while (!stack.isEmpty()) {                             // POP PHASE: drain the stack from the top down
        u64 factor = stack.pop();                          // the top is the SMALLEST value, so we come out ASCENDING
        product *= factor;                                 // do the work at pop time, exactly like the recursive unwind
        if (verbose)
            std::cout << "  pop " << std::setw(3) << factor
                      << " -> running product = " << product << "\n";
    }
    return product;                                        // stack empty == every deferred step resolved == answer ready
}

u64 factorialBackward(u64 n, bool verbose = true) {        // BACKWARD: n * (n-1) * ... * 2 * 1
    Stack<u64> stack;                                      // a fresh stack for this run

    for (u64 value = 1; value <= n; ++value) {             // PUSH PHASE: 1, 2, ..., n - the ONLY line that differs
        stack.push(value);                                 // after this loop the TOP holds n, the largest value
    }
    if (verbose) {
        std::cout << "  after push phase: ";
        stack.print();
        std::cout << "  (depth " << stack.size() << ")\n";
    }

    u64 product = 1;                                       // identity element again
    while (!stack.isEmpty()) {                             // POP PHASE: byte-for-byte the same loop as factorialForward
        u64 factor = stack.pop();                          // the top is now the LARGEST value -> DESCENDING order
        product *= factor;                                 // accumulate
        if (verbose)
            std::cout << "  pop " << std::setw(3) << factor
                      << " -> running product = " << product << "\n";
    }
    return product;                                        // same n!, reached from the other direction
}

// ============================================================================
// PART 4 - RECURSION WITHOUT RECURSION: simulating the call stack
// ============================================================================
//
// Do by hand what the compiler generates. A real activation record stores the
// locals plus the return address - "where to resume". Our frame is tiny: just
// the n belonging to that call. The two loops below are the winding (push) and
// unwinding (pop) phases of a real recursive call, except that WE own the stack,
// so it lives on the heap and cannot blow the fixed-size program stack.
// ----------------------------------------------------------------------------

struct Frame {                                             // one simulated activation record
    u64 n;                                                 // the argument of this call; its multiply is deferred
};

// Let Frame print itself, so Stack<Frame>::print() compiles and reads nicely.
std::ostream& operator<<(std::ostream& os, const Frame& f) {
    return os << "f(" << f.n << ")";                       // renders a frame as f(5), f(4), ...
}

u64 factorialSimulated(u64 n, bool verbose = true) {
    Stack<Frame> callStack;                                // our substitute for the program's call stack
    u64 current = n;                                       // the argument of the call we are "entering"

    while (current > 1) {                                  // WINDING PHASE: keep "calling" factorial(current - 1)
        callStack.push(Frame{current});                    // save the frame; its multiply waits until the unwind
        if (verbose)
            std::cout << "  push frame f(" << current << ")   depth = " << callStack.size() << "\n";
        --current;                                         // move toward the base case, or this would never terminate
    }

    u64 result = 1;                                        // BASE CASE reached: 1! == 0! == 1
    if (verbose)
        std::cout << "  base case f(" << current << ") = 1  -> start unwinding\n";

    while (!callStack.isEmpty()) {                         // UNWINDING PHASE: pop frames, finish their deferred work
        Frame frame = callStack.pop();                     // last pushed == first popped: smallest waiting n comes back first
        result = frame.n * result;                         // the line `return n * factorial(n-1)` finally executes HERE
        if (verbose)
            std::cout << "  pop  frame f(" << frame.n << ") -> " << frame.n
                      << " * (inner) = " << result << "\n";
    }
    return result;                                         // empty stack == all deferred multiplications done
}

// ============================================================================
// PART 5 - TWO LIMITS THAT PYTHON HIDES FROM YOU
// ============================================================================

// (a) VALUE overflow. u64 is fixed at 64 bits, so 21! wraps silently.
//     20! = 2432902008176640000 fits; 21! needs 66 bits and does not.
u64 largestExactFactorial() {
    return 20;                                             // the biggest n whose n! fits in an unsigned 64-bit integer
}

// (b) DEPTH. The program stack is a fixed block (often 1-8 MB), so recursion
//     depth is bounded. Our heap-backed stack is not, so it can still walk
//     50000 "frames" - we just cannot store 50000! in a u64, so we sum log10
//     of each popped factor to count the DIGITS instead of the value itself.
long double factorialDigitsViaStack(u64 n) {
    Stack<u64> stack;                                      // the same LIFO structure, different accumulator
    for (u64 v = 1; v <= n; ++v) stack.push(v);            // push 1..n - depth n, all of it on the heap
    long double logSum = 0.0L;                             // log10(a*b) == log10(a) + log10(b): products become sums
    while (!stack.isEmpty())                               // pop phase, identical shape to every other version
        logSum += std::log10(static_cast<long double>(stack.pop()));  // accumulate logs instead of multiplying
    return std::floor(logSum) + 1;                         // digit count of a number x is floor(log10 x) + 1
}

// ============================================================================
// DEMO
// ============================================================================

int main() {
    const u64 n = 5;                                       // small enough that the full trace fits on one screen
    const std::string line(64, '=');                       // a separator, purely cosmetic

    std::cout << line << "\nPART 1 - recursion: the INVISIBLE call stack       n = " << n << "\n" << line << "\n";
    std::cout << "Indentation = stack depth. Every multiply happens on the POP side.\n\n";
    u64 r1 = factorialRecursive(n);                        // watch it push to the base case, then pop back up
    std::cout << "\nresult = " << r1 << "\n\n";

    std::cout << line << "\nPART 2 - std::stack, the standard container adapter\n" << line << "\n";
    demoStdStack();                                        // top() reads, pop() removes: two calls, not one
    std::cout << "\n";

    std::cout << line << "\nPART 3a - FORWARD  1 * 2 * ... * " << n << "   (push descending)\n" << line << "\n";
    u64 r2 = factorialForward(n);                          // ascending multiplication order
    std::cout << "result = " << r2 << "\n\n";

    std::cout << line << "\nPART 3b - BACKWARD " << n << " * ... * 2 * 1   (push ascending)\n" << line << "\n";
    u64 r3 = factorialBackward(n);                         // descending multiplication order
    std::cout << "result = " << r3 << "\n\n";

    std::cout << line << "\nPART 4 - recursion simulated with an explicit stack\n" << line << "\n";
    u64 r4 = factorialSimulated(n);                        // same two phases, our stack instead of the CPU's
    std::cout << "result = " << r4 << "\n\n";

    std::cout << line << "\nVERIFICATION\n" << line << "\n";
    u64 expected = 120;                                    // 5! worked out by hand, our ground truth
    const char* names[] = {"recursive", "forward", "backward", "simulated"};
    u64 values[] = {r1, r2, r3, r4};                       // all four must agree: same product, different order
    for (int i = 0; i < 4; ++i)
        std::cout << "  " << std::left << std::setw(10) << names[i] << " = "
                  << std::setw(12) << values[i]
                  << (values[i] == expected ? "OK" : "MISMATCH") << "\n";
    std::cout << std::right;                               // undo the left-alignment for the rest of the output

    std::cout << "\n" << line << "\nPART 5 - the limits C++ makes you face\n" << line << "\n";
    std::cout << "  (a) VALUE overflow: u64 holds 64 bits, so n! is exact only up to n = "
              << largestExactFactorial() << ".\n";
    std::cout << "      20! = " << factorialBackward(20, false) << "  (exact)\n";
    std::cout << "      21! = " << factorialBackward(21, false) << "  (WRONG - silently wrapped around)\n";
    std::cout << "      Nothing crashes. Unsigned overflow is defined to wrap, so you must check for it yourself.\n";
    std::cout << "  (b) DEPTH: the program stack is a fixed block, often 1-8 MB, so deep\n";
    std::cout << "      recursion segfaults. Our Stack<T> lives on the HEAP, so it keeps going:\n";
    std::cout << "      50000 pushes and pops give a 50000! of "
              << static_cast<long long>(factorialDigitsViaStack(50000)) << " digits.\n";

    return 0;                                              // 0 == success, by convention
}
