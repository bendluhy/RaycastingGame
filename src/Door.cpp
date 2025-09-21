#include "Door.h"

void DoorManager::loadFromMap(const std::vector<std::string>& map) {
    doors.clear();
    for (int y = 0; y < (int)map.size(); y++) {
        for (int x = 0; x < (int)map[y].size(); x++) {
            if (map[y][x] == '!') {
                Door d;
                d.x = x;
                d.y = y;
                d.angle = 0.0f;         // closed
                d.targetAngle = 0.0f;
                d.opening = false;
                d.closing = false;
                doors.push_back(d);
            }
        }
    }
}

void DoorManager::update(float dt) {
    const float speed = 1.5f; // radians per second
    for (auto& d : doors) {
        if (d.opening) {
            d.angle += speed * dt;
            if (d.angle >= d.targetAngle) {
                d.angle = d.targetAngle;
                d.opening = false;
            }
        } else if (d.closing) {
            d.angle -= speed * dt;
            if (d.angle <= d.targetAngle) {
                d.angle = d.targetAngle;
                d.closing = false;
            }
        }
    }
}

Door* DoorManager::findDoorAt(int x, int y) {
    for (auto& d : doors) {
        if (d.x == x && d.y == y) return &d;
    }
    return nullptr;
}
