#pragma once
#include <vector>
#include <cstdint>
#include <algorithm>

class HealthHUD {
public:
    HealthHUD(int screenW, int screenH);

    void setHealth(int hp);
    int  getHealth() const;

    void render(std::vector<uint32_t>& pixels);

private:
    int m_screenW, m_screenH;
    int m_health; // 0–100
};
