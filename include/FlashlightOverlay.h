#pragma once
#include <vector>
#include <cstdint>

class FlashlightOverlay {
public:
    FlashlightOverlay(int screenW, int screenH);

    void render(std::vector<uint32_t>& pixels);

    void setRadius(float r);
    void setIntensity(float i);
    void setBaseLight(float b);

    void toggle();       // turn flashlight on/off
    bool isOn() const;   // check state

private:
    int m_screenW, m_screenH;
    float m_radius;      // flashlight reach
    float m_intensity;   // brightness multiplier
    float m_baseLight;   // ambient brightness (0–1)
    bool m_on;
};
