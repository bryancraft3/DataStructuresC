# DataStructuresC
*A collection of classic data structures implemented in C, featuring Doxygen documentation, a Makefile-based build system, and a demonstration-oriented main program.*

## Overview
DataStructuresC is a C project that implements essential linear data structures and showcases their usage through a clean and compact demonstration program.

- Implementations of **List**, **Sorted List**, **Stack**, **Deque**, and **Set**
- Fully documented header files using **Doxygen**
- A concise **main.c** that demonstrates all data types in action
- A modular structure suitable for learning, teaching, and experimenting with data structure behavior

This repository is ideal for understanding how fundamental data structures work at a low level in C.

> **Note:** This project can only be build and executed on **Linux** or **Windows Subsystem for Linux (WSL)**.
> Native Windows builds (without WSL) are not supported.

---

## Features
- **list_t** -singly linked list with visitor support
- **sorted__list_t** - automatically sorted list
- **stack_t** -LIFO stack
- **deque_t** - double-ended queue
- **set_t** - duplicate-free set structure
- **Doxygen documentation** embedded directly in the header files (`*.h`)
- **Demonstration program** in `main.c* showcasing all data types
- **Makefile** for building the executable and generating documentation

---

```text
DataStructuresC/
 ├─ include/                     # Header files with Doxygen comments
 │   ├─ list.h
 │   ├─ list_visitor.h
 │   ├─ sorted_list.h
 │   ├─ stack.h
 │   ├─ deque.h
 │   └─ set.h
 ├─ source/                      # Implementations of the data structures
 │   ├─ list.c
 │   ├─ sorted_list.c
 │   ├─ stack.c
 │   ├─ deque.c
 │   └─ set.c
 ├─ main.c                       # Demonstration of all data types
 ├─ Makefile                     # Build system for compiling and cleaning
 └─ README.md                    # Project documentation
```

---

## Building the Project
The project includes a Makefile with common build targets.

## Build the executable
```bash
make
```

## Clean all build artifacts
```bash
make clean
```

## Run the executable
```bash
./build/list
```

## Run tests
```bash
./build/test
```

---

Copyright (c) 2026

All rights reserved.

This project and its contents may not be copied, modified, distributed, or used
without explicit written permission from the copyright holder.