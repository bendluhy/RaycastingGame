#include <windows.h>
#include <vector>
#include <cstdint>
#include "Raycaster.h"
#include "HealthHUD.h"
#include "FlashlightOverlay.h"
#include "Door.h"

const int WIDTH = 320;
const int HEIGHT = 200;
std::vector<uint32_t> pixels(WIDTH * HEIGHT);

Raycaster rc(WIDTH, HEIGHT);
HealthHUD hud(WIDTH, HEIGHT);
FlashlightOverlay flashlight(WIDTH, HEIGHT);
DoorManager doorManager; // global for door state

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_DESTROY) { PostQuitMessage(0); return 0; }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int) {
    // screen size
    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);

    // map (with a door)
    std::vector<std::string> map = {
        "################",
        "#              #",
        "#   ##!#   ##  #",  // door in the middle (# ! # vertical)
        "#              #",
        "#              #",
        "#              #",
        "#              #",
        "#              #",
        "################"
    };
    rc.setMap(map);
    rc.setPlayer(2.5, 2.5, 0.0);

    // load doors from map
    doorManager.loadFromMap(map);

    // HUD setup
    hud.setHealth(100);

    // Flashlight setup
    flashlight.setBaseLight(0.2f);
    flashlight.setRadius(120.0f);
    flashlight.setIntensity(1.0f);

    // window
    WNDCLASS wc = {}; 
    wc.lpfnWndProc = WndProc; 
    wc.hInstance = hInst; 
    wc.lpszClassName = "RayWin";
    RegisterClass(&wc);
    HWND hwnd = CreateWindowEx(0, "RayWin", "Raycaster", WS_POPUP | WS_VISIBLE,
                               0, 0, screenW, screenH, 0, 0, hInst, 0);
    HDC hdc = GetDC(hwnd);
    ShowCursor(FALSE);

    BITMAPINFO bmi = {}; 
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = WIDTH; 
    bmi.bmiHeader.biHeight = -HEIGHT;
    bmi.bmiHeader.biPlanes = 1; 
    bmi.bmiHeader.biBitCount = 32; 
    bmi.bmiHeader.biCompression = BI_RGB;

    MSG msg;
    DWORD lastTick = GetTickCount();
    while (true) {
        while (PeekMessage(&msg, 0, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) return 0;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        DWORD now = GetTickCount();
        float dt = (now - lastTick) / 1000.0f;
        lastTick = now;

        // controls
        bool f  = GetAsyncKeyState('W') & 0x8000;
        bool b  = GetAsyncKeyState('S') & 0x8000;

        // turn with A/D
        bool tl = GetAsyncKeyState('A') & 0x8000;
        bool tr = GetAsyncKeyState('D') & 0x8000;

        // (strafe left/right optional)
        bool l  = 0;
        bool r  = 0;

        rc.update(dt, f, b, l, r, tl, tr);

        // update doors each frame
        doorManager.update(dt);

        rc.render(pixels);

        // toggle door with E
        if (GetAsyncKeyState('E') & 0x0001) {
            int px = (int)rc.getPlayerX();
            int py = (int)rc.getPlayerY();
            for (auto& d : doorManager.getDoors()) {
                if (abs(d.x - px) + abs(d.y - py) == 1) {
                    if (d.angle <= 0.01f) { // closed → open
                        d.opening = true;
                        d.targetAngle = 1.57f; // 90°
                    } else if (d.angle >= 1.56f) { // open → close
                        d.closing = true;
                        d.targetAngle = 0.0f;
                    }
                }
        }
}

        // flashlight overlay
        flashlight.render(pixels);

        // HUD overlay
        hud.render(pixels);

        StretchDIBits(hdc, 0, 0, screenW, screenH,
                      0, 0, WIDTH, HEIGHT,
                      pixels.data(), &bmi, DIB_RGB_COLORS, SRCCOPY);

        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
            PostMessage(hwnd, WM_CLOSE, 0, 0);

        if (GetAsyncKeyState('F') & 0x0001) {
            flashlight.toggle();
        }
    }
}
