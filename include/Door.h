#pragma once
#include <vector>
#include <string>

struct Door {
    int x, y;
    float angle;       // current angle in radians (0 = closed, ~1.57 = open)
    float targetAngle; // desired angle
    bool opening;
    bool closing;
};

class DoorManager {
public:
    DoorManager() = default;  // ✅ constructor declared correctly

    void loadFromMap(const std::vector<std::string>& map);
    void update(float dt);

    std::vector<Door>& getDoors() { return doors; }
    Door* findDoorAt(int x, int y);

private:
    std::vector<Door> doors;
};
