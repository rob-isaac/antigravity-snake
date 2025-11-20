# Antigravity Snake

A classic Snake game implementation in C++ using SDL2.

## Features

-   **Smooth Animation**: 60FPS rendering with interpolated movement.
-   **Rounded Corners**: Modern visual style with rounded snake segments.
-   **Responsive Controls**: Input queue for precise handling and preventing self-collision on rapid turns.
-   **Score Tracking**: Real-time score display.

## Dependencies

This project requires **SDL2** and **SDL2_ttf**.

### Ubuntu/Debian
```bash
sudo apt-get install libsdl2-dev libsdl2-ttf-dev
```

## Build & Run

Compile the project using `make`:
```bash
make
```

Run the game:
```bash
./bin/snake
```

## Controls

-   **WASD** or **Arrow Keys**: Move the snake.
-   **ESC**: Quit the game.
