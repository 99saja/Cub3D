*This project has been created as part of the 42 curriculum by sal-bost, salrowwa.*

# cub3D

A first-person 3D maze renderer built from scratch in C, using the raycasting technique popularized by *Wolfenstein 3D* the world's first FPS.

## Description

The goal of cub3D is to render a dynamic, first-person 3D view of a 2D maze using raycasting, a rendering method that simulates a 3D perspective by casting rays from the player's position and calculating wall distances to determine what should be drawn on screen and how tall it should appear.


### Map Parsing

The cub3D executable takes a single `.cub` file as its argument. The scene file must contain:

- Texture paths for all four wall orientations: `NO`, `SO`, `EA`, `WE` (each followed by a valid path to an XPM image)
- Floor and ceiling colors: a line starting with `F` (floor) and `C` (ceiling), each followed by an RGB triplet
- A map made up only of: empty space, `1` (wall), `0` (floor), and `N`/`S`/`E`/`W` (the player's starting position and facing direction)

Map rules enforced by the parser:

- The map does not need to be rectangular, but it must be fully enclosed by walls
- Empty spaces are permitted but must still be enclosed the player can never reach them
- Exactly one player start position must be present

Example of a valid (non rectangular) map:

```
NO textures/wall_n.xpm
SO textures/wall_s.xpm
WE textures/wall_w.xpm
EA textures/wall_e.xpm

F 220,100,0
C 225,30,0

        1111111111111111111111111
        1000000000110000000000001
        1011000001110000000000001
        1001000000000000000000001
111111111011000001110000000000001
100000000011000001110111111111111
11110111111111011100000010001
11110111111111011101010010001
11000000110101011100000010001
10000000000000001100000010001
10000000000000001101010010001
11000001110101011111011110N0111
11110111 1110101 101111010001
11111111 1111111 111111111111
```

### Raycasting

For every column of the window, a ray is cast outward from the player's position at an angle determined by the player's viewing direction and the field of view (FOV). The ray advances in small steps until it hits a wall, at which point the Euclidean distance between the player and the impact point is computed. This distance is then corrected for the fisheye effect and used to calculate the height of the vertical wall slice to draw on screen closer walls appear taller, farther walls appear shorter.

Key parameters used in the algorithm:

| Attribute | Description | Value |
|---|---|---|
| FOV | Field of view of the player | 60º |
| HFOV | Half of the player's FOV | 30º |
| Ray angle | Direction of the player's view (N/S/E/W) | 270º / 90º / 180º / 0º |
| Ray increment angle | Angle delta between consecutive rays | `2 * HFOV / window_width` |
| Precision | Step size per iteration | 50 |
| Limit | Maximum view distance | 11 |

Once a wall is hit, its orientation (N/S/E/W) determines which texture is sampled, and the corresponding column of pixels is copied (and stretched if necessary) onto the vertical strip being drawn.

## Instructions

### Installation & Setup

#### 1. Clone the Project
Clone the repository from Intra and navigate into the project directory:

```bash
git clone <project_intra_repository_url> cub3d
cd cub3d
```

#### 2. Code Quality Check

Ensure the source code complies with the 42 Norminette standards:

```bash
norminette
```

#### 3. miniLibX Dependency

This project requires the **miniLibX** library for Linux. Clone it from Intra, rename it to `mlx`, and place it inside the project root:

```bash
mv minilibx-linux mlx
```
---
### Compilation & Makefile Testing

Test the Makefile rules to ensure the build system works correctly and complies with the project requirements:

* **Compile the project:**
```bash
make

```
* **Check for relinking:** Run `make` a second time. It should say the target is up to date and **must not** recompile or relink any files.
```bash
make
```
* **Clean object files:** Verify that all `.o` files are removed, but the executable remains.
```bash
make clean
```
* **Full clean:** Verify that both object files and the `cub3D` binary are completely removed.
```bash
make fclean
```


* **Rebuild and Launch:** Recompile everything cleanly to run the game.
```bash
make 
```
---

### How to Play

#### Running the Game

To start the game, provide the path to a valid `.cub` map file as an argument:

```bash
./cub3D maps/valid_map.cub

```

### Checking for memory leaks

To verify there are no memory leaks or invalid memory accesses, run the program through `valgrind`:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./cub3D maps/valid_map.cub
```

### Execution

```bash
./cub3D path/to/map.cub
```

### Controls

| Key | Action |
|---|---|
| `W` `A` `S` `D` | Move forward / left / backward / right |
| `←` `→` | Rotate the camera left / right |
| `ESC`  | Quit the game |
| Window's close button | Quit the game cleanly |

### Makefile rules

```bash
make        # compiles the mandatory part
make clean  # removes object files
make fclean # removes object files and the executable
make re     # fclean + make
```


## Resources

- [Lode's Computer Graphics Tutorial — Raycasting](https://lodev.org/cgtutor/raycasting.html)
- [42 minilibX documentation — harm-smits.github.io](https://harm-smits.github.io/42docs/libs/minilibx/getting_started.html)
- [Xlib overview — tronche.com](https://tronche.com/gui/x/xlib/introduction/overview.html)
- [YouTube — Make Your Own Raycaster Part 1](https://www.youtube.com/watch?v=gYRrGTC7GtA)

### AI Usage
In accordance with the 42 AI guidelines, AI tools were utilized during the development of this project as follows:

-**Tasks Assisted:** Used primarily as a learning assistant to break down and clarify the complex mathematical and graphical concepts involved in the project.

-**Specific Parts:** Explaining the underlying logic of the DDA (Digital Differential Analysis) algorithm, visualizing vector rotations for camera movement.
