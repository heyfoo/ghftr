#pragma once

#include <GL/freeglut.h>

// Hierarchical carnival target scaffold. The intention is for students to fill in the
// transforms and animation logic to satisfy Assignment 1.
class Target
{
public:
    enum class Phase
    {
        L2R,
        DIP,
        R2L,
        RISE
    };

    Target();

    void update(float dt);
    void draw() const;

    // Track endpoints to allow the animation system to clamp the motion.
    void setTrackEndpoints(float left, float right);

    // Parameters shared with the water wave so the sine crest lines up visually.
    void setWaveParameters(float amplitude, float k, float phase);
    float waveAmplitude() const { return m_waveAmplitude; }
    float waveK() const { return m_waveK; }
    float wavePhase() const { return m_wavePhase; }

    void requestFlip();
    void cancelFlip();
    bool flipRequested() const { return m_flipRequested; }

private:
    void drawBody() const;
    void drawHead() const;
    void drawBeak() const;
    void drawWing(bool left) const;
    void drawStand() const;

    float m_position[3];
    float m_headingDegrees;
    float m_flipAngle;
    float m_trackLeft;
    float m_trackRight;
    Phase m_phase;
    bool m_flipRequested;
    float m_phaseTime;

    // Shared sine wave parameters – Assignment asks that the target motion and water
    // wall use the same amplitude/k/phase.
    float m_waveAmplitude;
    float m_waveK;
    float m_wavePhase;
};
