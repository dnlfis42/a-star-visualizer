#include "a_star.h"
#include "screen.h"
#include "world.h"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <windowsx.h>

#include <cstdio>

////////////////////////////////////////////////////////////////////////

static LPCWSTR class_name = L"A* Visualizer";

static bool is_erase_mode; // 타일 삭제 모드
static bool is_left_mouse_button_clicked; // 왼쪽 마우스 버튼 클릭 유무
static bool is_right_mouse_button_clicked; // 오른쪽 마우스 버튼 클릭 유무

////////////////////////////////////////////////////////////////////////

static LRESULT CALLBACK wnd_proc(HWND, UINT, WPARAM, LPARAM);

////////////////////////////////////////////////////////////////////////

int main()
{
	HINSTANCE h_instance;
	WNDCLASSEX wc{};
	HWND h_wnd;
	MSG msg;

	////////////////////////////////////

	h_instance = GetModuleHandle(nullptr);

	////////////////////////////////////

	wc.cbSize = sizeof(WNDCLASSEX);
	wc.style = CS_VREDRAW | CS_HREDRAW | CS_DBLCLKS;
	wc.lpfnWndProc = wnd_proc;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = h_instance;
	wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
	wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
	wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(WHITE_BRUSH));
	wc.lpszMenuName = nullptr;
	wc.lpszClassName = class_name;
	wc.hIconSm = LoadIcon(nullptr, IDI_APPLICATION);

	if (!RegisterClassEx(&wc))
	{
		fwprintf(stderr, L"RegisterClassEx() failed\n");
		return 1;
	}

	////////////////////////////////////

	h_wnd = CreateWindow(
		class_name,				// lpClassName
		L"A-STAR VISUALIZER",	// lpWindowName
		WS_OVERLAPPEDWINDOW,	// dwStyle
		CW_USEDEFAULT,			// x
		CW_USEDEFAULT,			// y
		700,					// nWidth
		500,					// nHeight
		nullptr,				// hWndParent
		nullptr,				// hMenu
		h_instance,				// hInstance
		nullptr					// lpParam
	);

	if (!h_wnd)
	{
		fwprintf(stderr, L"CreateWindow() failed\n");
		return 1;
	}

	ShowWindow(h_wnd, SW_SHOWNORMAL);
	UpdateWindow(h_wnd);

	////////////////////////////////////

	while (GetMessage(&msg, 0, 0, 0) > 0)
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	return static_cast<int>(msg.wParam);
}

////////////////////////////////////

LRESULT CALLBACK wnd_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	HDC h_dc;
	PAINTSTRUCT ps;

	switch (msg)
	{
	case WM_CREATE:
	{
		is_erase_mode = false;
		is_left_mouse_button_clicked = false;
		is_right_mouse_button_clicked = false;

		world::init();
		astar::init();
		screen::init();

		break;
	}
	case WM_DESTROY:
	{
		screen::cleanup();
		PostQuitMessage(0);
		break;
	}
	case WM_PAINT:
	{
		h_dc = BeginPaint(hwnd, &ps);
		screen::render(h_dc);
		EndPaint(hwnd, &ps);
		break;
	}
	case WM_KEYDOWN:
	{
		switch (wParam)
		{
		case 'C':
		case 'c':
			astar::clear();
			world::clear();
			InvalidateRect(hwnd, nullptr, true);
			break;
		case VK_SPACE:
			if (world::is_start_exist && world::is_finish_exist)
			{
				if (astar::state == astar::State::not_started)
				{
					astar::start();
					InvalidateRect(hwnd, nullptr, true);
				}
				else if (astar::state == astar::State::in_progress)
				{
					astar::next_step();
					InvalidateRect(hwnd, nullptr, true);
				}
			}
			break;
		}
		break;
	}
	case WM_MOUSEMOVE:
	{
		if (is_left_mouse_button_clicked)
		{
			Tile& tile = world::grid[GET_Y_LPARAM(lParam) / screen::tile_size][GET_X_LPARAM(lParam) / screen::tile_size];
			if (tile.state != Tile::State::start && tile.state != Tile::State::finish)
			{
				tile.state = is_erase_mode ? Tile::State::empty : Tile::State::obstacle;
			}
			InvalidateRect(hwnd, nullptr, true);
		}
		break;
	}
	case WM_LBUTTONDOWN:
	{
		is_left_mouse_button_clicked = true;
		Tile& tile = world::grid[GET_Y_LPARAM(lParam) / screen::tile_size][GET_X_LPARAM(lParam) / screen::tile_size];
		is_erase_mode = (tile.state == Tile::State::obstacle);
		break;
	}
	case WM_LBUTTONUP:
	{
		is_left_mouse_button_clicked = false;
		break;
	}
	case WM_LBUTTONDBLCLK:
	{
		int r = GET_Y_LPARAM(lParam) / screen::tile_size;
		int c = GET_X_LPARAM(lParam) / screen::tile_size;
		Tile& tile = world::grid[r][c];
		if (tile.state != Tile::State::start && tile.state != Tile::State::finish)
		{
			if (world::is_start_exist)
			{
				world::grid[world::start_row][world::start_col].state = Tile::State::empty;
			}
			else
			{
				world::is_start_exist = true;
			}

			tile.state = Tile::State::start;
			world::start_row = r;
			world::start_col = c;
			InvalidateRect(hwnd, nullptr, true);
		}
		break;
	}
	case WM_RBUTTONDBLCLK:
	{
		int r = GET_Y_LPARAM(lParam) / screen::tile_size;
		int c = GET_X_LPARAM(lParam) / screen::tile_size;
		Tile& tile = world::grid[r][c];
		if (tile.state != Tile::State::start && tile.state != Tile::State::finish)
		{
			if (world::is_finish_exist)
			{
				world::grid[world::finish_row][world::finish_col].state = Tile::State::empty;
			}
			else
			{
				world::is_finish_exist = true;
			}

			tile.state = Tile::State::finish;
			world::finish_row = r;
			world::finish_col = c;
			InvalidateRect(hwnd, nullptr, true);
		}
		break;
	}
	default:
		return DefWindowProc(hwnd, msg, wParam, lParam);
	}
	return 0;
}