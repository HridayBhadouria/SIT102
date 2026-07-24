#include "splashkit.h"
#include <string>  // Needed for std::to_string

const int MAX_MAP_ROWS = 10;
const int MAX_MAP_COLS = 10;

const int TILE_WIDTH = 60;
const int TILE_HEIGHT = 60;

typedef enum
{
  WATER_TILE,
  GRASS_TILE,
  DIRT_TILE,
  SAND_TILE
} tile_kind;

typedef struct
{
  tile_kind kind;
} tile_data;

typedef struct
{
  tile_data tiles[MAX_MAP_COLS][MAX_MAP_ROWS];
} map_data;

void init_map(map_data &map)
{
  for (int c = 0; c < MAX_MAP_COLS; c++)
  {
    for (int r = 0; r < MAX_MAP_ROWS; r++)
    {
      map.tiles[c][r].kind = GRASS_TILE;
    }
  }
}

color color_for_tile_kind(tile_kind kind)
{
  switch (kind)
  {
  case WATER_TILE:
    return color_blue();
  case GRASS_TILE:
    return color_lawn_green();
  case SAND_TILE:
    return color_blanched_almond();
  case DIRT_TILE:
    return color_rosy_brown();
  default:
    return color_white();
  }
}

string name_for_tile_kind(tile_kind kind)
{
  switch (kind)
  {
  case WATER_TILE:
    return "Water";
  case GRASS_TILE:
    return "Grass";
  case SAND_TILE:
    return "Sand";
  case DIRT_TILE:
    return "Dirt";
  default:
    return "Unknown";
  }
}

void draw_tile(const tile_data &tile, double x, double y)
{
  color tile_color = color_for_tile_kind(tile.kind);
  fill_rectangle(tile_color, x, y, TILE_WIDTH, TILE_HEIGHT);
  draw_rectangle(COLOR_BLACK, x, y, TILE_WIDTH, TILE_HEIGHT); // outline
}

void draw_map(const map_data &map)
{
  for (int c = 0; c < MAX_MAP_COLS; c++)
  {
    for (int r = 0; r < MAX_MAP_ROWS; r++)
    {
      draw_tile(map.tiles[c][r], c * TILE_WIDTH, r * TILE_HEIGHT);
    }
  }
}

void change_tile_kind(tile_data &tile)
{
  tile.kind = static_cast<tile_kind>((tile.kind + 1) % 4); // cycle through 0-3
}

int main()
{
  open_window("Map Explorer Editor", MAX_MAP_COLS * TILE_WIDTH, MAX_MAP_ROWS * TILE_HEIGHT + 40);

  map_data map;
  init_map(map);

  string selected_tile_info = "";

  while (!quit_requested())
  {
    process_events();

    if (mouse_clicked(LEFT_BUTTON))
    {
      int col = static_cast<int>(mouse_x()) / TILE_WIDTH;
      int row = static_cast<int>(mouse_y()) / TILE_HEIGHT;

      if (col >= 0 && col < MAX_MAP_COLS && row >= 0 && row < MAX_MAP_ROWS)
      {
        change_tile_kind(map.tiles[col][row]);
        selected_tile_info = "Changed tile at (" + std::to_string(col) + ", " + std::to_string(row) + ") to " +
                             name_for_tile_kind(map.tiles[col][row].kind);
      }
    }

    clear_screen(COLOR_WHITE);
    draw_map(map);

    // UI bottom bar
    fill_rectangle(COLOR_GRAY, 0, MAX_MAP_ROWS * TILE_HEIGHT, screen_width(), 40);
    draw_text(selected_tile_info, COLOR_BLACK, 10, MAX_MAP_ROWS * TILE_HEIGHT + 10);

    refresh_screen(60);
  }

  return 0;
}