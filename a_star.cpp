#include "a_star.h"

#include "world.h"

#include <algorithm>
#include <list>
#include <vector>

////////////////////////////////////////////////////////////////////////

using std::list;
using std::vector;
using tile_state = Tile::State;

////////////////////////////////////////////////////////////////////////

namespace astar
{
	State state;

	////////////////////////////////////

	static const int dx[8] = { 0,-1,-1,-1,0,1,1,1 };
	static const int dy[8] = { 1,1,0,-1,-1,-1,0,1 };
	static const int cost[8] = { 10,14,10,14,10,14,10,14 };

	static int start_x;
	static int start_y;
	static int finish_x;
	static int finish_y;

	static vector<vector<Node>> grid;
	static list<Node*> open_list;

	////////////////////////////////////////////////////////////////////////

	static int heuristic(int x, int y);
	static 	Node* min_node();
	static 	void complete();

	////////////////////////////////////////////////////////////////////////

	void init()
	{
		grid.resize(world::row, vector<Node>(world::col));
		for (int y = 0; y < world::row; ++y)
		{
			for (int x = 0; x < world::col; ++x)
			{
				Node& node = grid[y][x];
				node.x = x;
				node.y = y;
				node.g = 0;
				node.h = 0;
				node.parent_x = -1;
				node.parent_y = -1;
			}
		}

		state = State::not_started;
	}

	////////////////////////////////////

	void clear()
	{
		for (auto& line : grid)
		{
			for (auto& node : line)
			{
				node.g = 0;
				node.h = 0;
				node.parent_x = -1;
				node.parent_y = -1;
			}
		}
		open_list.clear();
		state = State::not_started;
	}

	////////////////////////////////////

	void start()
	{
		start_x = world::start_col;
		start_y = world::start_row;
		finish_x = world::finish_col;
		finish_y = world::finish_row;

		grid[start_y][start_x].h = heuristic(start_x, start_y);

		for (int i = 0; i < 8; ++i)
		{
			int nx = start_x + dx[i];
			int ny = start_y + dy[i];

			if (nx < 0 || nx >= world::col || ny < 0 || ny >= world::row) // ¸Ê ¹þ¾î³²
			{
				continue;
			}

			if (world::grid[ny][nx].state == tile_state::obstacle) // Àå¾Ö¹°
			{
				continue;
			}

			grid[ny][nx].g += cost[i];
			grid[ny][nx].h = heuristic(nx, ny);
			grid[ny][nx].parent_x = start_x;
			grid[ny][nx].parent_y = start_y;

			if (world::grid[ny][nx].state != tile_state::finish)
			{
				world::grid[ny][nx].state = tile_state::open_list;
			}
			world::grid[ny][nx].parent = static_cast<Dir>(i);

			open_list.push_back(&grid[ny][nx]);
		}

		state = State::in_progress;
	}

	////////////////////////////////////

	void next_step()
	{
		if (open_list.empty())
		{
			return;
		}

		Node* node = min_node();

		if (node->x == finish_x && node->y == finish_y)
		{
			state = State::completed;
			complete();
			return;
		}

		world::grid[node->y][node->x].state = tile_state::closed_list;

		for (int i = 0; i < 8; ++i)
		{
			int nx = node->x + dx[i];
			int ny = node->y + dy[i];

			if (nx < 0 || nx >= world::col || ny < 0 || ny >= world::row) // ¸Ê ¹þ¾î³²
			{
				continue;
			}

			Tile& tile = world::grid[ny][nx];
			if (tile.state == tile_state::obstacle || tile.state == tile_state::closed_list || tile.state == tile_state::start)
			{
				continue;
			}

			int g = node->g + cost[i];
			if (tile.state == tile_state::open_list)
			{
				if (g < grid[ny][nx].g)
				{
					grid[ny][nx].g = g;
					grid[ny][nx].parent_x = node->x;
					grid[ny][nx].parent_y = node->y;

					tile.parent = static_cast<Dir>(i);
				}
				continue;
			}

			// tile.state°¡ tile_state::empty ÀÎ ³ëµåµé
			grid[ny][nx].g = g;
			grid[ny][nx].h = heuristic(nx, ny);
			grid[ny][nx].parent_x = node->x;
			grid[ny][nx].parent_y = node->y;

			if (tile.state != tile_state::finish)
			{
				tile.state = tile_state::open_list;
			}
			tile.parent = static_cast<Dir>(i);

			open_list.push_back(&grid[ny][nx]);
		}
	}

	////////////////////////////////////

	int heuristic(int x, int y)
	{
		return (std::abs(finish_x - x) + std::abs(finish_y - y)) * 10;
	}

	////////////////////////////////////

	Node* min_node()
	{
		auto res = open_list.begin();
		int f = (*res)->g + (*res)->h;

		for (auto it = open_list.begin(); it != open_list.end(); ++it)
		{
			int nf = (*it)->g + (*it)->h;
			if (nf <= f)
			{
				res = it;
				f = nf;
			}
		}
		Node* result = *res;
		open_list.erase(res);
		return result;
	}

	////////////////////////////////////

	void complete()
	{
		Node* node = &grid[finish_y][finish_x];
		while (node->x != start_x || node->y != start_y)
		{
			Node* parent = &grid[node->parent_y][node->parent_x];

			int x = parent->x - node->x;
			int y = parent->y - node->y;
			for (int i = 0; i < 8; ++i)
			{
				if (dx[i] == x && dy[i] == y)
				{
					world::grid[node->parent_y][node->parent_x].route = static_cast<Dir>(i);
					break;
				}
			}

			node = parent;
		}
	}
}