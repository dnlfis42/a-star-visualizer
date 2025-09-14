#pragma once

#include <vector>

////////////////////////////////////////////////////////////////////////

enum class Dir
{
	nn,
	ne,
	ee,
	se,
	ss,
	sw,
	ww,
	nw,
	xx,
};

////////////////////////////////////////////////////////////////////////

struct Tile
{
	enum class State
	{
		empty,
		obstacle,
		start,
		finish,
		open_list,
		closed_list,
	};

	State state;
	Dir parent;
	Dir route;
};

////////////////////////////////////////////////////////////////////////

namespace world
{
	extern const int row;
	extern const int col;

	extern std::vector<std::vector<Tile>> grid;

	extern int start_row;
	extern int start_col;
	extern int finish_row;
	extern int finish_col;

	extern bool is_start_exist;
	extern bool is_finish_exist;

	////////////////////////////////////////////////////////////////////////

	void init();
	void clear();
}