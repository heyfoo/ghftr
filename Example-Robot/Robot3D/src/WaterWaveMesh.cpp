#include "WaterWaveMesh.h"

#include <cmath>

namespace
{
struct WaveSample
{
    float y;
    float dydx;
};

WaveSample sampleWave(float x,
                      float yBase,
                      float height,
                      float amplitude,
                      float k,
                      float phase)
{
    const float angle = k * x + phase;
    WaveSample sample{};
    sample.y = yBase + height + amplitude * std::sin(angle);
    sample.dydx = amplitude * k * std::cos(angle);
    return sample;
}

void setWaterMaterial()
{
    const GLfloat ambient[4] = {0.0f, 0.05f, 0.15f, 1.0f};
    const GLfloat diffuse[4] = {0.1f, 0.3f, 0.9f, 1.0f};
    const GLfloat specular[4] = {0.4f, 0.6f, 0.9f, 1.0f};
    const GLfloat shininess[1] = {30.0f};

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
}
}

void drawWaterWaveWall(float x0,
                       float x1,
                       float yBase,
                       float z,
                       float thickness,
                       float height,
                       float amplitude,
                       float k,
                       float phase,
                       int segments)
{
    if (segments <= 0 || x0 == x1)
    {
        return;
    }

    setWaterMaterial();

    const float dx = (x1 - x0) / static_cast<float>(segments);
    const float zBack = z + thickness;

    // Front and back faces
    glBegin(GL_QUADS);
    for (int i = 0; i < segments; ++i)
    {
        const float x = x0 + dx * i;
        const float xNext = x + dx;
        const WaveSample s0 = sampleWave(x, yBase, height, amplitude, k, phase);
        const WaveSample s1 = sampleWave(xNext, yBase, height, amplitude, k, phase);

        // Front face (facing -z)
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(x, yBase, z);
        glVertex3f(xNext, yBase, z);
        glVertex3f(xNext, s1.y, z);
        glVertex3f(x, s0.y, z);

        // Back face (facing +z)
        glNormal3f(0.0f, 0.0f, -1.0f);
        glVertex3f(x, yBase, zBack);
        glVertex3f(x, s0.y, zBack);
        glVertex3f(xNext, s1.y, zBack);
        glVertex3f(xNext, yBase, zBack);
    }
    glEnd();

    // Left and right caps so the wall is closed
    const WaveSample leftSample = sampleWave(x0, yBase, height, amplitude, k, phase);
    const WaveSample rightSample = sampleWave(x1, yBase, height, amplitude, k, phase);

    glBegin(GL_QUADS);
    // Left edge (facing -x)
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(x0, yBase, zBack);
    glVertex3f(x0, yBase, z);
    glVertex3f(x0, leftSample.y, z);
    glVertex3f(x0, leftSample.y, zBack);

    // Right edge (facing +x)
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(x1, yBase, z);
    glVertex3f(x1, yBase, zBack);
    glVertex3f(x1, rightSample.y, zBack);
    glVertex3f(x1, rightSample.y, z);

    // Bottom face (facing -y)
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(x0, yBase, zBack);
    glVertex3f(x1, yBase, zBack);
    glVertex3f(x1, yBase, z);
    glVertex3f(x0, yBase, z);
    glEnd();

    // Top undulating strip drawn as a triangle strip so lighting follows the sine wave
    glBegin(GL_TRIANGLE_STRIP);
    for (int i = 0; i <= segments; ++i)
    {
        const float x = x0 + dx * i;
        const WaveSample sample = sampleWave(x, yBase, height, amplitude, k, phase);
        float nx = -(sample.dydx);
        float ny = 1.0f;
        const float length = std::sqrt(nx * nx + ny * ny);
        if (length > 0.0f)
        {
            nx /= length;
            ny /= length;
        }
        glNormal3f(nx, ny, 0.0f);
        glVertex3f(x, sample.y, z);
        glNormal3f(nx, ny, 0.0f);
        glVertex3f(x, sample.y, zBack);
    }
    glEnd();
}
