#include "screen.h"

#include "a_star.h"
#include "world.h"

////////////////////////////////////////////////////////////////////////

using astar_state = astar::State;

////////////////////////////////////////////////////////////////////////

namespace screen
{
	int tile_size;

	////////////////////////////////////

	static const int min_render_ghf_tile_size = 64;
	static const int default_tile_size = 20;

	static HPEN h_grid_pen; // grid의 선을 그을 펜
	static HPEN h_route_pen; // 부모나 경로를 나타내는 선을 그을 펜

	static HBRUSH h_obstacle_brush; // 장애물 타일 색상을 가진 브러시
	static HBRUSH h_start_brush; // 출발 지점의 타일 색상을 가진 브러시
	static HBRUSH h_finish_brush; // 도착 지점의 타일 색상을 가진 브러시
	static HBRUSH h_open_list_brush; // open-list에 속해있는 타일 색상을 가진 브러시
	static HBRUSH h_closed_list_brush; // closed-list에 속해있는 타일 색상을 가진 브러시

	////////////////////////////////////////////////////////////////////////

	static void paint_tile(HDC h_dc);
	static void draw_route(HDC h_dc);
	static void draw_route(HDC h_dc, int mid_x, int mid_y, Dir dir);
	static void render_ghf(HDC h_dc);
	static void draw_grid(HDC h_dc);
	static void render_hint(HDC h_dc);

	////////////////////////////////////////////////////////////////////////

	void init()
	{
		tile_size = default_tile_size;

		////////////////////////////////////

		h_grid_pen = CreatePen(PS_SOLID, 1, RGB(185, 187, 190));
		h_route_pen = CreatePen(PS_SOLID, 1, RGB(204, 0, 2));

		h_obstacle_brush = CreateSolidBrush(RGB(98, 106, 108));
		h_start_brush = CreateSolidBrush(RGB(123, 179, 93));
		h_finish_brush = CreateSolidBrush(RGB(190, 70, 62));
		h_open_list_brush = CreateSolidBrush(RGB(105, 171, 206));
		h_closed_list_brush = CreateSolidBrush(RGB(244, 207, 15));
	}

	////////////////////////////////////

	void cleanup()
	{
		DeleteObject(h_grid_pen);
		DeleteObject(h_route_pen);

		DeleteObject(h_obstacle_brush);
		DeleteObject(h_start_brush);
		DeleteObject(h_finish_brush);
		DeleteObject(h_open_list_brush);
		DeleteObject(h_closed_list_brush);
	}

	////////////////////////////////////

	void render(HDC h_dc)
	{
		paint_tile(h_dc);
		if (astar::state == astar_state::in_progress || astar::state == astar_state::completed)
		{
			draw_route(h_dc);
		}
		if (tile_size >= min_render_ghf_tile_size)
		{
			// render_ghf(h_dc);
		}
		draw_grid(h_dc);
		// render_hint(h_dc);
	}

	////////////////////////////////////

	void paint_tile(HDC h_dc)
	{
		HPEN h_pen_prev = static_cast<HPEN>(SelectObject(h_dc, GetStockObject(NULL_PEN)));
		HBRUSH h_brush_prev = static_cast<HBRUSH>(GetCurrentObject(h_dc, OBJ_BRUSH));

		////////////////////////////////////

		bool need_paint;
		int x;
		int y = 0;

		for (int r = 0; r < world::row; ++r)
		{
			x = 0;
			for (int c = 0; c < world::col; ++c)
			{
				need_paint = true;

				switch (world::grid[r][c].state)
				{
				case Tile::State::empty:
					need_paint = false;
					break;
				case Tile::State::obstacle:
					SelectObject(h_dc, h_obstacle_brush);
					break;
				case Tile::State::start:
					SelectObject(h_dc, h_start_brush);
					break;
				case Tile::State::finish:
					SelectObject(h_dc, h_finish_brush);
					break;
				case Tile::State::open_list:
					SelectObject(h_dc, h_open_list_brush);
					break;
				case Tile::State::closed_list:
					SelectObject(h_dc, h_closed_list_brush);
					break;
				}

				if (need_paint)
				{
					Rectangle(h_dc, x, y, x + tile_size + 1, y + tile_size + 1);
				}

				x += tile_size;
			}
			y += tile_size;
		}

		////////////////////////////////////

		SelectObject(h_dc, h_pen_prev);
		SelectObject(h_dc, h_brush_prev);
	}

	////////////////////////////////////

	void draw_route(HDC h_dc)
	{
		HPEN h_pen_prev = static_cast<HPEN>(SelectObject(h_dc, h_route_pen));

		////////////////////////////////////

		for (int r = 0; r < world::row; ++r)
		{
			for (int c = 0; c < world::col; ++c)
			{
				Tile& tile = world::grid[r][c];
				if (tile.state != Tile::State::empty && tile.state != Tile::State::obstacle)
				{
					draw_route(h_dc, c * tile_size + tile_size / 2, r * tile_size + tile_size / 2, tile.parent);
					draw_route(h_dc, c * tile_size + tile_size / 2, r * tile_size + tile_size / 2, tile.route);
				}
			}
		}

		////////////////////////////////////

		SelectObject(h_dc, h_pen_prev);
	}

	////////////////////////////////////

	void draw_route(HDC h_dc, int mid_x, int mid_y, Dir dir)
	{
		int half_tile_size = tile_size / 2;
		int dest_x = mid_x;
		int dest_y = mid_y;
		bool need_draw = true;

		switch (dir)
		{
		case Dir::xx:
			need_draw = false;
			break;
		case Dir::nn:
			dest_y -= half_tile_size;
			break;
		case Dir::ne:
			dest_x += half_tile_size;
			dest_y -= half_tile_size;
			break;
		case Dir::ee:
			dest_x += half_tile_size;
			break;
		case Dir::se:
			dest_x += half_tile_size;
			dest_y += half_tile_size;
			break;
		case Dir::ss:
			dest_y += half_tile_size;
			break;
		case Dir::sw:
			dest_x -= half_tile_size;
			dest_y += half_tile_size;
			break;
		case Dir::ww:
			dest_x -= half_tile_size;
			break;
		case Dir::nw:
			dest_x -= half_tile_size;
			dest_y -= half_tile_size;
			break;
		}

		if (need_draw)
		{
			MoveToEx(h_dc, mid_x, mid_y, nullptr);
			LineTo(h_dc, dest_x, dest_y);
		}
	}

	////////////////////////////////////

	void render_ghf(HDC h_dc)
	{

	}

	////////////////////////////////////

	void draw_grid(HDC h_dc)
	{
		HPEN h_pen_prev = static_cast<HPEN>(SelectObject(h_dc, h_grid_pen));

		////////////////////////////////////

		int x = 0;
		int y = 0;
		int height_size = world::row * tile_size;
		int width_size = world::col * tile_size;

		for (int w = 0; w <= world::col; ++w)
		{
			MoveToEx(h_dc, x, 0, nullptr);
			LineTo(h_dc, x, height_size);
			x += tile_size;
		}

		for (int h = 0; h <= world::row; ++h)
		{
			MoveToEx(h_dc, 0, y, nullptr);
			LineTo(h_dc, width_size, y);
			y += tile_size;
		}

		////////////////////////////////////

		SelectObject(h_dc, h_pen_prev);
	}

	////////////////////////////////////

	void render_hint(HDC h_dc)
	{

	}
}