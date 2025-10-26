/*******************************************************************
		   Hierarchical Multi-Part Model Example
********************************************************************/
#include <Robot.h>

//#include <stdlib.h>
//#include <stdio.h>
//#include <string.h>
//#include <math.h>
//#include <gl/glut.h>
//#include <utility>
//#include <vector>
#include "Vectors.h"
#include "CubeMesh.h"
#include "QuadMesh.h"
#include "WaterWaveMesh.h"
#include "Target.h"
#include "Camera.h"

const int vWidth  = 650;    // Viewport width in pixels
const int vHeight = 500;    // Viewport height in pixels

// Note how everything depends on robot body dimensions so that can scale entire robot proportionately
// just by changing robot body scale
float robotBodyWidth = 8.0;
float robotBodyLength = 10.0;
float robotBodyDepth = 6.0;
float headWidth = 0.4*robotBodyWidth;
float headLength = headWidth;
float headDepth = headWidth;
float upperArmLength = robotBodyLength;
float upperArmWidth = 0.125*robotBodyWidth;
float gunLength = upperArmLength / 4.0;
float gunWidth = upperArmWidth;
float gunDepth = upperArmWidth;
float stanchionLength = robotBodyLength;
float stanchionRadius = 0.1*robotBodyDepth;
float baseWidth = 2 * robotBodyWidth;
float baseLength = 0.25*stanchionLength;

// Control Robot body rotation on base
float robotAngle = 0.0;

// Control arm rotation
float shoulderAngle = -40.0;
float gunAngle = -25.0;

// Spin Cube Mesh
float cubeAngle = 0.0;

// Lighting/shading and material properties for robot - upcoming lecture - just copy for now
// Robot RGBA material properties (NOTE: we will learn about this later in the semester)
GLfloat robotBody_mat_ambient[] = { 0.0f,0.0f,0.0f,1.0f };
GLfloat robotBody_mat_specular[] = { 0.9f,0.9f,0.9f,1.0f };
GLfloat robotBody_mat_diffuse[] = { 0.1f,0.35f,0.1f,1.0f };
GLfloat robotBody_mat_shininess[] = { 150.0F };


GLfloat robotArm_mat_ambient[] = { 0.0215f, 0.1745f, 0.0215f, 0.55f };
GLfloat robotArm_mat_diffuse[] = { 0.5f,0.0f,0.0f,1.0f };
GLfloat robotArm_mat_specular[] = { 0.7f, 0.6f, 0.6f, 1.0f };
GLfloat robotArm_mat_shininess[] = { 32.0F };

GLfloat gun_mat_ambient[] = { 0.0f, 0.0f, 0.0f, 1.0f };
GLfloat gun_mat_diffuse[] = { 0.01f,0.0f,0.01f,0.01f };
GLfloat gun_mat_specular[] = { 0.5f, 0.5f, 0.5f, 1.0f };
GLfloat gun_mat_shininess[] = { 100.0F };

GLfloat robotLowerBody_mat_ambient[] = { 0.25f, 0.25f, 0.25f, 1.0f };
GLfloat robotLowerBody_mat_diffuse[] = { 0.4f, 0.4f, 0.4f, 1.0f };
GLfloat robotLowerBody_mat_specular[] = { 0.774597f, 0.774597f, 0.774597f, 1.0f };
GLfloat robotLowerBody_mat_shininess[] = { 76.8F };


// Light properties
GLfloat light_position0[] = { -4.0F, 8.0F, 8.0F, 1.0F };
GLfloat light_position1[] = { 4.0F, 8.0F, 8.0F, 1.0F };
GLfloat light_diffuse[] = { 1.0, 1.0, 1.0, 1.0 };
GLfloat light_specular[] = { 1.0, 1.0, 1.0, 1.0 };
GLfloat light_ambient[] = { 0.9F, 0.9F, 0.9F, 1.0F };


// Mouse button
int currentButton;

// A template cube mesh
CubeMesh *cubeMesh = NULL;

// A flat open mesh
QuadMesh *groundMesh = NULL;

// Default Ground Mesh Size
int meshSize = 16;

Target gTarget;
Camera gCamera;

// Water wall placement parameters (students may tweak to match their booth scale).
const float gWaveLeft = -6.0f;
const float gWaveRight = 6.0f;
const float gWaveBaseY = 5.5f;
const float gWaveDepth = -2.0f;
const float gWaveThickness = 0.2f;
const float gWaveHeight = 0.7f;

bool gAnimationPaused = false;
int gLastMouseX = 0;
int gLastMouseY = 0;
bool gLeftButtonDown = false;
bool gRightButtonDown = false;

// Prototypes for functions in this module
void initOpenGL(int w, int h);
void display(void);
void reshape(int w, int h);
void mouse(int button, int state, int x, int y);
void mouseMotionHandler(int xMouse, int yMouse);
void keyboard(unsigned char key, int x, int y);
void functionKeys(int key, int x, int y);
void animationHandler(int param);
void drawRobot();
void drawBody();
void drawHead();
void drawLowerBody();
void drawLeftArm();
void drawRightArm();

int main(int argc, char **argv)
{
	// Initialize GLUT
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize(vWidth, vHeight);
	glutInitWindowPosition(200, 30);
	glutCreateWindow("3D Hierarchical Example");

	// Initialize GL
	initOpenGL(vWidth, vHeight);

	// Register callback functions
	glutDisplayFunc(display);
	glutReshapeFunc(reshape);
	glutMouseFunc(mouse);
	glutMotionFunc(mouseMotionHandler);
        glutKeyboardFunc(keyboard);
        glutSpecialFunc(functionKeys);

        // Kick off the animation timer – students can adjust dt for their update step.
        glutTimerFunc(16, animationHandler, 0);

        // Start event loop, never returns
        glutMainLoop();

	return 0;
}


// Set up OpenGL. For viewport and projection setup see reshape(). 
void initOpenGL(int w, int h)
{
	// Set up and enable lighting
	glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
	glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
	glLightfv(GL_LIGHT1, GL_AMBIENT, light_ambient);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, light_diffuse);
	glLightfv(GL_LIGHT1, GL_SPECULAR, light_specular);

	glLightfv(GL_LIGHT0, GL_POSITION, light_position0);
	glLightfv(GL_LIGHT1, GL_POSITION, light_position1);
	
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHT1);   // This second light is currently off

	// Other OpenGL setup
	glEnable(GL_DEPTH_TEST);   // Remove hidded surfaces
	glShadeModel(GL_SMOOTH);   // Use smooth shading, makes boundaries between polygons harder to see 
	glClearColor(0.4F, 0.4F, 0.4F, 0.0F);  // Color and depth for glClear
	glClearDepth(1.0f);
	glEnable(GL_NORMALIZE);    // Renormalize normal vectors 
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);   // Nicer perspective

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();


	// Other initializatuion
	// Set up ground quad mesh
	Vector3 origin = Vector3(-16.0f, 0.0f, 16.0f);
	Vector3 dir1v = Vector3(1.0f, 0.0f, 0.0f);
	Vector3 dir2v = Vector3(0.0f, 0.0f, -1.0f);
	groundMesh = new QuadMesh(meshSize, 32.0);
	groundMesh->InitMesh(meshSize, origin, 32.0, 32.0, dir1v, dir2v);

	Vector3 ambient = Vector3(0.0f, 0.05f, 0.0f);
	Vector3 diffuse = Vector3(0.4f, 0.8f, 0.4f);
	Vector3 specular = Vector3(0.04f, 0.04f, 0.04f);
	float shininess = 0.2;
	groundMesh->SetMaterial(ambient, diffuse, specular, shininess);

	cubeMesh = new CubeMesh();
	ambient = Vector3(0.05f, 0.00f, 0.0f);
	diffuse = Vector3(0.05f, 0.0f, 0.0f);
	specular = Vector3(0.5f, 0.5f, 0.5f);
	shininess = 4.0;
        cubeMesh->setMaterial(ambient, diffuse, specular, shininess);

        // Configure target defaults so that the assignment scaffolding has sensible numbers.
        gTarget.setTrackEndpoints(gWaveLeft, gWaveRight);
        gTarget.setWaveParameters(0.25f, 1.2f, 0.0f);

}


// Callback, called whenever GLUT determines that the window should be redisplayed
// or glutPostRedisplay() has been called.
void display(void)
{
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glLoadIdentity(); // M = I
        gCamera.apply();

        // TODO(student): Build the carnival booth geometry (floor, back wall, rails, sides).

        // Draw the hierarchical target scaffold.
        gTarget.draw();

        // Draw ground mesh (immediate mode placeholder).
        glPushMatrix();
          glTranslatef(0.0, -20.0, 0.0);
          // TODO(student): Replace DrawMesh with drawVBO() once the VBO path and shaders are ready.
          groundMesh->DrawMesh(meshSize);
        glPopMatrix();

        // Blue sine wall along the booth roof. Keep amplitude/k/phase synchronized with target motion.
        drawWaterWaveWall(gWaveLeft,
                          gWaveRight,
                          gWaveBaseY,
                          gWaveDepth,
                          gWaveThickness,
                          gWaveHeight,
                          gTarget.waveAmplitude(),
                          gTarget.waveK(),
                          gTarget.wavePhase(),
                          64);

        glutSwapBuffers();   // Double buffering, swap buffers
}

void drawRobot()
{
	glPushMatrix(); // copy M = IV and push onto the stack
	
	  glPushMatrix(); // copy M = IV and push onto the stack
	   // spin entire robot (except base) on base plate. 
	   glRotatef(robotAngle, 0.0, 1.0, 0.0); // M = I V R_y(robotAngle)
	   drawBody();
	   drawHead();
	   drawLeftArm();
	   drawRightArm();
	  glPopMatrix(); // restore M = IV
	
	  // don't want to spin fixed base plate for this robot example so this is done outside of 
	  // robot push/pop above so it doesn't "inherit" the R_y(robotAngle)
	  drawLowerBody();

	glPopMatrix();
}


void drawBody()
{
	glMaterialfv(GL_FRONT, GL_AMBIENT, robotBody_mat_ambient);
	glMaterialfv(GL_FRONT, GL_SPECULAR, robotBody_mat_specular);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, robotBody_mat_diffuse);
	glMaterialfv(GL_FRONT, GL_SHININESS, robotBody_mat_shininess);

	// Isolate scale of robot body
	glPushMatrix(); // M = I V R_y(robotAngle) copy and push onto stack 
	  glScalef(robotBodyWidth, robotBodyLength, robotBodyDepth); // M = I V R_y(robotAngle) S
	  glutSolidCube(1.0);
	glPopMatrix(); // M = I V R_y(robotAngle)
}

void drawHead()
{
	// Set robot material properties per body part. Can have seperate material properties for each part
	glMaterialfv(GL_FRONT, GL_AMBIENT, robotBody_mat_ambient);
	glMaterialfv(GL_FRONT, GL_SPECULAR, robotBody_mat_specular);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, robotBody_mat_diffuse);
	glMaterialfv(GL_FRONT, GL_SHININESS, robotBody_mat_shininess);

	glPushMatrix();
		// Position head with respect to its parent part (the body)
		glTranslatef(0, 0.5*robotBodyLength+0.5*headLength, 0); // this will be done last
	
		// "Build" Head (i.e. scale it and draw it)
		glPushMatrix();
		glScalef(headWidth, headLength, headWidth); 
		glutSolidCube(1.0);
		glPopMatrix();

	glPopMatrix();
}

void drawLowerBody()
{
	glMaterialfv(GL_FRONT, GL_AMBIENT, robotLowerBody_mat_ambient);
	glMaterialfv(GL_FRONT, GL_SPECULAR, robotLowerBody_mat_specular);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, robotLowerBody_mat_diffuse);
	glMaterialfv(GL_FRONT, GL_SHININESS, robotLowerBody_mat_shininess);

	glPushMatrix();
	  // Position stanchion and base plate with respect to parent part (the body)
	  glTranslatef(0, -1.5*robotBodyLength, 0.0); // this will be done last

	  // stanchion
	  glPushMatrix();
	  glScalef(stanchionRadius, stanchionLength, stanchionRadius);
	  glRotatef(-90.0, 1.0, 0.0, 0.0);
	  gluCylinder(gluNewQuadric(), 1.0, 1.0, 1.0, 20, 10);
	  glPopMatrix();

	  // base plate
	  glPushMatrix();
	  // Position base with respect to parent stanchion
	  glTranslatef(0.0, -0.25*stanchionLength, 0.0);
	  // Build base
	  glScalef(baseWidth, baseLength, baseWidth);
	  //glRotatef(-90.0, 1.0, 0.0, 0.0);
	  glutSolidCube(1.0);
	  glPopMatrix();

	glPopMatrix();
}

void drawLeftArm()
{
	glMaterialfv(GL_FRONT, GL_AMBIENT, robotArm_mat_ambient);
	glMaterialfv(GL_FRONT, GL_SPECULAR, robotArm_mat_specular);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, robotArm_mat_diffuse);
	glMaterialfv(GL_FRONT, GL_SHININESS, robotArm_mat_shininess);

	glPushMatrix();
      // Position arm with respect to parent body
	  glTranslatef(0.5*robotBodyWidth + 0.5 * upperArmWidth, 0, 0.0); // this will be done last

	  // build arm
	  glPushMatrix();
	  glScalef(upperArmWidth, upperArmLength, upperArmWidth);
	  glutSolidCube(1.0);
	  glPopMatrix();

	glPopMatrix();
}

void drawRightArm()
{
	glMaterialfv(GL_FRONT, GL_AMBIENT, robotArm_mat_ambient);
	glMaterialfv(GL_FRONT, GL_SPECULAR, robotArm_mat_specular);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, robotArm_mat_diffuse);
	glMaterialfv(GL_FRONT, GL_SHININESS, robotArm_mat_shininess);

	glPushMatrix();

	  // Rotate arm at shoulder
	  glTranslatef(-(0.5*robotBodyWidth + 0.5*upperArmWidth), 0.5*upperArmLength, 0.0);
	  glRotatef(shoulderAngle, 1.0, 0.0, 0.0);
	  glTranslatef((0.5*robotBodyWidth + 0.5*upperArmWidth), -0.5*upperArmLength, 0.0);

	  // Position arm and gun with respect to parent body
	  glTranslatef(-(0.5*robotBodyWidth + 0.5*upperArmWidth), 0, 0.0);
	
	  // build arm
	  glPushMatrix();
	  glScalef(upperArmWidth, upperArmLength, upperArmWidth);
	  glutSolidCube(1.0);
	  glPopMatrix();

	  //  Gun
	  glMaterialfv(GL_FRONT, GL_AMBIENT, gun_mat_ambient);
	  glMaterialfv(GL_FRONT, GL_SPECULAR, gun_mat_specular);
	  glMaterialfv(GL_FRONT, GL_DIFFUSE, gun_mat_diffuse);
	  glMaterialfv(GL_FRONT, GL_SHININESS, gun_mat_shininess);

	  glPushMatrix();
	  // rotate gun
	  glTranslatef(-(0.5*robotBodyWidth + 0.5*upperArmWidth), -(0.5*upperArmLength), 0.0);
	  glRotatef(gunAngle, 1.0, 0.0, 0.0);
	  glTranslatef((0.5*robotBodyWidth + 0.5*upperArmWidth), (0.5*upperArmLength ), 0.0);
	
	  // Position gun with respect to parent arm 
	  glTranslatef(0, -(0.5*upperArmLength + 0.5*gunLength), 0.0);

	  // build gun
	  glScalef(gunWidth, gunLength, gunDepth);
	  glutSolidCube(1.0);
	  glPopMatrix();

	glPopMatrix();


}

// Callback, called at initialization and whenever user resizes the window.
void reshape(int w, int h)
{
	// Set up viewport, projection, then change to modelview matrix mode - 
	// display function will then set up camera and do modeling transforms.
	glViewport(0, 0, (GLsizei)w, (GLsizei)h);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(60.0, (GLdouble)w / h, 0.2, 140.0);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	// Set up the camera at position (0, 6, 22) looking at the origin, up along positive y axis
	gluLookAt(0.0, 6.0, 22.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
}

// Callback, handles input from the keyboard, non-arrow keys
void keyboard(unsigned char key, int x, int y)
{
        switch (key)
        {
        case 'f':
        case 'F':
                // TODO(student): Only queue the flip while in Phase::L2R.
                gTarget.requestFlip();
                break;
        case 's':
                gAnimationPaused = false;
                glutTimerFunc(16, animationHandler, 0);
                break;
        case 'S':
                gAnimationPaused = true;
                gTarget.cancelFlip();
                break;
        }

        glutPostRedisplay();   // Trigger a window redisplay
}


void animationHandler(int param)
{
        if (!gAnimationPaused)
        {
                const float dt = 1.0f / 60.0f;
                gTarget.update(dt);

                // TODO(student): Update the shared wave phase so the water crest matches the L2R sine.
        }

        glutPostRedisplay();
        glutTimerFunc(16, animationHandler, param);
}



// Callback, handles input from the keyboard, function and arrow keys
void functionKeys(int key, int x, int y)
{
	// Help key
	if (key == GLUT_KEY_F1)
	{

	}
	// Do transformations with arrow keys
	//else if (...)   // GLUT_KEY_DOWN, GLUT_KEY_UP, GLUT_KEY_RIGHT, GLUT_KEY_LEFT
	//{
	//}

	glutPostRedisplay();   // Trigger a window redisplay
}


// Mouse button callback - use only if you want to 
void mouse(int button, int state, int x, int y)
{
        currentButton = button;

        if (button == GLUT_LEFT_BUTTON)
        {
                gLeftButtonDown = (state == GLUT_DOWN);
                gLastMouseX = x;
                gLastMouseY = y;
        }
        else if (button == GLUT_RIGHT_BUTTON)
        {
                gRightButtonDown = (state == GLUT_DOWN);
                gLastMouseX = x;
                gLastMouseY = y;
        }

        glutPostRedisplay();   // Trigger a window redisplay
}


// Mouse motion callback - use only if you want to
void mouseMotionHandler(int xMouse, int yMouse)
{
        const int dx = xMouse - gLastMouseX;
        const int dy = yMouse - gLastMouseY;
        gLastMouseX = xMouse;
        gLastMouseY = yMouse;

        if (gLeftButtonDown)
        {
                // TODO(student): Convert pixel deltas into yaw/pitch offsets and call gCamera.addAngles.
                (void)dx;
                (void)dy;
        }

        if (gRightButtonDown)
        {
                // TODO(student): Convert dy into a zoom delta (call gCamera.addRadius with a clamped value).
                (void)dy;
        }

        glutPostRedisplay();   // Trigger a window redisplay
}

