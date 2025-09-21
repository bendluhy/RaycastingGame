#include "WeaponOverlay.h"

WeaponOverlay::WeaponOverlay(int screenW, int screenH)
    : m_screenW(screenW), m_screenH(screenH) {}

void WeaponOverlay::render(std::vector<uint32_t>& pixels) {
    if (pixels.size() != (size_t)(m_screenW * m_screenH)) return;

    // weapon dimensions (scale as needed)
    int gunW = m_screenW / 6;
    int gunH = m_screenH / 4;

    // bottom-center placement
    int x0 = (m_screenW - gunW) / 2;
    int y0 = m_screenH - gunH - 5;

    uint32_t colorMain = 0x888888; // gray
    uint32_t colorBarrel = 0x222222; // darker gray
    uint32_t colorHighlight = 0xFFFFFF; // white edge

    for (int y = 0; y < gunH; y++) {
        for (int x = 0; x < gunW; x++) {
            int px = x0 + x;
            int py = y0 + y;

            // outline
            if (x == 0 || y == 0 || x == gunW - 1 || y == gunH - 1) {
                pixels[py * m_screenW + px] = colorHighlight;
            }
            else {
                // barrel section (top)
                if (y < gunH / 3) {
                    pixels[py * m_screenW + px] = colorBarrel;
                }
                // main body
                else {
                    pixels[py * m_screenW + px] = colorMain;
                }
            }
        }
    }
}
