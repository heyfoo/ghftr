#include "Camera.h"

#include <algorithm>

Camera::Camera()
    : m_radius(22.0f)
    , m_yaw(0.0f)
    , m_pitch(15.0f)
    , m_minRadius(8.0f)
    , m_maxRadius(40.0f)
    , m_minPitch(-10.0f)
    , m_maxPitch(80.0f)
{
}

void Camera::apply() const
{
    // TODO(student): Convert spherical coordinates (radius, yaw, pitch) into the eye
    // position. Example formulae (assuming degrees):
    //   float yawRad = glm::radians(m_yaw);
    //   float pitchRad = glm::radians(m_pitch);
    //   float eyeX = m_radius * cosf(pitchRad) * sinf(yawRad);
    //   float eyeY = m_radius * sinf(pitchRad);
    //   float eyeZ = m_radius * cosf(pitchRad) * cosf(yawRad);
    // Replace the fallback values below once you implement the math.
    const float eyeX = 0.0f;
    const float eyeY = 6.0f;
    const float eyeZ = m_radius;

    gluLookAt(eyeX, eyeY, eyeZ,
              0.0f, 0.0f, 0.0f,
              0.0f, 1.0f, 0.0f);
}

void Camera::setRadius(float radius)
{
    m_radius = std::clamp(radius, m_minRadius, m_maxRadius);
}

void Camera::addRadius(float delta)
{
    setRadius(m_radius + delta);
}

void Camera::addAngles(float deltaYaw, float deltaPitch)
{
    m_yaw += deltaYaw;
    m_pitch = std::clamp(m_pitch + deltaPitch, m_minPitch, m_maxPitch);
}
