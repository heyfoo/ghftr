#pragma once

#include <GL/freeglut.h>

// Simple orbital camera scaffold. Students fill in the math so that LMB orbits and
// RMB zoom behaves as described in the brief.
class Camera
{
public:
    Camera();

    void apply() const;

    void setRadius(float radius);
    void addRadius(float delta);
    void addAngles(float deltaYaw, float deltaPitch);

    float radius() const { return m_radius; }
    float yaw() const { return m_yaw; }
    float pitch() const { return m_pitch; }

private:
    float m_radius;
    float m_yaw;
    float m_pitch;
    float m_minRadius;
    float m_maxRadius;
    float m_minPitch;
    float m_maxPitch;
};
