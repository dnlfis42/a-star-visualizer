#include "world.h"

////////////////////////////////////////////////////////////////////////

using std::vector;

////////////////////////////////////////////////////////////////////////

namespace world
{
	const int row = 50;
	const int col = 90;

	vector<vector<Tile>> grid;

	int start_row;
	int start_col;
	int finish_row;
	int finish_col;

	bool is_start_exist;
	bool is_finish_exist;

	////////////////////////////////////////////////////////////////////////

	void init()
	{
		grid.resize(row, vector<Tile>(col));
		for (auto& line : grid)
		{
			for (auto& tile : line)
			{
				tile.state = Tile::State::empty;
				tile.parent = Dir::xx;
				tile.route = Dir::xx;
			}
		}

		is_start_exist = false;
		is_finish_exist = false;
	}

	////////////////////////////////////

	void clear()
	{
		for (auto& line : grid)
		{
			for (auto& tile : line)
			{
				tile.state = Tile::State::empty;
				tile.parent = Dir::xx;
				tile.route = Dir::xx;
			}
		}

		is_start_exist = false;
		is_finish_exist = false;
	}
}