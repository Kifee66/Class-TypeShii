#!/usr/bin/env python3
"""
factorial_stacks.py
===================
A teaching program about STACKS, using factorial (n!) as the worked example.

Big idea
--------
Recursion is *already* a stack algorithm. Every recursive call pushes a frame
onto the machine's call stack; the base case stops the pushing; the returns pop
the frames back off. The multiplications happen during the POP phase.

So this file shows the same computation three ways:

    PART 1  recursion  -> the stack is INVISIBLE (Python's call stack)
    PART 2  a Stack class -> the data structure itself, built on a list
    PART 3  explicit stacks -> FORWARD (1*2*...*n) and BACKWARD (n*...*2*1)
    PART 4  a hand-simulated call stack -> recursion with NO recursion

Key property being taught: a stack is LIFO (Last In, First Out), so the order
you POP is the reverse of the order you PUSH. That single fact is what lets one
stack produce either the forward or the backward product.
"""

from math import factorial as reference_factorial  # known-good answer, used to verify ours
import sys                                         # lets us inspect the recursion limit


# ======================================================================
# PART 1 - RECURSION: the stack you do not see
# ======================================================================

def factorial_recursive(n, depth=0):
    """n! by recursion. `depth` exists only to draw the call stack on screen."""
    indent = "  " * depth                                  # one indent per stack frame -> output looks like a stack
    if n < 0:                                              # guard clause: n! is undefined for negatives
        raise ValueError("factorial is undefined for negative n")
    print(f"{indent}PUSH  frame factorial({n})")           # entering a call == pushing a frame
    if n == 0 or n == 1:                                   # BASE CASE: the condition that stops the pushing
        print(f"{indent}BASE  factorial({n}) = 1")         # 0! and 1! are both defined as 1
        return 1                                           # returning == popping this frame
    smaller = factorial_recursive(n - 1, depth + 1)        # RECURSIVE CASE: push a child frame; THIS frame now waits
    result = n * smaller                                   # runs on the way back UP (the unwind), after the child popped
    print(f"{indent}POP   frame {n} * {smaller} = {result}")  # this frame's work happens at pop time
    return result                                          # hand the value to the frame below us


# ======================================================================
# PART 2 - THE STACK DATA STRUCTURE ITSELF
# ======================================================================

class Stack:
    """
    A minimal LIFO stack.

    Implemented with a Python list because list.append() and list.pop() both act
    on the END of the list and both run in O(1) amortised time. Never use
    insert(0, x) / pop(0) for a stack: those touch the FRONT and cost O(n)
    because every other element has to shuffle along.
    """

    def __init__(self):
        self._items = []                                   # the underlying storage; index -1 is the TOP of the stack

    def push(self, item):
        """Add one item to the TOP. O(1)."""
        self._items.append(item)                           # append writes at the end == the top

    def pop(self):
        """Remove and return the TOP item. O(1)."""
        if self.is_empty():                                # popping an empty stack is a classic bug -> fail loudly
            raise IndexError("pop from an empty stack (stack underflow)")
        return self._items.pop()                           # list.pop() with no index removes the last == the top

    def peek(self):
        """Look at the TOP item without removing it. O(1)."""
        if self.is_empty():                                # same underflow guard as pop()
            raise IndexError("peek into an empty stack")
        return self._items[-1]                             # -1 indexes the last element == the top

    def is_empty(self):
        """True when there is nothing left to pop. O(1)."""
        return len(self._items) == 0                       # the standard loop-termination test for stack algorithms

    def __len__(self):
        """Lets len(stack) work; this is the stack's DEPTH."""
        return len(self._items)                            # depth matters: deep recursion == deep stack == risk

    def __str__(self):
        """Draw the stack so the push/pop order is visible in the demos."""
        return "bottom " + str(self._items) + " top"       # rightmost element is the top


# ======================================================================
# PART 3 - FORWARD vs BACKWARD n! WITH ONE EXPLICIT STACK
# ======================================================================
#
# Same numbers, same product (multiplication is commutative, so both give n!),
# but the MULTIPLICATION ORDER is opposite. The stack is what flips it:
#
#   push n, n-1, ..., 1   ->  pop 1, 2, ..., n     (ascending = FORWARD)
#   push 1, 2, ..., n     ->  pop n, n-1, ..., 1   (descending = BACKWARD)
# ----------------------------------------------------------------------

def factorial_forward(n, verbose=True):
    """
    FORWARD: multiply 1 * 2 * 3 * ... * n.

    We push in DESCENDING order, so LIFO hands them back ASCENDING. This is
    exactly the order factorial_recursive() multiplies in while unwinding.
    """
    if n < 0:                                              # same domain guard as the recursive version
        raise ValueError("factorial is undefined for negative n")
    stack = Stack()                                        # our own stack, standing in for the call stack

    for value in range(n, 0, -1):                          # PUSH PHASE: n, n-1, ..., 1 (mirrors recursive descent)
        stack.push(value)                                  # each push is like entering factorial(value)
    if verbose:                                            # show the loaded stack before we unload it
        print(f"  after push phase: {stack}  (depth {len(stack)})")

    product = 1                                            # accumulator; starts at the multiplicative identity
    while not stack.is_empty():                            # POP PHASE: drain the stack top-down
        factor = stack.pop()                               # top is the SMALLEST number, so we come out ascending
        product *= factor                                  # do the work at pop time, exactly like the unwind
        if verbose:                                        # trace one line per pop
            print(f"  pop {factor:>3} -> running product = {product}")
    return product                                         # stack empty == every frame resolved == answer ready


def factorial_backward(n, verbose=True):
    """
    BACKWARD: multiply n * (n-1) * ... * 2 * 1.

    Push ASCENDING, and LIFO hands them back DESCENDING. Only the push order
    changed; the popping loop below is identical to the forward version.
    """
    if n < 0:                                              # domain guard again
        raise ValueError("factorial is undefined for negative n")
    stack = Stack()                                        # a fresh stack for this run

    for value in range(1, n + 1):                          # PUSH PHASE: 1, 2, ..., n (the reversed push order)
        stack.push(value)                                  # after this loop the TOP holds n, the largest value
    if verbose:
        print(f"  after push phase: {stack}  (depth {len(stack)})")

    product = 1                                            # identity element again
    while not stack.is_empty():                            # POP PHASE: identical code to factorial_forward
        factor = stack.pop()                               # top is now the LARGEST number -> descending order
        product *= factor                                  # accumulate
        if verbose:
            print(f"  pop {factor:>3} -> running product = {product}")
    return product                                         # same n!, reached from the other direction


# ======================================================================
# PART 4 - RECURSION WITHOUT RECURSION: simulating the call stack
# ======================================================================

def factorial_simulated_call_stack(n, verbose=True):
    """
    Do what the interpreter does, by hand.

    A real stack frame stores the local variables plus 'where to resume'. Our
    frames are tiny: just the n for that call. The two phases below are the
    winding (push) and unwinding (pop) of a real recursive call - but since we
    own the stack, this version cannot blow Python's recursion limit.
    """
    if n < 0:                                              # domain guard
        raise ValueError("factorial is undefined for negative n")
    call_stack = Stack()                                   # our substitute for Python's call stack
    current = n                                            # the argument of the call we are "entering"

    while current > 1:                                     # WINDING PHASE: keep calling factorial(current - 1)
        call_stack.push(current)                           # save this frame; its multiply is deferred until the unwind
        if verbose:
            print(f"  push frame factorial({current})   stack depth = {len(call_stack)}")
        current -= 1                                       # move toward the base case, or we would recurse forever

    result = 1                                             # BASE CASE reached: factorial(1) == factorial(0) == 1
    if verbose:
        print(f"  base case factorial({current}) = 1  -> start unwinding")

    while not call_stack.is_empty():                       # UNWINDING PHASE: pop frames and finish their deferred work
        frame_n = call_stack.pop()                         # last pushed == first popped: the smallest waiting n first
        result = frame_n * result                          # the line `return n * factorial(n-1)` finally runs here
        if verbose:
            print(f"  pop  frame factorial({frame_n}) -> {frame_n} * (inner) = {result}")
    return result                                          # empty stack == all deferred multiplications done


# ======================================================================
# DEMO
# ======================================================================

def demo(n=5):
    """Run every version on the same n and check them against math.factorial."""
    line = "=" * 62                                        # just a separator for readable output

    print(line)
    print(f"PART 1 - recursion: the INVISIBLE call stack        n = {n}")
    print(line)
    print("Indentation = stack depth. Note every multiply happens on the POP side.\n")
    r1 = factorial_recursive(n)                            # watch it push down to the base case, then pop back up
    print(f"\nresult = {r1}\n")

    print(line)
    print(f"PART 3a - FORWARD  1 * 2 * ... * {n}   (push descending)")
    print(line)
    r2 = factorial_forward(n)                              # ascending multiplication order
    print(f"result = {r2}\n")

    print(line)
    print(f"PART 3b - BACKWARD {n} * ... * 2 * 1   (push ascending)")
    print(line)
    r3 = factorial_backward(n)                             # descending multiplication order
    print(f"result = {r3}\n")

    print(line)
    print("PART 4 - recursion simulated with an explicit stack")
    print(line)
    r4 = factorial_simulated_call_stack(n)                 # same two phases, our stack instead of Python's
    print(f"result = {r4}\n")

    print(line)
    print("VERIFICATION")
    print(line)
    expected = reference_factorial(n)                      # ground truth from the standard library
    for name, value in [("recursive", r1), ("forward", r2),
                        ("backward", r3), ("simulated", r4)]:
        status = "OK" if value == expected else "MISMATCH"  # all four must agree: same product, different order
        print(f"  {name:<10} = {value:<12} {status}")
    print(f"  math.factorial({n}) = {expected}")

    print("\nWhy the stack depth matters:")
    print(f"  Python's recursion limit is {sys.getrecursionlimit()} frames.")
    print("  factorial_recursive(50000) raises RecursionError - the call stack overflows.")
    big = 50000                                            # a size that would crash the recursive version
    if hasattr(sys, "set_int_max_str_digits"):             # Python 3.11+ caps int->str conversion by default
        sys.set_int_max_str_digits(300000)                 # lift the cap so we can count the digits of 50000!
    digits = len(str(factorial_simulated_call_stack(big, verbose=False)))  # our own stack lives on the heap, so it copes
    print(f"  factorial_simulated_call_stack({big}) is fine: the answer has {digits} digits.")


if __name__ == "__main__":                                 # only run the demo when executed directly, not on import
    demo(5)                                                # try demo(1) or demo(0) to see the base case on its own
