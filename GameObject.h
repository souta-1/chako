#pragma once
class GameObject {
public:
    float x, y, width, height;
    bool active;
    GameObject() { active = true; }
    virtual ~GameObject() {}
    virtual void Update() = 0;
    virtual void Draw() = 0;
};