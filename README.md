# so_long

A small 2D game in C with MiniLibX: collect every item on the map, then reach the exit. 42 project.

Score: **100/100**

## Build and run

On Linux, the X11 and Xext development packages are required (`libx11-dev` and `libxext-dev` on Debian and Ubuntu). MiniLibX is included for Linux and macOS, and the Makefile picks the right one.

```bash
make
./so_long maps/map1.ber
```

Run it from the repository root, because the images are loaded from `imgs/`.

| Key | Action |
|---|---|
| `W` `A` `S` `D` | Move |
| `Esc` | Quit |

The number of moves is printed in the terminal.

## Maps

A map is a text file with the `.ber` extension:

| Character | Meaning |
|---|---|
| `1` | Wall |
| `0` | Floor |
| `P` | Player start (exactly one) |
| `E` | Exit (exactly one) |
| `C` | Item to collect (at least one) |

Before starting, the game checks that the map is rectangular, surrounded by walls, and that the player can reach every item and the exit. Reachability is checked with a flood fill. The `maps/` directory also contains invalid maps for testing these checks.

## Limitations

- The code does not compile as is with GCC 15, which treats the `mlx_hook` callback types as errors.
- There are no enemies or animations (bonus part).

## Structure

| Path | Content |
|---|---|
| `srcs/`, `includes/` | Game code |
| `maps/`, `imgs/` | Maps and textures |
| `mlx_linux/`, `mlx_mac/` | MiniLibX |
| `libft/` | Bundled copy of my C library |
