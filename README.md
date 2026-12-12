# cub3D

A small first-person 3D maze written in C with raycasting and MiniLibX. It is a 42 curriculum project, made at 42 Kocaeli by humanur and sedemir.

![Bonus version](images/cub3d_bonus_demo.gif)

## Screenshots

Left: mandatory version. Right: bonus version, with the minimap in the top left corner.

<p>
  <img src="images/cub3d_mandatory.png" width="49%" alt="Mandatory version">
  <img src="images/cub3d_bonus.png" width="49%" alt="Bonus version">
</p>

## Mandatory and bonus

**Mandatory**
- Walls drawn with raycasting, with a different texture for each wall direction
- Floor and ceiling colors read from the map file
- Move and turn inside the maze

**Bonus**
- Minimap
- Mouse look, which can be switched on and off
- A bigger example map

## Controls

| Key | Action |
|-----|--------|
| `W` `A` `S` `D` | Move |
| `←` `→` | Turn left and right |
| `M` | Mouse look on and off (bonus only) |
| `ESC` | Quit |

## Map file

The `.cub` file has the four wall textures, the floor and ceiling colors, then the map:

```
NO ./mandatory/textures/north_64.xpm
SO ./mandatory/textures/south_64.xpm
WE ./mandatory/textures/west_64.xpm
EA ./mandatory/textures/east_64.xpm

F 50,60,60
C 135,206,250

1111111
1000001
10S0001
1111111
```

- `1` is a wall and `0` is empty floor
- `N`, `S`, `E` or `W` is the start position and the direction the player looks at
- `F` is the floor color and `C` is the ceiling color, as `R,G,B`

The program checks the file extension and that the map is closed by walls. It prints `Error` and a message if something is wrong.

## Build and run

You need Linux, `gcc`, `make` and the X11 development libraries:

```
sudo apt install gcc make libx11-dev libxext-dev libbsd-dev zlib1g-dev
```

Mandatory version:

```
make
./cub3D mandatory/maps/map.cub
```

Bonus version:

```
make bonus
./cub3D_bonus bonus/maps/bigmap.cub
```

## Project structure

```
cub3d-StudioSparkle/
├── Makefile
├── mandatory/
│   ├── src/           # game code
│   │   └── parsing/   # map file parsing and checks
│   ├── includes/      # headers, libft and MiniLibX
│   ├── maps/
│   └── textures/
└── bonus/             # same layout, plus the minimap and mouse look
```
