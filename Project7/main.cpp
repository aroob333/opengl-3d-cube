#include <GL/glut.h>
#include <Windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h> 

float angle = 0.0f;       // rotation angle
float speed = 1.0f;       // rotation speed
float ROX = 0.0f;         // rotation axis X
float ROY = 1.0f;         // rotation axis Y
bool rotating = true;     // rotation state

// Face colors (front, back, top, bottom, right, left)
float faceColors[6][3] = {
    {1,0,0}, // FRONT
    {0,1,0}, // BACK
    {0,0,1}, // TOP
    {1,1,0}, // BOTTOM
    {1,0,1}, // RIGHT
    {0,1,1}  // LEFT
};

// Display the 3D cube
// 
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glClearColor(1, 1, 1, 0);
    glLoadIdentity();

    gluLookAt(0, 2, 5, 0, 0, 0, 0, 1, 0); 
    glRotatef(angle, ROX, ROY, 0);
    glBegin(GL_QUADS);

    // FRONT
    glColor3f(faceColors[0][0], faceColors[0][1], faceColors[0][2]);
    glVertex3f(-1, -1, 1);
    glVertex3f(1, -1, 1);
    glVertex3f(1, 1, 1);
    glVertex3f(-1, 1, 1);

    // BACK
    glColor3f(faceColors[1][0], faceColors[1][1], faceColors[1][2]);
    glVertex3f(1, -1, -1);
    glVertex3f(-1, -1, -1);
    glVertex3f(-1, 1, -1);
    glVertex3f(1, 1, -1);

    // TOP
    glColor3f(faceColors[2][0], faceColors[2][1], faceColors[2][2]);
    glVertex3f(-1, 1, 1);
    glVertex3f(1, 1, 1);
    glVertex3f(1, 1, -1);
    glVertex3f(-1, 1, -1);

    // BOTTOM
    glColor3f(faceColors[3][0], faceColors[3][1], faceColors[3][2]);
    glVertex3f(-1, -1, -1);
    glVertex3f(1, -1, -1);
    glVertex3f(1, -1, 1);
    glVertex3f(-1, -1, 1);

    // RIGHT
    glColor3f(faceColors[4][0], faceColors[4][1], faceColors[4][2]);
    glVertex3f(1, -1, 1);
    glVertex3f(1, -1, -1);
    glVertex3f(1, 1, -1);
    glVertex3f(1, 1, 1);

    // LEFT
    glColor3f(faceColors[5][0], faceColors[5][1], faceColors[5][2]);
    glVertex3f(-1, -1, -1);
    glVertex3f(-1, -1, 1);
    glVertex3f(-1, 1, 1);
    glVertex3f(-1, 1, -1);

    glEnd();

    glutSwapBuffers();
}

// Setup lighting
void SetupRC() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    GLfloat whiteLight[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    GLfloat sourceLight[] = { 0.8f, 0.8f, 0.8f, 1.0f };
    GLfloat specularLight[] = { 0.0f, 0.0f, 0.0f, 0.0f };
    GLfloat lightPos[] = { 5.0f, 5.0f, 5.0f, 1.0f };



    glLightfv(GL_LIGHT0, GL_AMBIENT, whiteLight);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, sourceLight);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specularLight);
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);


    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    glEnable(GL_DEPTH_TEST);
}


// Animation 
void idle() {
    if (rotating) {
        angle += speed;
        if (angle >= 360) angle -= 360;
        glutPostRedisplay();
    }
}

// Keyboard func
void keyboard(unsigned char key, int x, int y) {

    switch (key) {

    case ' ':  // toggle rotation on/off
        rotating = !rotating;
        break;

    case 'c':  // change cube colors randomly
    case 'C':
        for (int i = 0; i < 6; i++) {
            faceColors[i][0] = (float)rand() / RAND_MAX;
            faceColors[i][1] = (float)rand() / RAND_MAX;
            faceColors[i][2] = (float)rand() / RAND_MAX;
        }
        glutPostRedisplay();
        break;

    case 27:   // ESC to exit
        exit(0);
        break;
    }
}

// Special keys 

void special(int key, int x, int y) {

    switch (key) {

    case GLUT_KEY_UP:   // increase speed
        speed += 0.5f;
        if (speed > 5.0f) speed = 5.0f;
        break;

    case GLUT_KEY_DOWN: // decrease speed
        speed -= 0.5f;
        if (speed < 0.1f) speed = 0.1f;
        break;

    case GLUT_KEY_RIGHT: // rotate around Y
        ROX = 0; ROY = 1;
        break;

    case GLUT_KEY_LEFT:  // rotate around X
        ROX = 1; ROY = 0;
        break;
    }
}

// Window reshape
void reshape(int w, int h) {

    if (h == 0) h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(45.0f, (float)w / (float)h, 0.1f, 100.0f);

    glMatrixMode(GL_MODELVIEW);
}

// Main program entry
void main() {

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 800);
    glutInitWindowPosition(50, 50);
    glutCreateWindow("3D Cube");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(special);

    SetupRC();
    glutMainLoop();
}
