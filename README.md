# C / C++ Exercises

Collection of C and C++ practice programs covering fundamentals, OOP, memory management, smart pointers, inheritance, and multi-file projects.

## Structure

- `basics/` - Operators, control flow, loops, calculators, debugging, and type conversions
- `oop/` - Classes, constructors/destructors, encapsulation, validation, and friend functions/classes
- `memory_and_pointers/` - Pointer arithmetic, references, dynamic arrays, linked lists, RAII, custom memory tracker, `unique_ptr`, and `shared_ptr`/`weak_ptr`
- `inheritance/` - Class hierarchies, virtual methods, and runtime polymorphism
- `multi_file_math/` - Modular math library split across headers and implementation files
- `c_exercises/` - Introductory C exercises (ASCII table, account database)
- `Bilder/` - Concept sketches and reference diagrams
- `docs/` - Notes on structured problem solving

## Compilation

Single C++ files (requires C++20 for `digital_asset_manager.cpp`):

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic <path/to/file.cpp> -o program
```

Multi-file math project:

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic multi_file_math/*.cpp -o math_demo
```

C exercises:

```bash
gcc -Wall -Wextra -Wpedantic c_exercises/<file.c> -o program
```
