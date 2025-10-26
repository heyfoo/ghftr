#include "Target.h"

Target::Target()
    : m_headingDegrees(0.0f)
    , m_flipAngle(0.0f)
    , m_trackLeft(-6.0f)
    , m_trackRight(6.0f)
    , m_phase(Phase::L2R)
    , m_flipRequested(false)
    , m_phaseTime(0.0f)
    , m_waveAmplitude(0.25f)
    , m_waveK(1.0f)
    , m_wavePhase(0.0f)
{
    m_position[0] = 0.0f;
    m_position[1] = 0.0f;
    m_position[2] = 0.0f;
}

void Target::update(float dt)
{
    // TODO(student): Implement the finite state machine described in the assignment.
    // Suggested high-level structure:
    // 1. Accumulate m_phaseTime by dt.
    // 2. switch (m_phase)
    //    - Phase::L2R: move the target along +x at constant speed while applying the
    //      sine offset using (m_waveAmplitude, m_waveK, m_wavePhase). If the right
    //      edge is reached, transition to Phase::DIP.
    //    - Phase::DIP: move the target along a quarter-circle path downward and
    //      backward. When complete, switch to Phase::R2L.
    //    - Phase::R2L: traverse back to the left without the sine motion. When the
    //      left edge is hit, transition to Phase::RISE.
    //    - Phase::RISE: mirror of DIP bringing the target back up; once finished,
    //      return to Phase::L2R and reset timers/state as needed.
    // 3. Handle the flip trigger: when m_flipRequested is true during Phase::L2R,
    //    animate m_flipAngle toward -90 degrees over the requested flip duration.
    //    Automatically unwind the flip when entering Phase::R2L.
    (void)dt; // Prevent unused parameter warning until the student fills the body.
}

void Target::draw() const
{
    glPushMatrix();
    // TODO(student): Position the entire target assembly relative to the booth.
    glTranslatef(m_position[0], m_position[1], m_position[2]);

    // TODO(student): Apply heading rotation so the duck faces the viewer as required.
    glRotatef(m_headingDegrees, 0.0f, 1.0f, 0.0f);

    // TODO(student): Apply the flip angle only during the L2R phase.
    glRotatef(m_flipAngle, 1.0f, 0.0f, 0.0f);

    drawStand();
    drawBody();

    glPopMatrix();
}

void Target::setTrackEndpoints(float left, float right)
{
    m_trackLeft = left;
    m_trackRight = right;
}

void Target::setWaveParameters(float amplitude, float k, float phase)
{
    m_waveAmplitude = amplitude;
    m_waveK = k;
    m_wavePhase = phase;
}

void Target::requestFlip()
{
    m_flipRequested = true;
}

void Target::cancelFlip()
{
    m_flipRequested = false;
}

void Target::drawBody() const
{
    glPushMatrix();
    // TODO(student): Translate and scale to form the duck body. Replace the placeholder
    // cube with GLUT/GLU primitives that match your design.
    glScalef(2.0f, 1.0f, 1.0f);
    glutSolidCube(1.0f);

    // Child: head
    drawHead();

    // Child: wings – duplicate around the body.
    glPushMatrix();
    drawWing(true);
    glPopMatrix();

    glPushMatrix();
    drawWing(false);
    glPopMatrix();

    glPopMatrix();
}

void Target::drawHead() const
{
    glPushMatrix();
    // TODO(student): Position the head relative to the body using glTranslatef.
    glTranslatef(0.0f, 0.6f, 0.5f);
    glutSolidSphere(0.4f, 16, 16);

    // Beak as a child of the head transform.
    drawBeak();

    glPopMatrix();
}

void Target::drawBeak() const
{
    glPushMatrix();
    // TODO(student): Offset and orient the beak appropriately.
    glTranslatef(0.0f, 0.0f, 0.4f);
    glScalef(0.3f, 0.2f, 0.5f);
    glutSolidCone(1.0f, 1.0f, 12, 4);
    glPopMatrix();
}

void Target::drawWing(bool left) const
{
    glPushMatrix();
    // TODO(student): Mirror the wing around the body using glScalef or glRotatef.
    const float side = left ? -1.0f : 1.0f;
    glTranslatef(side * 0.9f, 0.0f, 0.0f);
    glRotatef(side * 25.0f, 0.0f, 0.0f, 1.0f);
    glScalef(0.2f, 0.6f, 0.8f);
    glutSolidCube(1.0f);
    glPopMatrix();
}

void Target::drawStand() const
{
    glPushMatrix();
    // TODO(student): Replace the placeholder geometry with your booth stand/rail.
    glTranslatef(0.0f, -1.0f, 0.0f);
    glScalef(0.3f, 2.0f, 0.3f);
    glutSolidCube(1.0f);
    glPopMatrix();
}
