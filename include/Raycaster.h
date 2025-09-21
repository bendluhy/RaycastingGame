#pragma once
#include <vector>
#include <string>
#include <cstdint>

class Raycaster {
public:
    Raycaster(int bufW, int bufH);

    void setMap(const std::vector<std::string>& map);
    void setPlayer(double x, double y, double angle);

    double getPlayerX() const;   // ✅ new
    double getPlayerY() const;   // ✅ new

    void update(float dt,
                bool forward, bool back,
                bool left, bool right,
                bool turnLeft, bool turnRight);

    void render(std::vector<uint32_t>& pixels);

private:
    bool isBlocked(int x, int y); // ✅ new

    int m_bufW, m_bufH;
    int m_mapW, m_mapH;
    std::vector<std::string> m_map;

    double m_px, m_py;   // player position
    double m_angle;      // player direction
};
