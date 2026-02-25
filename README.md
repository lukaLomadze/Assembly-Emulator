# Assembly Emulator (C++)

## Overview

This project is a simplified assembly language emulator written in C++.
It simulates execution of assembly programs by modeling registers, memory (stack), and instruction flow.

The emulator reads assembly-like source files, parses labels and instructions, and executes them sequentially while supporting jumps, function calls, branching, memory access, and recursion.

The goal of the project is educational: to better understand how low-level programs interact with CPU state and memory.

---

## Supported Features

### CPU Simulation

* 32 general-purpose registers
* Dedicated registers:

  * `x0 / zero`
  * `ra (return address)`
  * `sp (stack pointer)`
  * `a0`, `a1` for syscall-style operations

### Memory

* Stack-based memory model (20,000 bytes)
* Supports byte, halfword, and word operations

### Control Flow

* Function calls and returns
* Labels and jumps
* Conditional branching
* Recursion support

### I/O (via ecall)

* Print integer
* Print character
* Program termination

---

## Supported Instructions

### Memory Operations

```
sw, sh, sb
lw, lh, lb
li, mv
```

### Control Flow

```
ret, call, j
beqz, blt, ble, beq, bne, bgt, bge
```

### Arithmetic

```
addi, add, sub, mul, div, rem
```

Programs written using these instructions can be executed by the emulator.

---

## Case Sensitivity & Syntax Rules

* Instruction names and labels are **not case sensitive**
* Comments begin with `#`
* `.text` directive is optional and ignored
* Commas in instructions are allowed but not strictly validated

---

## How to Compile and Run

### Compile

```bash
g++ Emulator.cpp
```

### Run with an assembly program

```bash
./a.out primes.s
```

---

## Example Programs

The repository includes sample assembly programs:

* Minimum of two numbers
* Factorial
* Fibonacci
* Prime numbers in an interval

Run them using:

```bash
./a.out min.s
./a.out fact.s
./a.out fib.s
./a.out primes.s
```



## Author

**Luka Lomadze**
Computer Science Student — Backend & Systems Programming
