#include "HealthHUD.h"

HealthHUD::HealthHUD(int screenW, int screenH)
    : m_screenW(screenW), m_screenH(screenH), m_health(100) {}

void HealthHUD::setHealth(int hp) {
    m_health = std::max(0, std::min(100, hp));
}

int HealthHUD::getHealth() const {
    return m_health;
}

void HealthHUD::render(std::vector<uint32_t>& pixels) {
    if (pixels.size() != (size_t)(m_screenW * m_screenH)) return;

    // HUD bar dimensions
    int barHeight = 20;
    int barWidth = m_screenW / 4; // quarter of the screen width
    int x0 = 0;                  // left margin
    int y0 = m_screenH - barHeight; // bottom margin

    // Outline color (white)
    uint32_t outline = 0xFFFFFF;

    // Health fill color (green to red)
    int healthWidth = (barWidth * m_health) / 100;
    uint32_t fill = (m_health > 50) ? 0x00FF00 : 0xFF0000; // green if >50, else red

    // Draw outline
    for (int y = 0; y < barHeight; y++) {
        for (int x = 0; x < barWidth; x++) {
            if (y == 0 || y == barHeight-1 || x == 0 || x == barWidth-1) {
                pixels[(y0+y) * m_screenW + (x0+x)] = outline;
            }
        }
    }

    // Draw health fill
    for (int y = 1; y < barHeight-1; y++) {
        for (int x = 1; x < healthWidth-1; x++) {
            pixels[(y0+y) * m_screenW + (x0+x)] = fill;
        }
    }
}
