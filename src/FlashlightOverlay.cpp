#include "FlashlightOverlay.h"
#include <algorithm>
#include <cmath>

FlashlightOverlay::FlashlightOverlay(int screenW, int screenH)
    : m_screenW(screenW), m_screenH(screenH),
      m_radius(120.0f), m_intensity(1.0f),
      m_baseLight(0.2f), m_on(true) {}

void FlashlightOverlay::setRadius(float r) { m_radius = r; }
void FlashlightOverlay::setIntensity(float i) { m_intensity = i; }
void FlashlightOverlay::setBaseLight(float b) { m_baseLight = b; }

void FlashlightOverlay::toggle() { m_on = !m_on; }
bool FlashlightOverlay::isOn() const { return m_on; }

void FlashlightOverlay::render(std::vector<uint32_t>& pixels) {
    if (pixels.size() != m_screenW * m_screenH) return;

    int cx = m_screenW / 2;
    int cy = m_screenH / 2;
    float r2 = m_radius * m_radius;

    for (int y = 0; y < m_screenH; y++) {
        for (int x = 0; x < m_screenW; x++) {
            int dx = x - cx;
            int dy = y - cy;
            float dist2 = static_cast<float>(dx * dx + dy * dy);

            uint32_t col = pixels[y * m_screenW + x];
            uint8_t r = (col >> 16) & 0xFF;
            uint8_t g = (col >> 8) & 0xFF;
            uint8_t b = col & 0xFF;

            float factor = m_baseLight;

            if (m_on) {
                if (dist2 < r2) {
                    float falloff = 1.0f - (dist2 / r2);
                    falloff = std::max(m_baseLight, falloff * m_intensity);
                    factor = falloff;
                }
            }

            r = static_cast<uint8_t>(r * factor);
            g = static_cast<uint8_t>(g * factor);
            b = static_cast<uint8_t>(b * factor);

            pixels[y * m_screenW + x] = (r << 16) | (g << 8) | b;
        }
    }
}
