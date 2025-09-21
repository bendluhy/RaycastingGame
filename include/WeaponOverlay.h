#pragma once
#include <vector>
#include <cstdint>
#include <cstddef>   
class WeaponOverlay {
public:
    WeaponOverlay(int screenW, int screenH);

    void render(std::vector<uint32_t>& pixels);

private:
    int m_screenW, m_screenH;
};
