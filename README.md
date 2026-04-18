# 🚀 Lock-Free Ring Buffer (SPSC) in C++

A high-performance **Lock-Free Single Producer Single Consumer (SPSC) Ring Buffer** implemented in C++ using atomic operations and proper memory ordering.

---

## 📌 Overview

This project implements a **lock-free circular queue** designed for efficient communication between two threads without using mutexes or locks.

### Objectives:
- Eliminate locking overhead
- Achieve high throughput
- Ensure correctness under concurrency

---

## 🧠 Problem Statement

In multi-threaded systems, queues are commonly used for communication between threads.

### Traditional Approach (Mutex-Based Queue):
- Uses locks (`std::mutex`)
- Causes blocking
- Leads to context switching
- Reduces performance

### Solution:
Use a **lock-free data structure** where threads:
- Do not block
- Progress independently
- Operate at CPU level using atomic instructions

---

## ⚙️ Core Concept

The implementation is based on:
- Fixed-size array (circular buffer)
- Two atomic indices:
  - `head` → managed by producer
  - `tail` → managed by consumer

---

## 🔄 Data Flow

### Producer:
1. Writes element at index `head`
2. Moves `head` forward

### Consumer:
1. Reads element from index `tail`
2. Moves `tail` forward

---

## 🔁 Circular Buffer Behavior

The buffer wraps around using modulo:

```cpp
next_index = (index + 1) % capacity;



Explain a Lock-Free Ring Buffer (SPSC) implementation in C++ in a step-by-step manner as if I am preparing for a technical interview.

Include:
- Problem statement and motivation
- Why lock-free instead of mutex
- Step-by-step implementation (data structure, head/tail, push/pop)
- Explanation of circular buffer
- Memory ordering (relaxed, acquire, release) with intuition
- Why there is no race condition
- Threading model (SPSC)
- Testing and benchmarking approach
- Real-world use cases
- Limitations of the design
- Common interview cross-questions with answers

Make the explanation simple but deep enough for interviews.