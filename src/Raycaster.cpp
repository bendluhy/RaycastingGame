#include "Raycaster.h"
#include "Door.h"
#include <cmath>
#include <algorithm>

extern DoorManager doorManager; // declared in main.cpp

Raycaster::Raycaster(int bufW, int bufH)
    : m_bufW(bufW), m_bufH(bufH),
      m_px(1.5), m_py(1.5), m_angle(0.0),
      m_mapW(0), m_mapH(0) {}

void Raycaster::setMap(const std::vector<std::string>& map) {
    m_map = map;
    m_mapH = (int)map.size();
    m_mapW = (m_mapH > 0) ? (int)map[0].size() : 0;
}

void Raycaster::setPlayer(double x, double y, double angle) {
    m_px = x;
    m_py = y;
    m_angle = angle;
}

double Raycaster::getPlayerX() const { return m_px; }
double Raycaster::getPlayerY() const { return m_py; }

void Raycaster::update(float dt, bool forward, bool back,
                       bool left, bool right,
                       bool turnLeft, bool turnRight) {
    const double moveSpeed = 3.0;
    const double rotSpeed  = 2.0;

    if (turnLeft)  m_angle -= rotSpeed * dt;
    if (turnRight) m_angle += rotSpeed * dt;

    double dx = std::cos(m_angle);
    double dy = std::sin(m_angle);

    if (forward) {
        double nx = m_px + dx * moveSpeed * dt;
        double ny = m_py + dy * moveSpeed * dt;
        if (!isBlocked((int)nx, (int)ny)) { m_px = nx; m_py = ny; }
    }
    if (back) {
        double nx = m_px - dx * moveSpeed * dt;
        double ny = m_py - dy * moveSpeed * dt;
        if (!isBlocked((int)nx, (int)ny)) { m_px = nx; m_py = ny; }
    }
    if (left) { // strafe left
        double nx = m_px - dy * moveSpeed * dt;
        double ny = m_py + dx * moveSpeed * dt;
        if (!isBlocked((int)nx, (int)ny)) { m_px = nx; m_py = ny; }
    }
    if (right) { // strafe right
        double nx = m_px + dy * moveSpeed * dt;
        double ny = m_py - dx * moveSpeed * dt;
        if (!isBlocked((int)nx, (int)ny)) { m_px = nx; m_py = ny; }
    }
}

bool Raycaster::isBlocked(int x, int y) {
    if (y < 0 || y >= m_mapH || x < 0 || x >= m_mapW) return true;
    char c = m_map[y][x];
    if (c == '#') return true;
    if (c == '!') {
        Door* d = doorManager.findDoorAt(x, y);
        // block if not swung fully open
        if (d && d->angle < 1.57f * 0.9f) return true;
    }
    return false;
}

void Raycaster::render(std::vector<uint32_t>& pixels) {
    std::fill(pixels.begin(), pixels.end(), 0x000000); // clear black

    for (int x = 0; x < m_bufW; x++) {
        double cameraX = 2.0 * x / m_bufW - 1.0;
        double rayDirX = std::cos(m_angle) + cameraX * -std::sin(m_angle);
        double rayDirY = std::sin(m_angle) + cameraX *  std::cos(m_angle);

        int mapX = (int)m_px;
        int mapY = (int)m_py;

        double sideDistX, sideDistY;
        double deltaDistX = (rayDirX == 0) ? 1e30 : std::abs(1.0 / rayDirX);
        double deltaDistY = (rayDirY == 0) ? 1e30 : std::abs(1.0 / rayDirY);
        double perpWallDist;

        int stepX, stepY;
        int hit = 0, side = 0;
        char hitCell = ' ';

        if (rayDirX < 0) { stepX = -1; sideDistX = (m_px - mapX) * deltaDistX; }
        else { stepX = 1; sideDistX = (mapX + 1.0 - m_px) * deltaDistX; }
        if (rayDirY < 0) { stepY = -1; sideDistY = (m_py - mapY) * deltaDistY; }
        else { stepY = 1; sideDistY = (mapY + 1.0 - m_py) * deltaDistY; }

        while (hit == 0) {
            if (sideDistX < sideDistY) { sideDistX += deltaDistX; mapX += stepX; side = 0; }
            else { sideDistY += deltaDistY; mapY += stepY; side = 1; }

            if (mapY < 0 || mapY >= m_mapH || mapX < 0 || mapX >= m_mapW) break;

            char cell = m_map[mapY][mapX];
            if (cell == '#') { hit = 1; hitCell = cell; }
            else if (cell == '!') {
                hit = 1;
                hitCell = cell;
            }
        }

        if (hit) {
            if (side == 0) perpWallDist = (sideDistX - deltaDistX);
            else           perpWallDist = (sideDistY - deltaDistY);

            int lineHeight = (int)(m_bufH / perpWallDist);
            int drawStart = -lineHeight / 2 + m_bufH / 2;
            if (drawStart < 0) drawStart = 0;
            int drawEnd = lineHeight / 2 + m_bufH / 2;
            if (drawEnd >= m_bufH) drawEnd = m_bufH - 1;

            uint32_t color = 0x00FF00; // fallback

            if (hitCell == '#') {
                color = (side == 1) ? 0xAAAAAA : 0xFFFFFF;
            } else if (hitCell == '!') {
                Door* d = doorManager.findDoorAt(mapX, mapY);
                if (d) {
                    color = (side == 1) ? 0x663300 : 0x996633; // brown
                    float openness = d->angle / 1.57f;

                    if (openness < 0.95f) { // still visible
                        int shrink = (int)((1.0f - openness) * 4);
                        int colX = x + shrink;
                        if (colX >= 0 && colX < m_bufW) {
                            for (int y = drawStart; y < drawEnd; y++) {
                                pixels[y * m_bufW + colX] = color;
                            }
                        }
                    }
                    continue; // skip normal wall draw
                }
            }

            for (int y = drawStart; y < drawEnd; y++) {
                pixels[y * m_bufW + x] = color;
            }
        }
    }
}
