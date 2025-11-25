#include "wtaPolygon.hpp"

constexpr auto ITER(16u);
constexpr auto SCALE(2.);

void GenerateDragonCurvePoints(UINT iter, const wta::Point_t& p1, const wta::Point_t& p2, wta::iPolygon_t& pv)
{
	if(iter)
	{
		const auto ap(p1 + p2);
		const auto bp(p2 - p1);
		auto cp(bp);
		cp.swap();
		cp.setx(-cp.getx());
		cp /= SCALE;
		const auto dp(ap / SCALE);
		const auto ep(cp + dp);

		GenerateDragonCurvePoints(iter - 1, p1, ep, pv);
		pv.pop_back();
		GenerateDragonCurvePoints(iter - 1, ep, p2, pv);
	}
	else
	{
		pv.push_back(p1.getPOINT());
		pv.push_back(p2.getPOINT());
	}
}

void DrawDragonCurve(HDC hdc, UINT iter, const wta::Point_t& cp, double size)
{
	const wta::Point_t p1(cp.getx() - size / SCALE, cp.gety());
	const wta::Point_t p2(cp.getx() + size / SCALE, cp.gety());
	wta::iPolygon_t pv;

	GenerateDragonCurvePoints(iter, p1, p2, pv);

	for(std::size_t i{}; i < pv.size() - 1; ++i)
	{
		const auto& p1(pv[i]);
		const auto& p2(pv[i + 1]);
		MoveToEx(hdc, p1.getx(), p1.gety(), nullptr);
		LineTo(hdc, p2.getx(), p2.gety());
	}
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	LRESULT ret{};

	switch(msg)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		break;

	case WM_KEYDOWN:
		if(wParam == VK_ESCAPE)
		{
			PostMessageW(hwnd, WM_CLOSE, wParam, lParam);
		}
		break;

	case WM_PAINT:
	{
		PAINTSTRUCT ps{};
		auto hdc(BeginPaint(hwnd, &ps));

		RECT rc{};
		GetClientRect(hwnd, &rc);

		auto brush(static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
		FillRect(hdc, &rc, brush);

		const wta::iPoint_t LeftTop(rc.left, rc.top);
		const wta::iPoint_t RightBottom(rc.right, rc.bottom);
		const auto dimensions(RightBottom - LeftTop);

		const auto size(dimensions.min() / 2.5);
		const wta::Point_t fdimensions(dimensions);
		const auto dimScale(fdimensions / SCALE);

		auto hPen(CreatePen(PS_SOLID, 1, wta::WHITE));
		auto oldPen(SelectObject(hdc, hPen));

		DrawDragonCurve(hdc, ITER, dimScale, size);

		SelectObject(hdc, oldPen);
		DeleteObject(hPen);
		EndPaint(hwnd, &ps);
		break;
	}

	case WM_SIZE:
		InvalidateRect(hwnd, nullptr, TRUE);
		break;

	default:
		ret = DefWindowProcW(hwnd, msg, wParam, lParam);
	}

	return ret;
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow)
{
	const WNDCLASSEXW wc
	{
		.cbSize{sizeof(WNDCLASSEXW)},
		.style{CS_HREDRAW | CS_VREDRAW},
		.lpfnWndProc{WindowProc},
		.cbClsExtra{},
		.cbWndExtra{},
		.hInstance{hInstance},
		.hIcon{LoadIconW(nullptr, IDI_APPLICATION)},
		.hCursor{LoadCursorW(nullptr, IDC_ARROW)},
		.hbrBackground{static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH))},
		.lpszMenuName{nullptr},
		.lpszClassName{L"LevyDragonBWClass"},
		.hIconSm{}
	};

	if(!RegisterClassExW(&wc))
	{
		return EXIT_FAILURE;
	}

	const wta::iPoint_t dimensions(800, 600);
	auto hwnd(CreateWindowExW(0, wc.lpszClassName, L"Levy Dragon BW", WS_OVERLAPPEDWINDOW | WS_VISIBLE,
		CW_USEDEFAULT, CW_USEDEFAULT, dimensions.getx(), dimensions.gety(), nullptr, nullptr, hInstance, nullptr));

	if(!hwnd)
	{
		return EXIT_FAILURE;
	}

	ShowWindow(hwnd, nCmdShow);
	UpdateWindow(hwnd);

	MSG msg{};

	while(GetMessageW(&msg, nullptr, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}

	return static_cast<int>(msg.wParam);
}
