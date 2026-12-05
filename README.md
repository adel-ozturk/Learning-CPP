# C / C++ Exercises

[![CI](https://github.com/adel-ozturk/Learning-CPP/actions/workflows/ci.yml/badge.svg)](https://github.com/adel-ozturk/Learning-CPP/actions/workflows/ci.yml)

Practice programs in C and Modern C++ (C++20) covering language fundamentals, OOP, manual memory management, RAII, smart pointers, inheritance, and multi-file builds.

## Structure

- `basics/`: operators, control flow, loops, calculators, debugging, and type conversions
- `oop/`: classes, Rule of Three, encapsulation, validation, and friend functions/classes
- `memory_and_pointers/`: pointer arithmetic, references, dynamic arrays, linked lists, RAII, custom `new`/`delete` tracker, `unique_ptr`, and `shared_ptr`/`weak_ptr`
- `inheritance/`: class hierarchies, virtual methods, and runtime polymorphism
- `multi_file_math/`: small math library split across `.h` and `.cpp` files
- `c_exercises/`: introductory C programs (ASCII table, account database)

## Build

Single C++ files (`digital_asset_manager.cpp` requires C++20 `<format>`):

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic <path/to/file.cpp> -o program
```

Multi-file math demo:

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic multi_file_math/*.cpp -o math_demo
```

C exercises:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic c_exercises/<file.c> -o program
```

## License

[MIT](LICENSE)
