# italian

Italian practice app and material.

## Vocabulary matching game

A Dear ImGui desktop app that drills Italian-to-English word recognition via
multiple-choice questions. 70+ words across 8 categories (Greetings, Numbers,
Colors, Food, Animals, Travel, Family, Time).

### Features

- Multiple-choice quiz with 4 options per question
- Score, streak, and best-streak tracking
- Category filter to focus on one topic at a time
- Progress bar through the shuffled deck
- "Play again" screen with final percentage

### Building

Prerequisites: CMake ≥ 3.16, SDL2, OpenGL, a C++17 compiler.

```bash
git submodule update --init
cmake -B build
cmake --build build
./build/italiano
```
