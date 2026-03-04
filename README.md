# C++ Algorithms Toolkit

Небольшой учебный набор структур данных на C++17:
- DSU (Disjoint Set Union, union by size + path compression)
- LRU Cache (`O(1)` для `get/put`)
- Segment Tree (range sum + point update)

## Сборка

```bash
cmake -S . -B build
cmake --build build
```

## Запуск demo

```bash
./build/toolkit_demo
```

## Запуск тестов

```bash
ctest --test-dir build --output-on-failure
```

## Структура

- `include/` — реализации структур данных
- `src/main.cpp` — короткая демонстрация
- `tests/test.cpp` — минимальные unit tests
