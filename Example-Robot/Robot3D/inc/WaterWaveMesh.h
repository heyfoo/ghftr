#pragma once

#include <GL/freeglut.h>

// Draws a blue water wall whose top edge follows a sine wave. The wall is aligned
// along the x-axis between x0 and x1 at depth z with a constant thickness.
void drawWaterWaveWall(float x0,
                       float x1,
                       float yBase,
                       float z,
                       float thickness,
                       float height,
                       float amplitude,
                       float k,
                       float phase,
                       int segments);
