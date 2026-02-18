#include <iostream>
#include <GL/gl.h>
#include <GL/glut.h>
#include <windows.h>
#include <cmath>
#include <string>
#include <mmsystem.h>
#include <math.h>
#include <time.h>
#pragma comment(lib, "winmm.lib")
#include <stdlib.h>
using namespace std;

// Global variables
int currentScene = 0;
bool isDay = true;
//  Rain Variables
bool rainEnabled = false;
const int MAX_RAIN = 400;       // number of raindrops
float rainX[MAX_RAIN];
float rainY[MAX_RAIN];



//Car positioning
const float CAR_LEFT_X = 4.66f;
const float CAR_RIGHT_X = 6.38f;
const float CAR_CENTER_OFFSET = (CAR_LEFT_X + CAR_RIGHT_X) / 2.0f;
const float CAR_WIDTH = (CAR_RIGHT_X - CAR_LEFT_X);
float car1_x = 14.0f + CAR_WIDTH / 2.0f;
float car2_x = 7.0f + CAR_WIDTH / 2.0f;
float car_speed = 0.03f;
//Plane positioning constants
const float PLANE_MODEL_X_MIN = 1.26f;
const float PLANE_MODEL_X_MAX = 5.44f;
const float PLANE_MODEL_CENTER_X = (PLANE_MODEL_X_MIN + PLANE_MODEL_X_MAX) / 2.0f;
const float PLANE_MODEL_Y_MIN = 2.09f;
const float PLANE_MODEL_Y_MAX = 1.88f;
const float PLANE_MODEL_CENTER_Y = (PLANE_MODEL_Y_MIN + PLANE_MODEL_Y_MAX) / 2.0f;
const float PLANE_SCALE = 0.8f;
const float PLANE_SCALED_WIDTH = (PLANE_MODEL_X_MAX - PLANE_MODEL_X_MIN) * PLANE_SCALE;

//plane
float airplane_x = -PLANE_SCALED_WIDTH / 2.0f; // Start off-screen left
const float PLANE_PATH_Y = 6.0f; // Fixed y for takeoff path (back of airport)

// plane speed
float plane_speed = 0.05f;      // Default normal speed (from friend's code)
bool planeMoving = true;      // Plane is moving (from friend's code)
bool fastSpeed = false;       // Track if speed is fast (from friend's code)


//Train Station globals ---
GLfloat trainPos = 0.0f;
GLfloat trainSpeed = 0.1f;
GLfloat wheelAngle = 0.0f;

// --- Bus Station globals
int weather = 0;
static float carOffsetX = 0.0f;
static float busOffsetX = 0.0f;
static float cloud1OffsetX = 0.0f;
static float cloud2OffsetX = 0.0f;
static float birdOffsetX = 0.0f;
static float rainOffsetY = 0.0f;
static float snowOffsetY = 0.0f;
static float fogOffsetX = 0.0f;








//Cover Functions
void initGL() {

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // White background
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 14.0, 0.0, 9.0);
    glMatrixMode(GL_MODELVIEW);
}

void renderBitmapString(float x, float y, float z, void *font, char *string) {

    glRasterPos3f(x, y, z);
 for (char *c = string; *c != '\0'; c++) {
 glutBitmapCharacter(font, *c);
 }
}

void displayCover() {

     // ============= Background ==============
    glColor3ub(255,255,255);
    glBegin(GL_QUADS);
    glVertex2f(0,0);
    glVertex2f(0,9);
    glVertex2f(14.0,9);
    glVertex2f(14.0, 0);
    glEnd();




 glLoadIdentity();
 glColor3f(0,0,0); // Black

 renderBitmapString(2.90, 7.57, 0,GLUT_BITMAP_TIMES_ROMAN_24, "AMERICAN INTERNATIONAL UNIVERSITY - BANGLADESH (AIUB)");
 renderBitmapString(4.96, 7.00, 0,GLUT_BITMAP_TIMES_ROMAN_24, "Computer Science & Technology");
 renderBitmapString(5.30, 6.41, 0,GLUT_BITMAP_TIMES_ROMAN_24, "Computer Graphics Project");
 renderBitmapString(5.75, 5.83, 0,GLUT_BITMAP_TIMES_ROMAN_24, "Summer 2024-2025");
 renderBitmapString(6.00, 5.28, 0,GLUT_BITMAP_TIMES_ROMAN_24, "SECTION: G");
 renderBitmapString(4.96, 4.65, 0,GLUT_BITMAP_TIMES_ROMAN_24, "TITLE: GATWAY TO DHAKA");
 renderBitmapString(5.70, 4.08, 0,GLUT_BITMAP_TIMES_ROMAN_24, "SUBMITTED TO:");
 renderBitmapString(5.35, 3.66, 0,GLUT_BITMAP_TIMES_ROMAN_24, "MAHFUJUR RAHMAN");
 renderBitmapString(1.59, 3.10, 0,GLUT_BITMAP_TIMES_ROMAN_24, "SUBMITTED BY:");












            // ============= Name Big Box ==============
    glColor3ub(111,168,220); //Blue
    glBegin(GL_POLYGON);
        glVertex2f(1.42, 2.73); //P
        glVertex2f(11.92, 2.73);
         glVertex2f(11.92, 0.38);
        glVertex2f(1.42, 0.38);
        glVertex2f(1.42, 2.73);
   glEnd();

    glColor3ub(255, 255, 255); //White
    glBegin(GL_POLYGON);
        glVertex2f(1.42, 2.34); //V
        glVertex2f(11.92, 2.34);
         glVertex2f(11.92, 1.91);
        glVertex2f(1.42, 1.91);
        glVertex2f(1.42, 2.34);
   glEnd();


    glColor3ub(255, 255, 255); //White
    glBegin(GL_POLYGON);
        glVertex2f(1.42, 1.55); //B
        glVertex2f(11.92, 1.55);
         glVertex2f(11.92, 1.17);
        glVertex2f(1.42, 1.17);
        glVertex2f(1.42, 1.55);
   glEnd();


    glColor3ub(255, 255, 255); //White
    glBegin(GL_POLYGON);
        glVertex2f(1.42, 0.77); //F1
        glVertex2f(11.92, 0.77);
         glVertex2f(11.92, 0.38);
        glVertex2f(1.42, 0.38);
        glVertex2f(1.42, 0.77);
   glEnd();


   glLineWidth(1.5);
    glColor3ub(0, 0, 0);
    glBegin(GL_LINE_LOOP);
        glVertex2f(1.42, 2.73);
        glVertex2f(11.92, 2.73);

        glVertex2f(11.92, 2.73);
        glVertex2f(11.92, 0.38);

        glVertex2f(11.92, 0.38);
        glVertex2f(1.42, 0.38);

    glEnd();
    // =============  Box Middle Line 1==============
     glLineWidth(1.5);
    glColor3ub(0, 0, 0);
    glBegin(GL_LINE_LOOP);
        glVertex2f(5.48, 2.73);
        glVertex2f(5.48, 0.38);

    glEnd();

    //Box Middle Line 2
     glLineWidth(1.5);
    glColor3ub(0, 0, 0);
    glBegin(GL_LINE_LOOP);
        glVertex2f(7.80, 2.73);
        glVertex2f(7.80, 0.38);

    glEnd();

      //Box Middle Line 3
     glLineWidth(1.5);
    glColor3ub(0, 0, 0);
    glBegin(GL_LINE_LOOP);
        glVertex2f(9.40, 2.73);
        glVertex2f(9.40, 0.38);

    glEnd();




//NAME

 renderBitmapString(2.90, 2.48, 0,GLUT_BITMAP_TIMES_ROMAN_24, "NAME");
 renderBitmapString(2.10, 2.07, 0,GLUT_BITMAP_TIMES_ROMAN_24, "AYMANUR RAHMAN");
 renderBitmapString(2.40, 1.66, 0,GLUT_BITMAP_TIMES_ROMAN_24, "ARPITA DEY");
 renderBitmapString(1.90, 1.29, 0,GLUT_BITMAP_TIMES_ROMAN_24, "ASHIQUR RAHMAN BISHAL");
 renderBitmapString(1.95, 0.90, 0,GLUT_BITMAP_TIMES_ROMAN_24, "ISMAM YOUSUF DIPTO");


//ID
 renderBitmapString(6.48, 2.48, 0,GLUT_BITMAP_TIMES_ROMAN_24, "ID");
 renderBitmapString(6.00, 2.07, 0,GLUT_BITMAP_TIMES_ROMAN_24, "22-49320-3");
 renderBitmapString(6.00, 1.66, 0,GLUT_BITMAP_TIMES_ROMAN_24, "22-49361-3");
 renderBitmapString(6.00, 1.29, 0,GLUT_BITMAP_TIMES_ROMAN_24, "22-47883-2");
 renderBitmapString(6.00, 0.90, 0,GLUT_BITMAP_TIMES_ROMAN_24, "23-50906-1");



            // =============SERIAl==============
 renderBitmapString(8.20, 2.48, 0,GLUT_BITMAP_TIMES_ROMAN_24, "SERIAL");
 renderBitmapString(8.50, 2.07, 0,GLUT_BITMAP_TIMES_ROMAN_24, "07");
 renderBitmapString(8.50, 1.66, 0,GLUT_BITMAP_TIMES_ROMAN_24, "09");
 renderBitmapString(8.50, 1.29, 0,GLUT_BITMAP_TIMES_ROMAN_24, "01");
 renderBitmapString(8.50, 0.90, 0,GLUT_BITMAP_TIMES_ROMAN_24, "20");


         // =============CONTRIBUTION==============
 renderBitmapString(9.75, 2.48, 0,GLUT_BITMAP_TIMES_ROMAN_24, "CONTRIBUTION");
 renderBitmapString(10.50, 2.07, 0,GLUT_BITMAP_TIMES_ROMAN_24, "25%");
 renderBitmapString(10.50, 1.66, 0,GLUT_BITMAP_TIMES_ROMAN_24, "25%");
 renderBitmapString(10.50, 1.29, 0,GLUT_BITMAP_TIMES_ROMAN_24, "25%");
 renderBitmapString(10.50, 0.90, 0,GLUT_BITMAP_TIMES_ROMAN_24, "25%");






    glFlush();
}

//Airport Functions
void initAirport() {

        glClearColor(0.3f, 0.3f, 0.3f, 1.0f); // Black background
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 14.0, 0.0, 9.0); // Ortho: x in [0,14], y in [0,9]
    glMatrixMode(GL_MODELVIEW);
    // Raain drop
for (int i = 0; i < MAX_RAIN; i++) {
    rainX[i] = (rand() % 1400) / 100.0f;  // map to [0,14]
    rainY[i] = (rand() % 900) / 100.0f;   // map to [0,9]
}

}

void playSound() {

    PlaySound("Ariport.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
}
void playRainSound() {
    PlaySound("rain-sound-188158.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
     }
void playshipSound() {
    PlaySound("Ship Sound.wav.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
     }

void stopSound() {
    PlaySound(NULL, NULL, 0); // stops whatever is playing
}
void drawCircle(float centerX, float centerY, float radius, int segments) {
    //Airport drawCircle() code
     glBegin(GL_TRIANGLE_FAN);
    glVertex2f(centerX, centerY);
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * M_PI * i / segments;
        glVertex2f(centerX + radius * cos(angle), centerY + radius * sin(angle));
    }
    glEnd();
}

void drawText(const std::string& text, float x, float y, void* font, float r, float g, float b) {

      glColor3f(r, g, b);
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(font, c);
    }
}

void drawCar1() {

    glPushMatrix();
    glTranslatef(car1_x - CAR_CENTER_OFFSET, 0.15f, 0.0f); // Position on road (y=0.15)
if (isDay) {
    glColor3ub(60, 179, 113);  // Medium Sea Green
} else {
    glColor3ub(0, 100, 0);     // Dark Green
}

    glBegin(GL_POLYGON);
        glVertex2f(5.35, 1.30);
        glVertex2f(5.62, 1.31);
        glVertex2f(5.74, 1.31);
        glVertex2f(6.14, 1.31);
        glVertex2f(6.23, 1.29);
        glVertex2f(6.20, 1.26);
        glVertex2f(6.33, 1.10);
        glVertex2f(6.34, 1.07);
        glVertex2f(6.35, 0.98);
        glVertex2f(6.34, 0.97);
        glVertex2f(6.34, 0.92);
        glVertex2f(6.38, 0.90);
        glVertex2f(6.38, 0.70);
        glVertex2f(6.27, 0.70);
        glVertex2f(5.97, 0.70);
        glVertex2f(5.17, 0.70);
        glVertex2f(4.87, 0.70);
        glVertex2f(4.7, 0.70);
        glVertex2f(4.66, 0.72);
        glVertex2f(4.66, 0.85);
        glVertex2f(4.68, 0.93);
        glVertex2f(4.73, 0.96);
        glVertex2f(4.85, 1.02);
        glVertex2f(5.00, 1.06);
        glVertex2f(5.13, 1.10);
        glVertex2f(5.35, 1.30);
    glEnd();

    // Car wheels
    glColor3ub(0, 0, 0); // Black
    drawCircle(5.02, 0.74, 0.13, 100);
    glColor3ub(255, 255, 255); // White
    drawCircle(5.02, 0.74, 0.07, 100);
    glColor3ub(0, 0, 0); // Black
    drawCircle(6.12, 0.74, 0.13, 100);
    glColor3ub(255, 255, 255); // White
    drawCircle(6.12, 0.74, 0.07, 100);

    // Window
    if (isDay) {
        glColor3ub(2, 92, 111); // Glass
    } else {
        glColor3ub(10, 20, 20); // Night black
    }
    glBegin(GL_POLYGON);
        glVertex2f(5.38, 1.26);
        glVertex2f(5.71, 1.26);
        glVertex2f(6.08, 1.26);
        glVertex2f(6.21, 1.12);
        glVertex2f(6.14, 1.06);
        glVertex2f(5.24, 1.06);
        glVertex2f(5.2, 1.1);
        glVertex2f(5.38, 1.26);
    glEnd();

    // Window borders
    glLineWidth(5);
    glColor3ub(10, 10, 10);
    glBegin(GL_LINES);
        glVertex2f(5.16, 1.08);
        glVertex2f(5.40, 1.25);
    glEnd();
    glBegin(GL_LINES);
        glVertex2f(5.16, 1.05);
        glVertex2f(6.11, 1.05);
    glEnd();
    glLineWidth(4);
    glBegin(GL_LINES);
        glVertex2f(6.10, 1.04);
        glVertex2f(6.20, 1.12);
    glEnd();
    glLineWidth(5);
    glBegin(GL_LINES);
        glVertex2f(6.19, 1.11);
        glVertex2f(6.07, 1.25);
    glEnd();
    glLineWidth(4);
    glBegin(GL_LINES);
        glVertex2f(6.07, 1.25);
        glVertex2f(5.40, 1.25);
    glEnd();
    glLineWidth(2);
    glBegin(GL_LINES);
        glVertex2f(5.71, 1.25);
        glVertex2f(5.63, 1.06);
    glEnd();
    glBegin(GL_LINES);
        glVertex2f(5.63, 1.06);
        glVertex2f(5.63, 0.75);
    glEnd();
    glBegin(GL_LINES);
        glVertex2f(5.17, 1.0);
        glVertex2f(6.13, 1.0);
    glEnd();
    glBegin(GL_LINES);
        glVertex2f(5.17, 1.0);
        glVertex2f(5.17, 0.75);
    glEnd();
    glBegin(GL_LINES);
        glVertex2f(5.17, 0.75);
        glVertex2f(5.93, 0.75);
    glEnd();
    glBegin(GL_LINES);
        glVertex2f(5.93, 0.75);
        glVertex2f(6.11, 1.01);
    glEnd();


    if (isDay) {
        glColor3ub(2, 92, 111);
    } else {
        glColor3ub(10, 20, 20);
    }
    glBegin(GL_POLYGON);
        glVertex2f(6.18, 1.24);
        glVertex2f(6.20, 1.26);
        glVertex2f(6.33, 1.10);
        glVertex2f(6.18, 1.24);
    glEnd();

    // Headlight
    if (isDay) {
        glColor3ub(223, 88, 26);
    } else {
        glColor3ub(178, 56, 0);
    }
    glBegin(GL_POLYGON);
        glVertex2f(6.33, 1.10);
        glVertex2f(6.27, 1.10);
        glVertex2f(6.26, 1.09);
        glVertex2f(6.26, 1.06);
        glVertex2f(6.28, 1.03);
        glVertex2f(6.30, 1.00);
        glVertex2f(6.34, 0.97);
        glVertex2f(6.35, 0.98);
        glVertex2f(6.34, 1.07);
        glVertex2f(6.33, 1.10);
    glEnd();

    // Taillight
    if (isDay) {
        glColor3ub(223, 88, 26);
    } else {
        glColor3ub(178, 56, 0);
    }
    glBegin(GL_POLYGON);
        glVertex2f(6.38, 0.86);
        glVertex2f(6.35, 0.83);
        glVertex2f(6.35, 0.8);
        glVertex2f(6.38, 0.78);
        glVertex2f(6.38, 0.86);
    glEnd();

    // Rear light
    if (isDay) {
        glColor3ub(238, 238, 238);
    } else {
        glColor3ub(204, 200, 200);
    }
    glBegin(GL_POLYGON);
        glVertex2f(4.70, 0.90);
        glVertex2f(4.726, 0.92);
        glVertex2f(4.85, 0.96);
        glVertex2f(4.85, 0.87);
        glVertex2f(4.69, 0.86);
        glVertex2f(4.70, 0.90);
    glEnd();

    // Top detail
    if (isDay) {
        glColor3ub(215, 171, 37);
    } else {
        glColor3ub(127, 90, 10);
    }
    glBegin(GL_POLYGON);
        glVertex2f(5.62, 1.31);
        glVertex2f(5.65, 1.36);
        glVertex2f(5.74, 1.36);
        glVertex2f(5.76, 1.31);
        glVertex2f(5.62, 1.31);
    glEnd();
    glPopMatrix();

}

void drawCar2() {

        glPushMatrix();
    glTranslatef(car2_x - CAR_CENTER_OFFSET, 0.15f, 0.0f); // Position on road
   if (isDay) {
    glColor3ub(255, 255, 255); // White → Day
} else {
    glColor3ub(0, 0, 0);       // Black → Night
}


    glBegin(GL_POLYGON);
        glVertex2f(5.35, 1.30);
        glVertex2f(5.62, 1.31);
        glVertex2f(5.74, 1.31);
        glVertex2f(6.14, 1.31);
        glVertex2f(6.23, 1.29);
        glVertex2f(6.20, 1.26);
        glVertex2f(6.33, 1.10);
        glVertex2f(6.34, 1.07);
        glVertex2f(6.35, 0.98);
        glVertex2f(6.34, 0.97);
        glVertex2f(6.34, 0.92);
        glVertex2f(6.38, 0.90);
        glVertex2f(6.38, 0.70);
        glVertex2f(6.27, 0.70);
        glVertex2f(5.97, 0.70);
        glVertex2f(5.17, 0.70);
        glVertex2f(4.87, 0.70);
        glVertex2f(4.7, 0.70);
        glVertex2f(4.66, 0.72);
        glVertex2f(4.66, 0.85);
        glVertex2f(4.68, 0.93);
        glVertex2f(4.73, 0.96);
        glVertex2f(4.85, 1.02);
        glVertex2f(5.00, 1.06);
        glVertex2f(5.13, 1.10);
        glVertex2f(5.35, 1.30);
    glEnd();

    // Car wheels
    glColor3ub(0, 0, 0); // Black
    drawCircle(5.02, 0.74, 0.13, 100);
    glColor3ub(255, 255, 255); // White
    drawCircle(5.02, 0.74, 0.07, 100);
    glColor3ub(0, 0, 0); // Black
    drawCircle(6.12, 0.74, 0.13, 100);
    glColor3ub(255, 255, 255); // White
    drawCircle(6.12, 0.74, 0.07, 100);

    // Window
    if (isDay) {
        glColor3ub(2, 92, 111);
    } else {
        glColor3ub(10, 20, 20);
    }
    glBegin(GL_POLYGON);
        glVertex2f(5.38, 1.26);
        glVertex2f(5.71, 1.26);
        glVertex2f(6.08, 1.26);
        glVertex2f(6.21, 1.12);
        glVertex2f(6.14, 1.06);
        glVertex2f(5.24, 1.06);
        glVertex2f(5.2, 1.1);
        glVertex2f(5.38, 1.26);
    glEnd();

    // Window borders
    glLineWidth(5);
    glColor3ub(10, 10, 10);
    glBegin(GL_LINES);
        glVertex2f(5.16, 1.08);
        glVertex2f(5.40, 1.25);
    glEnd();
    glBegin(GL_LINES);
        glVertex2f(5.16, 1.05);
        glVertex2f(6.11, 1.05);
    glEnd();
    glLineWidth(4);
    glBegin(GL_LINES);
        glVertex2f(6.10, 1.04);
        glVertex2f(6.20, 1.12);
    glEnd();
    glLineWidth(5);
    glBegin(GL_LINES);
        glVertex2f(6.19, 1.11);
        glVertex2f(6.07, 1.25);
    glEnd();
    glLineWidth(4);
    glBegin(GL_LINES);
        glVertex2f(6.07, 1.25);
        glVertex2f(5.40, 1.25);
    glEnd();
    glLineWidth(2);
    glBegin(GL_LINES);
        glVertex2f(5.71, 1.25);
        glVertex2f(5.63, 1.06);
    glEnd();
    glBegin(GL_LINES);
        glVertex2f(5.63, 1.06);
        glVertex2f(5.63, 0.75);
    glEnd();
    glBegin(GL_LINES);
        glVertex2f(5.17, 1.0);
        glVertex2f(6.13, 1.0);
    glEnd();
    glBegin(GL_LINES);
        glVertex2f(5.17, 1.0);
        glVertex2f(5.17, 0.75);
    glEnd();
    glBegin(GL_LINES);
        glVertex2f(5.17, 0.75);
        glVertex2f(5.93, 0.75);
    glEnd();
    glBegin(GL_LINES);
        glVertex2f(5.93, 0.75);
        glVertex2f(6.11, 1.01);
    glEnd();

    // Additional window
    if (isDay) {
        glColor3ub(2, 92, 111);
    } else {
        glColor3ub(10, 20, 20);
    }
    glBegin(GL_POLYGON);
        glVertex2f(6.18, 1.24);
        glVertex2f(6.20, 1.26);
        glVertex2f(6.33, 1.10);
        glVertex2f(6.18, 1.24);
    glEnd();

    // Headlight
    if (isDay) {
        glColor3ub(223, 88, 26);
    } else {
        glColor3ub(178, 56, 0);
    }
    glBegin(GL_POLYGON);
        glVertex2f(6.33, 1.10);
        glVertex2f(6.27, 1.10);
        glVertex2f(6.26, 1.09);
        glVertex2f(6.26, 1.06);
        glVertex2f(6.28, 1.03);
        glVertex2f(6.30, 1.00);
        glVertex2f(6.34, 0.97);
        glVertex2f(6.35, 0.98);
        glVertex2f(6.34, 1.07);
        glVertex2f(6.33, 1.10);
    glEnd();

    // Taillight
    if (isDay) {
        glColor3ub(223, 88, 26);
    } else {
        glColor3ub(178, 56, 0);
    }
    glBegin(GL_POLYGON);
        glVertex2f(6.38, 0.86);
        glVertex2f(6.35, 0.83);
        glVertex2f(6.35, 0.8);
        glVertex2f(6.38, 0.78);
        glVertex2f(6.38, 0.86);
    glEnd();

    // Rear light
    if (isDay) {
        glColor3ub(238, 238, 238);
    } else {
        glColor3ub(204, 200, 200);
    }
    glBegin(GL_POLYGON);
        glVertex2f(4.70, 0.90);
        glVertex2f(4.726, 0.92);
        glVertex2f(4.85, 0.96);
        glVertex2f(4.85, 0.87);
        glVertex2f(4.69, 0.86);
        glVertex2f(4.70, 0.90);
    glEnd();

    // Top detail
    if (isDay) {
        glColor3ub(200, 0, 0);
    } else {
        glColor3ub(100, 0, 0);
    }
    glBegin(GL_POLYGON);
        glVertex2f(5.62, 1.31);
        glVertex2f(5.65, 1.36);
        glVertex2f(5.74, 1.36);
        glVertex2f(5.76, 1.31);
        glVertex2f(5.62, 1.31);
    glEnd();
    glPopMatrix();
}


void drawAirplane() {


     glPushMatrix();
    //Position airplane
    float translateY = PLANE_PATH_Y - PLANE_MODEL_CENTER_Y * PLANE_SCALE;
    glTranslatef(airplane_x, translateY, 0.0f);
    glScalef(PLANE_SCALE, PLANE_SCALE, 1.0f);
    glTranslatef(-PLANE_MODEL_CENTER_X, -PLANE_MODEL_CENTER_Y, 0.0f);


    if (isDay)
    glColor3ub(255, 179, 71);    // Sunrise Orange
    else
    glColor3ub(72, 61, 139);     // Dark Slate Blue

    glBegin(GL_POLYGON);
        glVertex2f(1.66, 5.88);
        glVertex2f(4.57, 5.37);
        glVertex2f(4.97, 5.29);
        glVertex2f(5.13, 5.24);
        glVertex2f(5.19, 5.22);
        glVertex2f(5.20, 5.20);
        glVertex2f(5.06, 5.14);
        glVertex2f(4.74, 5.11);
        glVertex2f(4.34, 5.09);
        glVertex2f(3.79, 5.09);
        glVertex2f(3.30, 5.13);
        glVertex2f(3.02, 5.15);
        glVertex2f(2.46, 5.30);
        glVertex2f(2.16, 5.33);
        glVertex2f(1.87, 5.38);
        glVertex2f(1.65, 5.43);
        glVertex2f(1.51, 5.48);
        glVertex2f(1.39, 5.54);
        glVertex2f(1.32, 5.59);
        glVertex2f(1.28, 5.63);
        glVertex2f(1.27, 5.66);
        glVertex2f(1.26, 5.69);
        glVertex2f(1.27, 5.71);
        glVertex2f(1.29, 5.73);
        glVertex2f(1.30, 5.75);
        glVertex2f(1.36, 5.76);
        glVertex2f(1.40, 5.77);
        glVertex2f(1.41, 5.78);
        glVertex2f(1.47, 5.83);
        glVertex2f(1.50, 5.84);
        glVertex2f(1.55, 5.87);
        glVertex2f(1.60, 5.88);
        glVertex2f(1.66, 5.88);
    glEnd();


    if (isDay)
    glColor3ub(255, 179, 71);    // Sunrise Orange
    else
    glColor3ub(72, 61, 139);     // Dark Slate Blue


    glBegin(GL_POLYGON);
        glVertex2f(2.51, 5.38);
        glVertex2f(2.53, 5.38);
        glVertex2f(2.53, 5.35);
        glVertex2f(2.52, 5.33);
        glVertex2f(2.51, 5.31);
        glVertex2f(2.50, 5.28);
        glVertex2f(2.50, 5.25);
        glVertex2f(2.50, 5.22);
        glVertex2f(2.50, 5.20);
        glVertex2f(2.50, 5.17);
        glVertex2f(2.48, 5.18);
        glVertex2f(2.46, 5.20);
        glVertex2f(2.46, 5.23);
        glVertex2f(2.46, 5.26);
        glVertex2f(2.46, 5.30);
        glVertex2f(2.48, 5.33);
        glVertex2f(2.49, 5.36);
        glVertex2f(2.51, 5.38);
    glEnd();

    if (isDay)
    glColor3ub(255, 179, 71);    // Sunrise Orange
    else
    glColor3ub(72, 61, 139);     // Dark Slate Blue


    glBegin(GL_POLYGON);
        glVertex2f(2.97, 5.30);
        glVertex2f(3.02, 5.28);
        glVertex2f(3.02, 5.25);
        glVertex2f(3.02, 5.21);
        glVertex2f(3.02, 5.18);
        glVertex2f(3.01, 5.14);
        glVertex2f(3.00, 5.11);
        glVertex2f(2.94, 5.11);
        glVertex2f(2.96, 5.15);
        glVertex2f(2.97, 5.18);
        glVertex2f(2.97, 5.21);
        glVertex2f(2.97, 5.24);
        glVertex2f(2.97, 5.30);
    glEnd();

    glColor3ub(245, 245, 245);
    glBegin(GL_POLYGON);
        glVertex2f(2.97, 5.30);
        glVertex2f(3.02, 5.28);
        glVertex2f(3.02, 5.25);
        glVertex2f(3.02, 5.21);
        glVertex2f(3.02, 5.18);
        glVertex2f(3.01, 5.14);
        glVertex2f(3.00, 5.11);
        glVertex2f(2.94, 5.11);
        glVertex2f(2.88, 5.12);
        glVertex2f(2.82, 5.12);
        glVertex2f(2.78, 5.12);
        glVertex2f(2.73, 5.12);
        glVertex2f(2.68, 5.12);
        glVertex2f(2.64, 5.13);
        glVertex2f(2.58, 5.14);
        glVertex2f(2.53, 5.16);
        glVertex2f(2.50, 5.17);
        glVertex2f(2.50, 5.22);
        glVertex2f(2.50, 5.25);
        glVertex2f(2.50, 5.28);
        glVertex2f(2.51, 5.31);
        glVertex2f(2.52, 5.33);
        glVertex2f(2.53, 5.35);
        glVertex2f(2.54, 5.37);
        glVertex2f(2.60, 5.40);
        glVertex2f(2.69, 5.37);
        glVertex2f(2.79, 5.35);
        glVertex2f(2.90, 5.32);
        glVertex2f(2.97, 5.30);
    glEnd();

    if (isDay)
    glColor3ub(255, 179, 71);    // Sunrise Orange
    else
    glColor3ub(72, 61, 139);     // Dark Slate Blue


    glBegin(GL_POLYGON);
        glVertex2f(2.97, 5.30);
        glVertex2f(3.02, 5.28);
        glVertex2f(3.02, 5.25);
        glVertex2f(3.02, 5.21);
        glVertex2f(3.02, 5.18);
        glVertex2f(3.01, 5.14);
        glVertex2f(3.00, 5.11);
        glVertex2f(2.94, 5.11);
        glVertex2f(2.96, 5.15);
        glVertex2f(2.97, 5.18);
        glVertex2f(2.97, 5.21);
        glVertex2f(2.97, 5.24);
        glVertex2f(2.97, 5.30);
    glEnd();

    glColor3ub(245, 245, 245);
    glBegin(GL_POLYGON);
        glVertex2f(2.6, 5.4);
        glVertex2f(3.75, 5.52);
        glVertex2f(3.76, 5.56);
        glVertex2f(3.90, 5.65);
        glVertex2f(3.82, 5.45);
        glVertex2f(3.06, 5.25);
        glVertex2f(3.02, 5.25);
        glVertex2f(3.025, 5.28);
        glVertex2f(2.97, 5.30);
        glVertex2f(2.90, 5.32);
        glVertex2f(2.792, 5.35);
        glVertex2f(2.69, 5.37);
        glVertex2f(2.6, 5.4);
    glEnd();

    if (isDay)
    glColor3ub(255, 179, 71);    // Sunrise Orange
    else
    glColor3ub(72, 61, 139);     // Dark Slate Blue
     // Midnight Blue

    glBegin(GL_POLYGON);
        glVertex2f(2.55, 5.42);
        glVertex2f(3.76, 5.63);
        glVertex2f(3.751, 5.60);
        glVertex2f(2.6, 5.4);
        glVertex2f(2.55, 5.42);
    glEnd();

    // Wing lines
    glLineWidth(5);
    glColor3ub(237, 237, 237);
    glBegin(GL_LINE_LOOP);
        glVertex2f(3.06, 5.25);
        glVertex2f(3.82, 5.45);
    glEnd();

    glLineWidth(5);
    glColor3ub(237, 237, 237);
    glBegin(GL_LINE_LOOP);
        glVertex2f(3.82, 5.45);
        glVertex2f(3.90, 5.65);
    glEnd();

    glLineWidth(5);
    glColor3ub(237, 237, 237);
    glBegin(GL_LINE_LOOP);
        glVertex2f(3.90, 5.65);
        glVertex2f(3.76, 5.6);
    glEnd();

    glLineWidth(5);
    glColor3ub(237, 237, 237);
    glBegin(GL_LINE_LOOP);
        glVertex2f(2.56, 5.38);
        glVertex2f(2.97, 5.28);
    glEnd();

    glColor3ub(241, 241, 241);
    glBegin(GL_POLYGON);
        glVertex2f(1.28, 5.63);
        glVertex2f(2.51, 5.38);
        glVertex2f(2.49, 5.36);
        glVertex2f(2.48, 5.33);
        glVertex2f(2.46, 5.30);
        glVertex2f(2.16, 5.33);
        glVertex2f(1.87, 5.38);
        glVertex2f(1.65, 5.43);
        glVertex2f(1.51, 5.48);
        glVertex2f(1.39, 5.54);
        glVertex2f(1.32, 5.59);
        glVertex2f(1.287, 5.63);
    glEnd();

    glColor3ub(241, 241, 241);
    glBegin(GL_POLYGON);
        glVertex2f(3.28, 5.31);
        glVertex2f(3.50, 5.26);
        glVertex2f(3.68, 5.23);
        glVertex2f(3.92, 5.20);
        glVertex2f(4.16, 5.18);
        glVertex2f(4.37, 5.18);
        glVertex2f(4.58, 5.17);
        glVertex2f(4.89, 5.18);
        glVertex2f(5.02, 5.17);
        glVertex2f(5.15, 5.24);
        glVertex2f(5.19, 5.22);
        glVertex2f(5.20, 5.20);
        glVertex2f(5.19, 5.18);
        glVertex2f(5.17, 5.15);
        glVertex2f(5.06, 5.14);
        glVertex2f(4.74, 5.11);
        glVertex2f(4.34, 5.09);
        glVertex2f(3.79, 5.09);
        glVertex2f(3.30, 5.13);
        glVertex2f(3.02, 5.15);
        glVertex2f(3.02, 5.18);
        glVertex2f(3.02, 5.21);
        glVertex2f(3.02, 5.25);
        glVertex2f(3.06, 5.25);
        glVertex2f(3.28, 5.31);
    glEnd();

    if (isDay)
    glColor3ub(255, 179, 71);    // Sunrise Orange
    else
    glColor3ub(72, 61, 139);     // Dark Slate Blue

    glBegin(GL_POLYGON);
        glVertex2f(4.62, 5.38);
        glVertex2f(4.62, 5.37);
        glVertex2f(4.67, 5.38);
        glVertex2f(4.74, 5.40);
        glVertex2f(5.17, 5.85);
        glVertex2f(5.44, 5.81);
        glVertex2f(5.16, 5.31);
        glVertex2f(5.13, 5.24);
        glVertex2f(4.97, 5.29);
        glVertex2f(4.62, 5.38);
    glEnd();

   if (isDay)
    glColor3ub(255, 179, 71);    // Sunrise Orange
    else
    glColor3ub(72, 61, 139);     // Dark Slate Blue

      glBegin(GL_POLYGON);
        glVertex2f(5.20, 5.37);
        glVertex2f(5.38, 5.37);
        glVertex2f(5.02, 5.17);
        glVertex2f(4.82, 5.18);
        glVertex2f(4.72, 5.20);
        glVertex2f(4.69, 5.23);
        glVertex2f(5.20, 5.37);
    glEnd();

    // Small black
    glLineWidth(1);
    glColor3ub(0, 0, 0);
    glBegin(GL_LINE_LOOP);
        glVertex2f(1.76, 5.81);
        glVertex2f(1.83, 5.79);
    glEnd();
    glLineWidth(1);
    glColor3ub(0, 0, 0);
    glBegin(GL_LINE_LOOP);
        glVertex2f(1.83, 5.79);
        glVertex2f(1.79, 5.62);
    glEnd();
    glLineWidth(1);
    glColor3ub(0, 0, 0);
    glBegin(GL_LINE_LOOP);
        glVertex2f(1.79, 5.62);
        glVertex2f(1.71, 5.64);
    glEnd();
    glLineWidth(1);
    glColor3ub(0, 0, 0);
    glBegin(GL_LINE_LOOP);
        glVertex2f(1.71, 5.64);
        glVertex2f(1.76, 5.81);
    glEnd();


    float angleDegrees = -10;
    float angleRadians = angleDegrees * (3.14159f / 180);  // Convert to radians
    float stepSize = 0.06;

    for (int i = 0; i < 42; i++) {
        if (i >= 16 && i <= 31) {
            continue;
        }

        float dx = cos(angleRadians) * stepSize * i;
        float dy = sin(angleRadians) * stepSize * i;

        glPushMatrix();
        glTranslatef(dx, dy, 0.0);

        glColor3ub(0, 0, 0); // window
        glBegin(GL_POLYGON);
            glVertex2f(1.91, 5.67);
            glVertex2f(1.91, 5.71);
            glVertex2f(1.95, 5.71);
            glVertex2f(1.94, 5.67);
            glVertex2f(1.91, 5.67);
        glEnd();

        glPopMatrix();
    }


    glColor3ub(0, 0, 0);
    glBegin(GL_POLYGON);
        glVertex2f(1.47, 5.83);
        glVertex2f(1.49, 5.83);
        glVertex2f(1.51, 5.83);
        glVertex2f(1.54, 5.82);
        glVertex2f(1.56, 5.81);
        glVertex2f(1.58, 5.81);
        glVertex2f(1.60, 5.79);
        glVertex2f(1.60, 5.78);
        glVertex2f(1.59, 5.76);
        glVertex2f(1.58, 5.74);
        glVertex2f(1.57, 5.74);
        glVertex2f(1.55, 5.74);
        glVertex2f(1.52, 5.74);
        glVertex2f(1.48, 5.74);
        glVertex2f(1.45, 5.75);
        glVertex2f(1.43, 5.76);
        glVertex2f(1.40, 5.77);
        glVertex2f(1.47, 5.83);
    glEnd();

    glPopMatrix();

}
void update(int value) {

    car1_x -= car_speed;
    car2_x -= car_speed;
    if (car1_x < -CAR_WIDTH / 2.0f) car1_x = 14.0f + CAR_WIDTH / 2.0f;
    if (car2_x < -CAR_WIDTH / 2.0f) car2_x = 14.0f + CAR_WIDTH / 2.0f;

    // Update airplane position
    airplane_x -= plane_speed;
    if (airplane_x < -PLANE_SCALED_WIDTH / 2.0f) airplane_x = 14.0f + PLANE_SCALED_WIDTH / 2.0f;
     // Update rain positions
     if (rainEnabled) {
    for (int i = 0; i < MAX_RAIN; i++) {
        rainY[i] -= 0.1f;
        if (rainY[i] < 0.0f) {
            rainY[i] = 9.0f;
            rainX[i] = (rand() % 1400) / 100.0f;
        }
    }
}

    glutPostRedisplay();
    glutTimerFunc(16, update, 0); // ~60 FPS
}
 void drawRain() {
    if (!rainEnabled) return;

    glColor3f(1.0, 1.0, 1.0); // blue rain
    glLineWidth(1.0f);

    for (int i = 0; i < MAX_RAIN; i++) {
        glBegin(GL_LINES);
            glVertex2f(rainX[i], rainY[i]);
            glVertex2f(rainX[i] + 0.05f, rainY[i] - 0.25f); // slanted drop
        glEnd();
    }
}

void displayAirport() {

     glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    glLineWidth(3.0f);
    glBegin(GL_LINE_LOOP);
    glColor3f(0.7f, 0.7f, 0.7f);
        glVertex2f(0.047, 1.20);
        glVertex2f(0.85, 1.20);
    glEnd();
    glLineWidth(3.0f);
    glBegin(GL_LINE_LOOP);
    glColor3f(0.7f, 0.7f, 0.7f);
        glVertex2f(1.33, 1.20);
        glVertex2f(2.03, 1.20);
    glEnd();

    glLineWidth(3.0f);
    glBegin(GL_LINE_LOOP);
    glColor3f(0.7f, 0.7f, 0.7f);
        glVertex2f(2.50, 1.20);
        glVertex2f(3.22, 1.20);
    glEnd();

        glBegin(GL_LINE_LOOP);
    glColor3f(0.7f, 0.7f, 0.7f);
        glVertex2f(3.67, 1.20);
        glVertex2f(4.37, 1.20);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3f(0.7f, 0.7f, 0.7f);
        glVertex2f(4.87, 1.20);
        glVertex2f(5.51, 1.20);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3f(0.7f, 0.7f, 0.7f);
        glVertex2f(5.94, 1.20);
        glVertex2f(6.68, 1.20);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3f(0.7f, 0.7f, 0.7f);
        glVertex2f(7.17, 1.20);
        glVertex2f(7.97, 1.20);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3f(0.7f, 0.7f, 0.7f);
        glVertex2f(8.47, 1.20);
        glVertex2f(9.17, 1.20);
    glEnd();

     glBegin(GL_LINE_LOOP);
    glColor3f(0.7f, 0.7f, 0.7f);
        glVertex2f(9.57, 1.20);
        glVertex2f(10.27, 1.20);
    glEnd();

     glBegin(GL_LINE_LOOP);
    glColor3f(0.7f, 0.7f, 0.7f);
        glVertex2f(10.67, 1.20);
        glVertex2f(11.37, 1.20);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3f(0.7f, 0.7f, 0.7f);
        glVertex2f(11.77, 1.20);
        glVertex2f(12.47, 1.20);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3f(0.7f, 0.7f, 0.7f);
        glVertex2f(12.87, 1.20);
        glVertex2f(13.77, 1.20);
    glEnd();

     glBegin(GL_LINE_LOOP);
    glColor3f(0.7f, 0.7f, 0.7f);
        glVertex2f(2.47, 1.82);
        glVertex2f(3.32, 2.24);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3f(0.7f, 0.7f, 0.7f);
        glVertex2f(3.6818, 2.431);
        glVertex2f(4.1046, 2.6404);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3f(0.7f, 0.7f, 0.7f);
        glVertex2f(4.3348, 2.7304);
        glVertex2f(4.655, 2.8856);
    glEnd();

     glBegin(GL_LINE_LOOP);
    glColor3f(0.7f, 0.7f, 0.7f);
        glVertex2f(9.4891, 2.8844);
        glVertex2f(9.7728, 2.7106);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3f(0.7f, 0.7f, 0.7f);
        glVertex2f(9.9654, 2.6154);
        glVertex2f(10.3482, 2.4092);
    glEnd();

     glBegin(GL_LINE_LOOP);
    glColor3f(0.7f, 0.7f, 0.7f);
        glVertex2f(10.6881, 2.2387);
        glVertex2f(11.5070, 1.8341);
    glEnd();


    glBegin(GL_POLYGON);
    glColor3f(0.7f, 0.7f, 0.7f);

        glVertex2f(6.0762, 3.1352);
        glVertex2f(7.9799, 3.1317);
        glVertex2f(8.0107, 3.0859);
        glVertex2f(6.0468, 3.0930);
    glEnd();
     glBegin(GL_POLYGON);
    glColor3f(0.7f, 0.7f, 0.7f);

        glVertex2f(12.2656, 3.1256);
        glVertex2f(13.9894, 3.1268);
        glVertex2f(13.9998, 3.0736);
        glVertex2f(12.3464, 3.0739);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.7f, 0.7f, 0.7f);

        glVertex2f(0.0544, 3.1317);
        glVertex2f(1.9523, 3.1317);
        glVertex2f(1.9014, 3.0802);
        glVertex2f(0, 3.0802);
    glEnd();





    // Draw fields (green)
    glColor3f(0.2f, 0.8f, 0.2f); // Natural green (grass)

    glBegin(GL_QUADS);
        glVertex2f(0.0, 0.58);
        glVertex2f(14.0, 0.58);
        glVertex2f(14.0, 0.0);
        glVertex2f(0.0, 0.0);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(0.0, 1.80);
        glVertex2f(1.04, 1.80);
        glVertex2f(2.26, 2.26);
        glVertex2f(0.0, 2.26);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(0.0, 2.58);
        glVertex2f(3.23, 2.58);
        glVertex2f(3.95, 2.88);
        glVertex2f(0.0, 2.88);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(5.33, 2.87);
        glVertex2f(8.85, 2.87);
        glVertex2f(10.62, 1.72);
        glVertex2f(3.54, 1.72);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(10.09, 2.90);
        glVertex2f(14.0, 2.90);
        glVertex2f(14.0, 1.71);
        glVertex2f(12.81, 1.71);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(0.0, 3.69);
        glVertex2f(14.0, 3.69);
        glVertex2f(14.0, 3.37);
        glVertex2f(0.0, 3.37);
    glEnd();

    // Draw road (gray)
    glColor3f(0.7f, 0.7f, 0.7f); // Dark gray road

    glBegin(GL_QUADS);
        glVertex2f(0.0, 0.3);
        glVertex2f(14.0, 0.3);
        glVertex2f(14.0, 0.0);
        glVertex2f(0.0, 0.0);
    glEnd();

     glColor3f(0.2f, 0.2f, 0.2f); // Dark gray road

    glBegin(GL_QUADS);
        glVertex2f(14.0, 3.55);
        glVertex2f(0.0, 3.55);
        glVertex2f(0.0, 3.70);
        glVertex2f(14.0, 3.70);
    glEnd();



    glColor3f(0.2f, 0.2f, 0.2f); // Dark gray road

    glBegin(GL_QUADS);
        glVertex2f(12.75, 3.85);
        glVertex2f(12.95, 3.75);
        glVertex2f(13.65, 3.75);
        glVertex2f(13.85, 3.85);
    glEnd();



    // Draw cars
    drawCar1();
    drawCar2();

    // Draw sky
    if (isDay) {
        glColor3f(0.53, 0.81, 0.92);
    } else {
        glColor3f(0.05, 0.05, 0.2);
    }
    glBegin(GL_QUADS);
        glVertex2f(0.0, 3.69);
        glVertex2f(14.0, 3.69);
        glVertex2f(14.0, 9.0);
        glVertex2f(0.0, 9.0);
    glEnd();

    // Draw sun/moon
    if (isDay) {
        glColor3f(1.0, 1.0, 0.0);
        drawCircle(12.0, 8.0, 0.5, 30);
    } else {
        glColor3f(0.9, 0.9, 0.9);
        drawCircle(12.0, 8.0, 0.5, 30);
    }




    // Draw cloud1
    static float cloudOffsetX = 0.0;
    cloudOffsetX += 0.001;   // slower speed, adjust as needed
    if (cloudOffsetX > 14.00)
        cloudOffsetX = 0.0;

    glPushMatrix();
    glTranslatef(cloudOffsetX, 1.0, 0.0); // Horizontal cloud movement

    // Cloud Drawing
    glColor3ub(255, 255, 255);
    glBegin(GL_POLYGON);
        glVertex2f(0.60, 6.50);
        glVertex2f(0.58, 6.52);
        glVertex2f(0.61, 6.56);
        glVertex2f(0.66, 6.57);
        glVertex2f(0.71, 6.57);
        glVertex2f(0.75, 6.57);
        glVertex2f(0.74, 6.62);
        glVertex2f(0.75, 6.66);
        glVertex2f(0.76, 6.71);
        glVertex2f(0.80, 6.76);
        glVertex2f(0.84, 6.80);
        glVertex2f(0.90, 6.81);
        glVertex2f(0.98, 6.80);
        glVertex2f(1.02, 6.79);
        glVertex2f(1.02, 6.83);
        glVertex2f(1.04, 6.88);
        glVertex2f(1.07, 6.93);
        glVertex2f(1.12, 6.96);
        glVertex2f(1.17, 6.99);
        glVertex2f(1.22, 7.01);
        glVertex2f(1.29, 7.02);
        glVertex2f(1.35, 7.03);
        glVertex2f(1.41, 7.02);
        glVertex2f(1.46, 7.01);
        glVertex2f(1.52, 6.99);
        glVertex2f(1.56, 6.96);
        glVertex2f(1.59, 6.93);
        glVertex2f(1.62, 6.89);
        glVertex2f(1.64, 6.85);
        glVertex2f(1.66, 6.81);
        glVertex2f(1.67, 6.79);
        glVertex2f(1.71, 6.83);
        glVertex2f(1.75, 6.84);
        glVertex2f(1.80, 6.85);
        glVertex2f(1.85, 6.84);
        glVertex2f(1.90, 6.81);
        glVertex2f(1.93, 6.79);
        glVertex2f(1.95, 6.76);
        glVertex2f(1.97, 6.73);
        glVertex2f(2.01, 6.73);
        glVertex2f(2.06, 6.74);
        glVertex2f(2.11, 6.73);
        glVertex2f(2.16, 6.71);
        glVertex2f(2.20, 6.70);
        glVertex2f(2.24, 6.67);
        glVertex2f(2.28, 6.65);
        glVertex2f(2.30, 6.62);
        glVertex2f(2.30, 6.58);
        glVertex2f(2.23, 6.53);
        glVertex2f(2.07, 6.49);
        glVertex2f(1.92, 6.45);
        glVertex2f(1.79, 6.44);
        glVertex2f(1.64, 6.43);
        glVertex2f(1.48, 6.42);
        glVertex2f(1.30, 6.42);
        glVertex2f(1.10, 6.43);
        glVertex2f(0.90, 6.44);
        glVertex2f(0.74, 6.46);
        glVertex2f(0.60, 6.50);
    glEnd();

    glPopMatrix();

    glutPostRedisplay();





// Draw cloud2
static float cloudOffsetX2 = -7.81;
const float cloudWidth = 1.2;
const float cloudMaxX = 14.0;

// Move the cloud
cloudOffsetX2 += 0.001;  // speed of cloud

//Reset position
if (cloudOffsetX2 > cloudMaxX)
    cloudOffsetX2 = -cloudWidth;

glPushMatrix();
glTranslatef(cloudOffsetX2 , 0.0, 0.0);  // Shift cloud so its left edge starts at 0


// Cloud2 Drawing
glColor3ub(255, 255, 255);
glBegin(GL_POLYGON);
    glVertex2f(5.81, 7.17);
    glVertex2f(5.83, 7.21);
    glVertex2f(5.90, 7.24);
    glVertex2f(5.96, 7.25);
    glVertex2f(6.01, 7.25);
    glVertex2f(6.04, 7.30);
    glVertex2f(6.09, 7.33);
    glVertex2f(6.15, 7.34);
    glVertex2f(6.22, 7.32);
    glVertex2f(6.24, 7.38);
    glVertex2f(6.29, 7.45);
    glVertex2f(6.36, 7.50);
    glVertex2f(6.45, 7.52);
    glVertex2f(6.54, 7.51);
    glVertex2f(6.60, 7.48);
    glVertex2f(6.64, 7.43);
    glVertex2f(6.65, 7.38);
    glVertex2f(6.71, 7.41);
    glVertex2f(6.77, 7.41);
    glVertex2f(6.82, 7.37);
    glVertex2f(6.84, 7.32);
    glVertex2f(6.82, 7.26);
    glVertex2f(6.88, 7.28);
    glVertex2f(6.95, 7.27);
    glVertex2f(6.99, 7.25);
    glVertex2f(6.99, 7.20);
    glVertex2f(6.93, 7.15);
    glVertex2f(6.86, 7.12);
    glVertex2f(6.77, 7.09);
    glVertex2f(6.68, 7.08);
    glVertex2f(6.53, 7.06);
    glVertex2f(6.35, 7.05);
    glVertex2f(6.21, 7.06);
    glVertex2f(6.05, 7.07);
    glVertex2f(5.92, 7.10);
    glVertex2f(5.81, 7.14);
    glVertex2f(5.81, 7.17);
glEnd();

glPopMatrix();

glutPostRedisplay();




static float cloudOffsetX3 = 0.0;
float cloudWidth3 = 0.30;
float sceneEndX = 13.42;


cloudOffsetX3 += 0.001;           // adjust speed
if (cloudOffsetX3 > sceneEndX )
    cloudOffsetX3 = -cloudWidth3;

glPushMatrix();
glTranslatef(cloudOffsetX3, 0.0, 0.0); // move cloud horizontally

// Cloud Drawing
glColor3ub(255, 255, 255);
glBegin(GL_POLYGON);
    glVertex2f(11.01 , 5.90);
    glVertex2f(11.05 , 5.94);
    glVertex2f(11.11, 5.95);
    glVertex2f(11.14 , 5.93);
    glVertex2f(11.17 , 5.91);
    glVertex2f(11.17 , 5.95);
    glVertex2f(11.18 , 5.99);
    glVertex2f(11.22 , 6.02);
    glVertex2f(11.26, 6.01);
    glVertex2f(11.30 , 5.98);
    glVertex2f(11.32 , 6.03);
    glVertex2f(11.37 , 6.08);
    glVertex2f(11.44 , 6.10);
    glVertex2f(11.50 , 6.10);
    glVertex2f(11.55 , 6.08);
    glVertex2f(11.58 , 6.04);
    glVertex2f(11.60 , 6.00);
    glVertex2f(11.60 , 5.94);
    glVertex2f(11.60 , 5.90);
    glVertex2f(11.65 , 5.90);
    glVertex2f(11.71 , 5.90);
    glVertex2f(11.76 , 5.89);
    glVertex2f(11.78 , 5.85);
    glVertex2f(11.75 , 5.81);
    glVertex2f(11.69 , 5.78);
    glVertex2f(11.60 , 5.77);
    glVertex2f(11.47 , 5.76);
    glVertex2f(11.35 , 5.77);
    glVertex2f(11.23 , 5.78);
    glVertex2f(11.13 , 5.80);
    glVertex2f(11.06 , 5.83);
    glVertex2f(11.02 , 5.86);
    glVertex2f(11.01 , 5.90);
glEnd();

glPopMatrix();

glutPostRedisplay();

// parked plane Body part (Blue)
glBegin(GL_POLYGON);
glColor3f(1.0f, 0.0f, 0.0f);
    glVertex2f(9.1701f, 4.15f); // K_7
    glVertex2f(9.1701f, 4.19f); // L_7
    glVertex2f(9.1601f, 4.20f); // M_7
    glVertex2f(9.1601f, 4.45f); // N_7
    glVertex2f(9.1401f, 4.44f); // O_7
    glVertex2f(9.1201f, 4.21f); // P_7
    glVertex2f(9.1101f, 4.19f); // Q_7
    glVertex2f(9.1001f, 4.16f); // R_7
    glVertex2f(9.1701f, 4.15f); // K_7
glEnd();

// White body extension
glBegin(GL_POLYGON);
glColor3f(0.75f, 0.75f, 0.75f);
    glVertex2f(9.2601f, 4.00f); // B_7
    glVertex2f(9.2601f, 4.03f); // C_7
    glVertex2f(9.2601f, 4.06f); // D_7
    glVertex2f(9.2501f, 4.08f); // E_7
    glVertex2f(9.2401f, 4.10f); // H_7
    glVertex2f(9.2201f, 4.13f); // I_7
    glVertex2f(9.2001f, 4.14f); // J_7
    glVertex2f(9.1701f, 4.15f); // K_7
    glVertex2f(9.1001f, 4.16f); // R_7
    glVertex2f(9.0701f, 4.16f); // S_7
    glVertex2f(9.0401f, 4.14f); // T_7
    glVertex2f(9.0201f, 4.13f); // U_7
    glVertex2f(8.9901f, 4.10f); // V_7
    glVertex2f(8.7901f, 4.13f); // W_7
    glVertex2f(8.7901f, 4.13f); // Z_7
    glVertex2f(8.9701f, 4.09f); // A_8
    glVertex2f(8.9601f, 4.05f); // B_8
    glVertex2f(8.9501f, 4.04f); // C_8
    glVertex2f(8.9501f, 4.02f); // D_8
    glVertex2f(8.9501f, 4.00f); // E_8
    glVertex2f(8.8001f, 4.02f); // F_8
    glVertex2f(8.5901f, 4.05f); // G_8
    glVertex2f(8.3701f, 4.07f); // H_8
    glVertex2f(8.3301f, 4.08f); // I_8
    glVertex2f(8.3301f, 4.06f); // J_8
    glVertex2f(8.9501f, 3.94f); // L_8
    glVertex2f(8.6501f, 4.00f); // K_8
    glVertex2f(8.9701f, 3.90f); // M_8
    glVertex2f(9.0001f, 3.87f); // N_8
    glVertex2f(9.0301f, 3.85f); // O_8
    glVertex2f(9.0801f, 3.84f); // P_8
    glVertex2f(9.1401f, 3.84f); // Q_8
    glVertex2f(9.1801f, 3.86f); // R_8
    glVertex2f(9.2201f, 3.89f); // S_8
    glVertex2f(9.2401f, 3.93f); // T_8
    glVertex2f(9.2501f, 3.94f); // U_8
glEnd();

// Right front wing
glColor3f(0.75f, 0.75f, 0.75f);
glBegin(GL_POLYGON);
    glVertex2f(9.9001f, 4.06f); // U_6
    glVertex2f(9.9001f, 4.07f); // V_6
    glVertex2f(9.7901f, 4.06f); // W_6
    glVertex2f(9.6501f, 4.05f); // Z_6
    glVertex2f(9.3401f, 4.01f); // A_7
    glVertex2f(9.2601f, 4.00f); // B_7
    glVertex2f(9.2201f, 3.89f); // S_8
    glVertex2f(9.9001f, 4.06f); // U_6
glEnd();

// Right back wing
glColor3f(0.75f, 0.75f, 0.75f);
glBegin(GL_POLYGON);
    glVertex2f(9.2501f, 4.08f); // E_7
    glVertex2f(9.4401f, 4.12f); // F_7
    glVertex2f(9.4401f, 4.13f); // G_7
    glVertex2f(9.2401f, 4.10f); // H_7
    glVertex2f(9.2501f, 4.08f); // E_7
glEnd();

// Engine (translated X)
glColor3ub(0, 0, 0);
drawCircle(9.4276f, 3.8978f, 0.07f, 100);
glColor3ub(0, 0, 0);
drawCircle(8.7623f, 3.8993f, 0.07f, 100);
glColor3ub(255, 255, 255);
drawCircle(9.4276f, 3.8978f, 0.03f, 100);
glColor3ub(255, 255, 255);
drawCircle(8.7623f, 3.8993f, 0.03f, 100);

// Glass parts (each X shifted)
glColor4f(0.2f, 0.2f, 0.2f, 0.5f);
glBegin(GL_POLYGON);
    glVertex2f(9.0054f, 4.0524f);
    glVertex2f(9.0301f, 4.05f);
    glVertex2f(9.0201f, 4.01f);
    glVertex2f(8.9841f, 4.01f);
glEnd();

glBegin(GL_POLYGON);
    glVertex2f(9.0383f, 4.049f);
    glVertex2f(9.0891f, 4.0432f);
    glVertex2f(9.0901f, 4.0f);
    glVertex2f(9.0269f, 4.009f);
glEnd();

glBegin(GL_POLYGON);
    glVertex2f(9.0965f, 4.0432f);
    glVertex2f(9.1501f, 4.05f);
    glVertex2f(9.1647f, 4.0091f);
    glVertex2f(9.0961f, 4.00f);
glEnd();

glBegin(GL_POLYGON);
    glVertex2f(9.1567f, 4.050f);
    glVertex2f(9.1831f, 4.0518f);
    glVertex2f(9.2041f, 4.0169f);
    glVertex2f(9.1725f, 4.0099f);
glEnd();

// Wheels (shifted in X)
glBegin(GL_POLYGON);
glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(8.8807f, 3.9546f);
    glVertex2f(8.8807f, 3.7530f);
    glVertex2f(8.8972f, 3.7530f);
    glVertex2f(8.8972f, 3.9511f);
glEnd();

glBegin(GL_POLYGON);
glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(8.9101f, 3.80f);
    glVertex2f(8.8913f, 3.8112f);
    glVertex2f(8.8701f, 3.80f);
    glVertex2f(8.8701f, 3.75f);
    glVertex2f(8.8906f, 3.7304f);
    glVertex2f(8.9101f, 3.75f);
glEnd();

// Front wheel
glBegin(GL_POLYGON);
glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(9.0861f, 3.8398f);
    glVertex2f(9.1101f, 3.84f);
    glVertex2f(9.1101f, 3.64f);
    glVertex2f(9.0870f, 3.6416f);
glEnd();

glBegin(GL_POLYGON);
glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(9.0904f, 3.6749f);
    glVertex2f(9.0765f, 3.6650f);
    glVertex2f(9.0757f, 3.6249f);
    glVertex2f(9.0897f, 3.6164f);
    glVertex2f(9.1069f, 3.6161f);
    glVertex2f(9.1186f, 3.6247f);
    glVertex2f(9.1189f, 3.6603f);
    glVertex2f(9.1061f, 3.6742f);
    glVertex2f(9.0904f, 3.6749f);
glEnd();

// Right wheel
glBegin(GL_POLYGON);
glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(9.2919f, 3.9505f);
    glVertex2f(9.3093f, 3.9539f);
    glVertex2f(9.3102f, 3.7809f);
    glVertex2f(9.2901f, 3.7786f);
glEnd();

glBegin(GL_POLYGON);
glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(9.2992f, 3.8266f);
    glVertex2f(9.3232f, 3.8168f);
    glVertex2f(9.3212f, 3.7618f);
    glVertex2f(9.2995f, 3.7478f);
    glVertex2f(9.2761f, 3.7600f);
    glVertex2f(9.2756f, 3.8147f);
    glVertex2f(9.2992f, 3.8266f);
glEnd();

//Translated Airplane (X - 7.95)

glBegin(GL_POLYGON);
glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(5.23f, 4.15f); // K_7
    glVertex2f(5.23f, 4.19f); // L_7
    glVertex2f(5.22f, 4.20f); // M_7
    glVertex2f(5.22f, 4.45f); // N_7
    glVertex2f(5.20f, 4.44f); // O_7
    glVertex2f(5.18f, 4.21f); // P_7
    glVertex2f(5.17f, 4.19f); // Q_7
    glVertex2f(5.16f, 4.16f); // R_7
    glVertex2f(5.23f, 4.15f); // K_7
glEnd();

glBegin(GL_POLYGON);
glColor3f(0.0f, 0.0f, 1.0f);
    glVertex2f(5.32f, 4.00f); // B_7
    glVertex2f(5.32f, 4.03f); // C_7
    glVertex2f(5.32f, 4.06f); // D_7
    glVertex2f(5.31f, 4.08f); // E_7
    glVertex2f(5.30f, 4.10f); // H_7
    glVertex2f(5.28f, 4.13f); // I_7
    glVertex2f(5.26f, 4.14f); // J_7
    glVertex2f(5.23f, 4.15f); // K_7
    glVertex2f(5.16f, 4.16f); // R_7
    glVertex2f(5.13f, 4.16f); // S_7
    glVertex2f(5.10f, 4.14f); // T_7
    glVertex2f(5.08f, 4.13f); // U_7
    glVertex2f(5.05f, 4.10f); // V_7
    glVertex2f(4.85f, 4.13f); // W_7
    glVertex2f(4.85f, 4.13f); // Z_7
    glVertex2f(5.03f, 4.09f); // A_8
    glVertex2f(5.02f, 4.05f); // B_8
    glVertex2f(5.01f, 4.04f); // C_8
    glVertex2f(5.01f, 4.02f); // D_8
    glVertex2f(5.01f, 4.00f); // E_8
    glVertex2f(4.86f, 4.02f); // F_8
    glVertex2f(4.65f, 4.05f); // G_8
    glVertex2f(4.43f, 4.07f); // H_8
    glVertex2f(4.39f, 4.08f); // I_8
    glVertex2f(4.39f, 4.06f); // J_8
    glVertex2f(5.01f, 3.94f); // L_8
    glVertex2f(4.71f, 4.00f); // K_8

    glVertex2f(5.03f, 3.90f); // M_8
    glVertex2f(5.06f, 3.87f); // N_8
    glVertex2f(5.09f, 3.85f); // O_8
    glVertex2f(5.14f, 3.84f); // P_8
    glVertex2f(5.20f, 3.84f); // Q_8
    glVertex2f(5.24f, 3.86f); // R_8
    glVertex2f(5.28f, 3.89f); // S_8
    glVertex2f(5.30f, 3.93f); // T_8
    glVertex2f(5.31f, 3.94f); // U_8
glEnd();

// right front wing
glColor3f(0.0f, 0.0f, 1.0f);
glBegin(GL_POLYGON);
    glVertex2f(5.96f, 4.06f); // U_6
    glVertex2f(5.96f, 4.07f); // V_6
    glVertex2f(5.85f, 4.06f); // W_6
    glVertex2f(5.71f, 4.05f); // Z_6
    glVertex2f(5.40f, 4.01f); // A_7
    glVertex2f(5.32f, 4.00f); // B_7
    glVertex2f(5.28f, 3.89f); // S_8
    glVertex2f(5.96f, 4.06f); // U_6
glEnd();

// right back wing
glColor3f(0.0f, 0.0f, 1.0f);
glBegin(GL_POLYGON);
    glVertex2f(5.31f, 4.08f); // E_7
    glVertex2f(5.50f, 4.12f); // F_7
    glVertex2f(5.50f, 4.13f); // G_7
    glVertex2f(5.30f, 4.10f); // H_7
    glVertex2f(5.31f, 4.08f); // E_7
glEnd();

// engines
glColor3ub(0, 0, 0);
drawCircle(5.487478f, 3.897834f, 0.07f, 100);
glColor3ub(0, 0, 0);
drawCircle(4.822174f, 3.899328f, 0.07f, 100);
glColor3ub(255, 255, 255);
drawCircle(5.487478f, 3.897834f, 0.03f, 100);
glColor3ub(255, 255, 255);
drawCircle(4.822174f, 3.899328f, 0.03f, 100);

// Glass 1
glColor4f(0.2f, 0.2f, 0.2f, 0.5f);
glBegin(GL_POLYGON);
    glVertex2f(5.0653f, 4.0524f);
    glVertex2f(5.09f, 4.05f);
    glVertex2f(5.08f, 4.01f);
    glVertex2f(5.044f, 4.01f);
glEnd();

// Glass 2
glBegin(GL_POLYGON);
    glVertex2f(5.0982f, 4.049f);
    glVertex2f(5.149f, 4.0432f);
    glVertex2f(5.15f, 4.0f);
    glVertex2f(5.0868f, 4.009f);
glEnd();

// Glass 3
glBegin(GL_POLYGON);
    glVertex2f(5.1564f, 4.0432f);
    glVertex2f(5.21f, 4.05f);
    glVertex2f(5.2246f, 4.0091f);
    glVertex2f(5.1560f, 4.00f);
glEnd();

// Glass 4
glBegin(GL_POLYGON);
    glVertex2f(5.2166f, 4.050f);
    glVertex2f(5.243f, 4.0518f);
    glVertex2f(5.264f, 4.0169f);
    glVertex2f(5.2324f, 4.009920f);
glEnd();

// Wheels (left)
glBegin(GL_POLYGON);
glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(4.9406f, 3.9546f);
    glVertex2f(4.9406f, 3.7530f);
    glVertex2f(4.9571f, 3.7530f);
    glVertex2f(4.9571f, 3.9511f);
glEnd();

glBegin(GL_POLYGON);
glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(4.97f, 3.80f);
    glVertex2f(4.9512f, 3.8112f);
    glVertex2f(4.93f, 3.80f);
    glVertex2f(4.93f, 3.75f);
    glVertex2f(4.9505f, 3.7304f);
    glVertex2f(4.97f, 3.75f);
glEnd();

// Front wheel stand
glBegin(GL_POLYGON);
glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(5.1460f, 3.8398f);
    glVertex2f(5.17f, 3.84f);
    glVertex2f(5.17f, 3.64f);
    glVertex2f(5.1469f, 3.6416f);
glEnd();

// Front wheel
glBegin(GL_POLYGON);
glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(5.1503f, 3.6749f);
    glVertex2f(5.1364f, 3.6650f);
    glVertex2f(5.1356f, 3.6249f);
    glVertex2f(5.1496f, 3.6164f);
    glVertex2f(5.1669f, 3.6161f);
    glVertex2f(5.1785f, 3.6247f);
    glVertex2f(5.1788f, 3.6603f);
    glVertex2f(5.1660f, 3.6742f);
    glVertex2f(5.1503f, 3.6749f);
glEnd();

// Wheels (right)
glBegin(GL_POLYGON);
glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(5.3518f, 3.9505f);
    glVertex2f(5.3692f, 3.9539f);
    glVertex2f(5.3701f, 3.7809f);
    glVertex2f(5.35f, 3.7786f);
glEnd();

glBegin(GL_POLYGON);
glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(5.3591f, 3.8266f);
    glVertex2f(5.3831f, 3.8168f);
    glVertex2f(5.3811f, 3.7618f);
    glVertex2f(5.3594f, 3.7478f);
    glVertex2f(5.3360f, 3.7600f);
    glVertex2f(5.3355f, 3.8147f);
    glVertex2f(5.3591f, 3.8266f);
glEnd();

//Parked plane
    glBegin(GL_POLYGON);
    glColor3f(0.0f, 0.0f, 1.0f);
        glVertex2f(13.18f, 4.15f); // K_7
        glVertex2f(13.18f, 4.19f); // L_7
        glVertex2f(13.17f, 4.20f); // M_7
        glVertex2f(13.17f, 4.45f); // N_7
        glVertex2f(13.15f, 4.44f); // O_7
        glVertex2f(13.13f, 4.21f); // P_7
        glVertex2f(13.12f, 4.19f); // Q_7
        glVertex2f(13.11f, 4.16f); // R_7
        glVertex2f(13.18f, 4.15f); // K_7
         glEnd();
    glBegin(GL_POLYGON);
    glColor3f(1.0f, 1.0f, 1.0f);
        glVertex2f(13.27f, 4.00f); // B_7
        glVertex2f(13.27f, 4.03f); // C_7
        glVertex2f(13.27f, 4.06f); // D_7
        glVertex2f(13.26f, 4.08f); // E_7
        glVertex2f(13.25f, 4.10f); // H_7
        glVertex2f(13.23f, 4.13f); // I_7
        glVertex2f(13.21f, 4.14f); // J_7
        glVertex2f(13.18f, 4.15f); // K_7
        glVertex2f(13.11f, 4.16f); // R_7
        glVertex2f(13.08f, 4.16f); // S_7
        glVertex2f(13.05f, 4.14f); // T_7
        glVertex2f(13.03f, 4.13f); // U_7
        glVertex2f(13.00f, 4.10f); // V_7
        glVertex2f(12.80f, 4.13f); // W_7
        glVertex2f(12.80f, 4.13f); // Z_7
        glVertex2f(12.98f, 4.09f); // A_8
        glVertex2f(12.97f, 4.05f); // B_8
        glVertex2f(12.96f, 4.04f); // C_8
        glVertex2f(12.96f, 4.02f); // D_8
        glVertex2f(12.96f, 4.00f); // E_8
        glVertex2f(12.81f, 4.02f); // F_8
        glVertex2f(12.60f, 4.05f); // G_8
        glVertex2f(12.38f, 4.07f); // H_8
        glVertex2f(12.34f, 4.08f); // I_8
        glVertex2f(12.34f, 4.06f); // J_8
        glVertex2f(12.96f, 3.94f); // L_8
        glVertex2f(12.66f, 4.00f); // K_8

        glVertex2f(12.98f, 3.90f); // M_8
        glVertex2f(13.01f, 3.87f); // N_8
        glVertex2f(13.04f, 3.85f); // O_8
        glVertex2f(13.09f, 3.84f); // P_8
        glVertex2f(13.15f, 3.84f); // Q_8
        glVertex2f(13.19f, 3.86f); // R_8
        glVertex2f(13.23f, 3.89f); // S_8
        glVertex2f(13.25f, 3.93f); // T_8
        glVertex2f(13.26f, 3.94f); // U_8

    glEnd();

   glColor3f(1.0f, 1.0f, 1.0f);
   //right front wing
    glBegin(GL_POLYGON);
        glVertex2f(13.91f, 4.06f); // U_6
        glVertex2f(13.91f, 4.07f); // V_6
        glVertex2f(13.80f, 4.06f); // W_6
        glVertex2f(13.66f, 4.05f); // Z_6
        glVertex2f(13.35f, 4.01f); // A_7
        glVertex2f(13.27f, 4.00f); // B_7
        glVertex2f(13.23f, 3.89f); // S_8
        glVertex2f(13.91f, 4.06f); // U_6

    glEnd();
    //right back wing
    glColor3f(1.0f, 1.0f, 1.0f);
     glBegin(GL_POLYGON);
        glVertex2f(13.26f, 4.08f); // E_7
        glVertex2f(13.45f, 4.12f); // F_7
        glVertex2f(13.45f, 4.13f); // G_7
        glVertex2f(13.25f, 4.10f); // H_7
        glVertex2f(13.26f, 4.08f); // E_7
      glEnd();

      //engine
      glColor3ub(0, 0, 0); // Black
      drawCircle(13.437478f, 3.897834f, 0.07f, 100);
      glColor3ub(0, 0, 0); // Black
      drawCircle(12.7721743895289f,3.8993276942681f, 0.07f, 100);
      glColor3ub(255, 255, 255); // Black
      drawCircle(13.437478f, 3.897834f, 0.03f, 100);
      glColor3ub(255, 255, 255); // Black
      drawCircle(12.7721743895289f,3.8993276942681f, 0.03f, 100);

      glColor4f(0.2f, 0.2f, 0.2f, 0.5f);

    // Glass 1: Quadrilateral using given points in order
    glBegin(GL_POLYGON);
    glVertex2f(13.0153f, 4.0524f);  // R5
    glVertex2f(13.04f, 4.05f);      // C9
    glVertex2f(13.03f, 4.01f);      // D9
    glVertex2f(12.994f, 4.01f);     // E9
    glEnd();

    // Glass 2: Quadrilateral using given points in order
    glBegin(GL_POLYGON);
    glVertex2f(13.0482f, 4.049f);   // F9
    glVertex2f(13.099f, 4.0432f);   // G9
    glVertex2f(13.1f, 4.0f);        // H9
    glVertex2f(13.0368f, 4.009f);   // I9


    glEnd();

    // Glass 3: Quadrilateral using given points in order
    glBegin(GL_POLYGON);
    glVertex2f(13.1064f, 4.0432f);  // J9
    glVertex2f(13.16f, 4.05f);      // K9
    glVertex2f(13.1746f, 4.0091f);  // L9
    glVertex2f(13.1060f, 4.00f);    // M9
    glEnd();

    // Glass 4: Quadrilateral using given points in order
    glBegin(GL_POLYGON);
    glVertex2f(13.1666f, 4.050f);   // N9
    glVertex2f(13.193f, 4.0518f);   // O9
    glVertex2f(13.214f, 4.0169f);   // P9
    glVertex2f(13.1824f, 4.009920f);// Q9
    glEnd();

    //Plane Wheel st
    glBegin(GL_POLYGON);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(12.8906f, 3.9546f);   // R9
    glVertex2f(12.8906f, 3.7530f);   // s9
    glVertex2f(12.9071f, 3.7530f);   // T9
    glVertex2f(12.9071f, 3.9511f);// U9
    glEnd();

    //Plane wheel
    glBegin(GL_POLYGON);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(12.92f, 3.80f);   // Z9
    glVertex2f(12.9012f, 3.8112f);   // W9
    glVertex2f(12.88f, 3.80f);   // V9
    glVertex2f(12.88f, 3.75f);// C10
    glVertex2f(12.9005f, 3.7304f);   //
    glVertex2f(12.92f, 3.75f);//
    glEnd();


    //Plane front Wheel st
    glBegin(GL_POLYGON);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(13.0960f, 3.8398f);   // R9
    glVertex2f(13.12f, 3.84f);   // s9
    glVertex2f(13.12f, 3.64f);   // T9
    glVertex2f(13.0969f, 3.6416f);// U9
    glEnd();

     //front Plane wheel
    glBegin(GL_POLYGON);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(13.1003f, 3.6749f);   // Z9
    glVertex2f(13.0864f, 3.6650f);   // W9
    glVertex2f(13.0856f, 3.6249f);   // V9
    glVertex2f(13.0996f, 3.6164);// C10
    glVertex2f(13.1169f, 3.6161f);   //
    glVertex2f(13.1285f, 3.6247f);//
    glVertex2f(13.1288f, 3.6603f);   // W9
    glVertex2f(13.1160f, 3.6742f);
    glVertex2f(13.1003f, 3.6749f);

    glEnd();

    //Plane Wheel st
    glBegin(GL_POLYGON);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(13.3018f, 3.9505f);   // R9
    glVertex2f(13.3192f, 3.9539f);   // s9
    glVertex2f(13.3201f, 3.7809f);   // T9
    glVertex2f(13.30f, 3.7786f);// U9
    glEnd();

     // Plane wheel
    glBegin(GL_POLYGON);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(13.3091f, 3.8266);   // Z9
    glVertex2f(13.3331f, 3.8168f);   // W9
    glVertex2f(13.3311f, 3.7618f);   // V9
    glVertex2f(13.3094f, 3.7478);// C10
    glVertex2f(13.2860f, 3.7600f);   //
    glVertex2f(13.2855f, 3.8147f);//
    glVertex2f(13.3091f, 3.8266);

    glEnd();





    //Plane parked left side right side
    glBegin(GL_POLYGON);
glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(0.853783f, 4.15f); // K_7
    glVertex2f(0.853783f, 4.19f); // L_7
    glVertex2f(0.843783f, 4.20f); // M_7
    glVertex2f(0.843783f, 4.45f); // N_7
    glVertex2f(0.823783f, 4.44f); // O_7
    glVertex2f(0.803783f, 4.21f); // P_7
    glVertex2f(0.793783f, 4.19f); // Q_7
    glVertex2f(0.783783f, 4.16f); // R_7
    glVertex2f(0.853783f, 4.15f); // K_7
glEnd();


glBegin(GL_POLYGON);
glColor3f(1.0f, 1.0f, 0.0f);
    glVertex2f(0.943783f, 4.00f); // B_7
    glVertex2f(0.943783f, 4.03f); // C_7
    glVertex2f(0.943783f, 4.06f); // D_7
    glVertex2f(0.933783f, 4.08f); // E_7
    glVertex2f(0.923783f, 4.10f); // H_7
    glVertex2f(0.903783f, 4.13f); // I_7
    glVertex2f(0.883783f, 4.14f); // J_7
    glVertex2f(0.853783f, 4.15f); // K_7
    glVertex2f(0.783783f, 4.16f); // R_7
    glVertex2f(0.753783f, 4.16f); // S_7
    glVertex2f(0.723783f, 4.14f); // T_7
    glVertex2f(0.703783f, 4.13f); // U_7
    glVertex2f(0.673783f, 4.10f); // V_7
    glVertex2f(0.473783f, 4.13f); // W_7
    glVertex2f(0.473783f, 4.13f); // Z_7
    glVertex2f(0.653783f, 4.09f); // A_8
    glVertex2f(0.643783f, 4.05f); // B_8
    glVertex2f(0.633783f, 4.04f); // C_8
    glVertex2f(0.633783f, 4.02f); // D_8
    glVertex2f(0.633783f, 4.00f); // E_8
    glVertex2f(0.483783f, 4.02f); // F_8
    glVertex2f(0.273783f, 4.05f); // G_8
    glVertex2f(0.053783f, 4.07f); // H_8
    glVertex2f(0.013783f, 4.08f); // I_8
    glVertex2f(0.013783f, 4.06f); // J_8
    glVertex2f(0.633783f, 3.94f); // L_8
    glVertex2f(0.333783f, 4.00f); // K_8
    glVertex2f(0.653783f, 3.90f); // M_8
    glVertex2f(0.683783f, 3.87f); // N_8
    glVertex2f(0.713783f, 3.85f); // O_8
    glVertex2f(0.763783f, 3.84f); // P_8
    glVertex2f(0.823783f, 3.84f); // Q_8
    glVertex2f(0.863783f, 3.86f); // R_8
    glVertex2f(0.903783f, 3.89f); // S_8
    glVertex2f(0.923783f, 3.93f); // T_8
    glVertex2f(0.933783f, 3.94f); // U_8
glEnd();

// right front wing
glColor3f(1.0f, 1.0f, 0.0f);
glBegin(GL_POLYGON);
    glVertex2f(1.583783f, 4.06f); // U_6
    glVertex2f(1.583783f, 4.07f); // V_6
    glVertex2f(1.473783f, 4.06f); // W_6
    glVertex2f(1.333783f, 4.05f); // Z_6
    glVertex2f(1.023783f, 4.01f); // A_7
    glVertex2f(0.943783f, 4.00f); // B_7
    glVertex2f(0.903783f, 3.89f); // S_8
    glVertex2f(1.583783f, 4.06f); // U_6
glEnd();

// right back wing
glColor3f(1.0f, 1.0f, 0.0f);
glBegin(GL_POLYGON);
    glVertex2f(0.933783f, 4.08f); // E_7
    glVertex2f(1.123783f, 4.12f); // F_7
    glVertex2f(1.123783f, 4.13f); // G_7
    glVertex2f(0.923783f, 4.10f); // H_7
    glVertex2f(0.933783f, 4.08f); // E_7
glEnd();

// engine
glColor3ub(0, 0, 0);
drawCircle(1.111261f, 3.897834f, 0.07f, 100);
glColor3ub(0, 0, 0);
drawCircle(0.445957f, 3.899328f, 0.07f, 100);
glColor3ub(255, 255, 255);
drawCircle(1.111261f, 3.897834f, 0.03f, 100);
glColor3ub(255, 255, 255);
drawCircle(0.445957f, 3.899328f, 0.03f, 100);

// Glass 1
glColor4f(0.2f, 0.2f, 0.2f, 0.5f);
glBegin(GL_POLYGON);
    glVertex2f(0.689083f, 4.0524f);
    glVertex2f(0.713783f, 4.05f);
    glVertex2f(0.703783f, 4.01f);
    glVertex2f(0.667783f, 4.01f);
glEnd();

// Glass 2
glBegin(GL_POLYGON);
    glVertex2f(0.721983f, 4.049f);
    glVertex2f(0.772783f, 4.0432f);
    glVertex2f(0.773783f, 4.0f);
    glVertex2f(0.710583f, 4.009f);
glEnd();

// Glass 3
glBegin(GL_POLYGON);
    glVertex2f(0.780183f, 4.0432f);
    glVertex2f(0.833783f, 4.05f);
    glVertex2f(0.848383f, 4.0091f);
    glVertex2f(0.779783f, 4.00f);
glEnd();

// Glass 4
glBegin(GL_POLYGON);
    glVertex2f(0.840383f, 4.050f);
    glVertex2f(0.866783f, 4.0518f);
    glVertex2f(0.887783f, 4.0169f);
    glVertex2f(0.856183f, 4.00992f);
glEnd();

// Plane Wheel St
glBegin(GL_POLYGON);
glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(0.564383f, 3.9546f);
    glVertex2f(0.564383f, 3.7530f);
    glVertex2f(0.580883f, 3.7530f);
    glVertex2f(0.580883f, 3.9511f);
glEnd();

// Plane Wheel
glBegin(GL_POLYGON);
glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(0.593783f, 3.80f);
    glVertex2f(0.5750f, 3.8112f);
    glVertex2f(0.553783f, 3.80f);
    glVertex2f(0.553783f, 3.75f);
    glVertex2f(0.574283f, 3.7304f);
    glVertex2f(0.593783f, 3.75f);
glEnd();

// Front Plane Wheel St
glBegin(GL_POLYGON);
glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(0.769783f, 3.8398f);
    glVertex2f(0.793783f, 3.84f);
    glVertex2f(0.793783f, 3.64f);
    glVertex2f(0.770683f, 3.6416f);
glEnd();

// Front Plane Wheel
glBegin(GL_POLYGON);
glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(0.774083f, 3.6749f);
    glVertex2f(0.760183f, 3.6650f);
    glVertex2f(0.759383f, 3.6249f);
    glVertex2f(0.773383f, 3.6164f);
    glVertex2f(0.790683f, 3.6161f);
    glVertex2f(0.802283f, 3.6247f);
    glVertex2f(0.802583f, 3.6603f);
    glVertex2f(0.789783f, 3.6742f);
    glVertex2f(0.774083f, 3.6749f);
glEnd();

// Plane Wheel St
glBegin(GL_POLYGON);
glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(0.975583f, 3.9505f);
    glVertex2f(0.992983f, 3.9539f);
    glVertex2f(0.993883f, 3.7809f);
    glVertex2f(0.973783f, 3.7786f);
glEnd();

// Plane Wheel
glBegin(GL_POLYGON);
glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(0.982883f, 3.8266f);
    glVertex2f(1.006883f, 3.8168f);
    glVertex2f(1.004883f, 3.7618f);
    glVertex2f(0.983183f, 3.7478f);
    glVertex2f(0.960783f, 3.7600f);
    glVertex2f(0.960283f, 3.8147f);
    glVertex2f(0.982883f, 3.8266f);
glEnd();





// Draw terminals
    // Terminal 1
    float shiftX_T1 = -4.0f;

    if (isDay) {
        glColor3f(0.95, 0.95, 0.95); // Off-white
        glBegin(GL_QUADS); // Top Floor
            glVertex2f(5.38 + shiftX_T1, 6.0);
            glVertex2f(8.5 + shiftX_T1, 6.0);
            glVertex2f(8.5 + shiftX_T1, 5.5);
            glVertex2f(5.38 + shiftX_T1, 5.5);
        glEnd();
        glColor3f(0.95, 0.95, 0.95);
        glBegin(GL_LINE_LOOP);
            glVertex2f(4.5, 6.0);
            glVertex2f(5.38, 6.0);
            glEnd();


        glColor3f(0.0f, 0.4f, 0.8f);// Black
        glBegin(GL_QUADS); // Fourth Floor
            glVertex2f(5.38 + shiftX_T1, 5.5);
            glVertex2f(8.5 + shiftX_T1, 5.5);
            glVertex2f(8.5 + shiftX_T1, 5.0);
            glVertex2f(5.38 + shiftX_T1, 5.0);
        glEnd();
        glColor3f(0.95, 0.95, 0.95);
        glBegin(GL_QUADS); // Third Floor
            glVertex2f(5.38 + shiftX_T1, 5.0);
            glVertex2f(8.5 + shiftX_T1, 5.0);
            glVertex2f(8.5 + shiftX_T1, 4.5);
            glVertex2f(5.38 + shiftX_T1, 4.5);
        glEnd();

        glColor3f(0.0f, 0.4f, 0.8f);
        glBegin(GL_QUADS); // Second Floor
            glVertex2f(5.38 + shiftX_T1, 4.5);
            glVertex2f(8.5 + shiftX_T1, 4.5);
            glVertex2f(8.5 + shiftX_T1, 4.0);
            glVertex2f(5.38 + shiftX_T1, 4.0);
        glEnd();
        glColor3f(0.95, 0.95, 0.95);
        glBegin(GL_QUADS); // First Floor
            glVertex2f(5.38 + shiftX_T1, 4.0);
            glVertex2f(8.5 + shiftX_T1, 4.0);
            glVertex2f(8.5 + shiftX_T1, 3.7 );
            glVertex2f(5.38 + shiftX_T1, 3.7 );
        glEnd();
    } else {
        glColor3f(1.0, 1.0, 1.0); // White
        glBegin(GL_QUADS); // Top Floor
            glVertex2f(5.38 + shiftX_T1, 6.0);
            glVertex2f(8.5 + shiftX_T1, 6.0);
            glVertex2f(8.5 + shiftX_T1, 5.5);
            glVertex2f(5.38 + shiftX_T1, 5.5);
        glEnd();

        glColor3f(0.95, 0.95, 0.95);
        glBegin(GL_LINE_LOOP);
            glVertex2f(4.5, 6.0);
            glVertex2f(5.38, 6.0);
            glEnd();


        glColor3f(0.0f, 0.2f, 0.4f); // Blue
        glBegin(GL_QUADS); // Fourth Floor
            glVertex2f(5.38 + shiftX_T1, 5.5);
            glVertex2f(8.5 + shiftX_T1, 5.5);
            glVertex2f(8.5 + shiftX_T1, 5.0);
            glVertex2f(5.38 + shiftX_T1, 5.0);
        glEnd();
        glColor3f(1.0, 1.0, 1.0);
        glBegin(GL_QUADS); // Third Floor
            glVertex2f(5.38 + shiftX_T1, 5.0);
            glVertex2f(8.5 + shiftX_T1, 5.0);
            glVertex2f(8.5 + shiftX_T1, 4.5);
            glVertex2f(5.38 + shiftX_T1, 4.5);
        glEnd();
         glColor3f(0.0f, 0.2f, 0.4f);
        glBegin(GL_QUADS); // Second Floor
            glVertex2f(5.38 + shiftX_T1, 4.5);
            glVertex2f(8.5 + shiftX_T1, 4.5);
            glVertex2f(8.5 + shiftX_T1, 4.0);
            glVertex2f(5.38 + shiftX_T1, 4.0);
        glEnd();
        glColor3f(1.0, 1.0, 1.0);
        glBegin(GL_QUADS); // First Floor
            glVertex2f(5.38 + shiftX_T1, 4.0);
            glVertex2f(8.5 + shiftX_T1, 4.0);
            glVertex2f(8.5 + shiftX_T1, 3.7 );
            glVertex2f(5.38 + shiftX_T1, 3.7 );
        glEnd();
    }
    drawText("Terminal-1", 6.5 + shiftX_T1, 5.75, GLUT_BITMAP_HELVETICA_12, 0.0f, 1.0f, 0.0f);

    // Terminal 2
    if (isDay) {
        glColor3f(0.95, 0.95, 0.95);
        glBegin(GL_QUADS); // Top Floor
            glVertex2f(5.38, 6.0);
            glVertex2f(8.5, 6.0);
            glVertex2f(8.5, 5.5);
            glVertex2f(5.38, 5.5);
        glEnd();
        glColor3f(0.0f, 0.4f, 0.8f);
        glBegin(GL_QUADS); // Fourth Floor
            glVertex2f(5.38, 5.5);
            glVertex2f(8.5, 5.5);
            glVertex2f(8.5, 5.0);
            glVertex2f(5.38, 5.0);
        glEnd();
        glColor3f(0.95, 0.95, 0.95);
        glBegin(GL_QUADS); // Third Floor
            glVertex2f(5.38, 5.0);
            glVertex2f(8.5, 5.0);
            glVertex2f(8.50, 4.5);
            glVertex2f(5.38, 4.50);
        glEnd();
        glColor3f(0.0f, 0.4f, 0.8f);
        glBegin(GL_QUADS); // Second Floor
            glVertex2f(5.38, 4.50);
            glVertex2f(8.50, 4.5);
            glVertex2f(8.50, 4.0);
            glVertex2f(5.38, 4.0);
        glEnd();
        glColor3f(0.95, 0.95, 0.95);
        glBegin(GL_QUADS); // First Floor
            glVertex2f(5.38, 4.0);
            glVertex2f(8.50, 4.0);
            glVertex2f(8.50, 3.7);
            glVertex2f(5.38, 3.7);
        glEnd();
        drawText("HAZRAT SHAHJALAL INTERNATIONAL AIRPORT , DHAKA ", 4.20f, 6.03f, GLUT_BITMAP_HELVETICA_18, 1.0f, 0.0f, 0.0f);
        drawText("Terminal-2", 6.5, 5.75, GLUT_BITMAP_HELVETICA_12, 0.0f, 1.0f, 0.0f);
    } else {
        glColor3f(1.0, 1.0, 1.0);
        glBegin(GL_QUADS); // Top Floor
            glVertex2f(5.38, 6.0);
            glVertex2f(8.5, 6.0);
            glVertex2f(8.5, 5.5);
            glVertex2f(5.38, 5.5);
        glEnd();
         glColor3f(0.0f, 0.2f, 0.4f);
        glBegin(GL_QUADS); // Fourth Floor
            glVertex2f(5.38, 5.50);
            glVertex2f(8.5, 5.5);
            glVertex2f(8.5, 5.0);
            glVertex2f(5.38, 5.00);
        glEnd();
        glColor3f(1.0, 1.0, 1.0);
        glBegin(GL_QUADS); // Third Floor
            glVertex2f(5.38, 5.0);
            glVertex2f(8.5, 5.0);
            glVertex2f(8.50, 4.5);
            glVertex2f(5.38, 4.5);
        glEnd();
         glColor3f(0.0f, 0.2f, 0.4f);
        glBegin(GL_QUADS); // Second Floor
            glVertex2f(5.38, 4.5);
            glVertex2f(8.50, 4.5);
            glVertex2f(8.50, 4.0);
            glVertex2f(5.38, 4.0);
        glEnd();
        glColor3f(1.0, 1.0, 1.0);
        glBegin(GL_QUADS); // First Floor
            glVertex2f(5.38, 4.0);
            glVertex2f(8.50, 4.0);
            glVertex2f(8.50, 3.7);
            glVertex2f(5.38, 3.7);
        glEnd();
        drawText("HAZRAT SHAHJALAL INTERNATIONAL AIRPORT , DHAKA", 4.20f, 6.03f, GLUT_BITMAP_HELVETICA_18, 1.0f, 0.2f, 0.3f);
         drawText("Terminal-2", 6.5, 5.75, GLUT_BITMAP_HELVETICA_12, 0.0f, 1.0f, 0.0f);
    }



    // Terminal 3 (Shift x by +4.0, bottom y adjusted by +0.77)
    float shiftX_T3 = 4.0f;

    if (isDay) {
        glColor3f(0.95, 0.95, 0.95);
        glBegin(GL_QUADS); // Top Floor
            glVertex2f(5.38 + shiftX_T3, 6.0);
            glVertex2f(8.5 + shiftX_T3, 6.0);
            glVertex2f(8.5 + shiftX_T3, 5.5);
            glVertex2f(5.38 + shiftX_T3, 5.50);
        glEnd();
        glColor3f(0.0f, 0.4f, 0.8f);
        glBegin(GL_QUADS); // Fourth Floor
            glVertex2f(5.38 + shiftX_T3, 5.50);
            glVertex2f(8.5 + shiftX_T3, 5.5);
            glVertex2f(8.5 + shiftX_T3, 5.0);
            glVertex2f(5.38 + shiftX_T3, 5.0);
        glEnd();

        glColor3f(0.95, 0.95, 0.95);
        glBegin(GL_LINE_LOOP);
            glVertex2f(8.5, 6.0);
            glVertex2f(9.38, 6.0);
            glEnd();

        glColor3f(0.95, 0.95, 0.95);
        glBegin(GL_QUADS); // Third Floor
            glVertex2f(5.38 + shiftX_T3, 5.0);
            glVertex2f(8.5 + shiftX_T3, 5.0);
            glVertex2f(8.50 + shiftX_T3, 4.5);
            glVertex2f(5.38 + shiftX_T3, 4.5);
        glEnd();
        glColor3f(0.0f, 0.4f, 0.8f);
        glBegin(GL_QUADS); // Second Floor
            glVertex2f(5.38 + shiftX_T3, 4.5);
            glVertex2f(8.50 + shiftX_T3, 4.5);
            glVertex2f(8.50 + shiftX_T3, 4.0);
            glVertex2f(5.38 + shiftX_T3, 4.0);
        glEnd();
        glColor3f(0.95, 0.95, 0.95);
        glBegin(GL_QUADS); // First Floor
            glVertex2f(5.38 + shiftX_T3, 4.0);
            glVertex2f(8.50 + shiftX_T3, 4.0);
            glVertex2f(8.50 + shiftX_T3, 3.7 );
            glVertex2f(5.38 + shiftX_T3, 3.7 );
        glEnd();
    } else {
        glColor3f(1.0, 1.0, 1.0);
        glBegin(GL_QUADS); // Top Floor
            glVertex2f(5.38 + shiftX_T3, 6.0);
            glVertex2f(8.5 + shiftX_T3, 6.0);
            glVertex2f(8.5 + shiftX_T3, 5.5);
            glVertex2f(5.38 + shiftX_T3, 5.5);
        glEnd();
         glColor3f(0.0f, 0.2f, 0.4f);
        glBegin(GL_QUADS); // Fourth Floor
            glVertex2f(5.38 + shiftX_T3, 5.5);
            glVertex2f(8.5 + shiftX_T3, 5.5);
            glVertex2f(8.5 + shiftX_T3, 5.0);
            glVertex2f(5.38 + shiftX_T3, 5.0);
        glEnd();

         glColor3f(0.95, 0.95, 0.95);
        glBegin(GL_LINE_LOOP);
            glVertex2f(8.5, 6.0);
            glVertex2f(9.38, 6.0);
            glEnd();

        glColor3f(1.0, 1.0, 1.0);
        glBegin(GL_QUADS); // Third Floor
            glVertex2f(5.38 + shiftX_T3, 5.0);
            glVertex2f(8.5 + shiftX_T3, 5.0);
            glVertex2f(8.5 + shiftX_T3, 4.5);
            glVertex2f(5.38 + shiftX_T3, 4.5);
        glEnd();
        glColor3f(0.0f, 0.2f, 0.4f);
        glBegin(GL_QUADS); // Second Floor
            glVertex2f(5.38 + shiftX_T3, 4.5);
            glVertex2f(8.5 + shiftX_T3, 4.5);
            glVertex2f(8.5 + shiftX_T3, 4.0);
            glVertex2f(5.38 + shiftX_T3, 4.0);
        glEnd();
        glColor3f(1.0, 1.0, 1.0);
        glBegin(GL_QUADS); // First Floor
            glVertex2f(5.38 + shiftX_T3, 4.0);
            glVertex2f(8.50 + shiftX_T3, 4.0);
            glVertex2f(8.50 + shiftX_T3, 3.7 );
            glVertex2f(5.38 + shiftX_T3, 3.7 );
        glEnd();
    }
    drawText("Terminal-3", 6.5 + shiftX_T3, 5.75, GLUT_BITMAP_HELVETICA_12, 0.0f, 1.0f, 0.0f);







    //tree with main road Drawing
    glPushMatrix();
    glTranslatef(0.0, 0.58 - 1.60, 0.0);  // Shift downy=0.58
    for (int i = 0; i < 9; i++)
    {
        if (i == 10) continue;  //skiping index

        glPushMatrix();
        glTranslatef(i * 2, 0.0, 0.0);
        glScalef(1.5f, 1.5f, 1.0f);

        // Tree box white
        if (isDay){
            glColor3ub(235,235,235);
        }
        else{
            glColor3ub(189,185,185);
        }
        glBegin(GL_POLYGON);
            glVertex2f(0.25, 1.01);
            glVertex2f(0.55, 1.01);
            glVertex2f(0.55, 0.96);
            glVertex2f(0.25, 0.96);
        glEnd();

        // Tree box green
        if (isDay){
            glColor3ub(186,233,80);    // Day green
        }
        else{
            glColor3ub(93,151,68);     // Night green (darker)
        }
        glBegin(GL_POLYGON);
            glVertex2f(0.25, 1.01);
            glVertex2f(0.55, 1.01);
            glVertex2f(0.49, 1.05);
            glVertex2f(0.30, 1.05);
        glEnd();

        // Tree Wood
        glLineWidth(5);
        if (isDay){
            glColor3ub(151,88,23);    // Day green
        }
        else{
            glColor3ub(83,55,11);     // Night green (darker)
        }
        glBegin(GL_LINE_LOOP);
            glVertex2f(0.41, 1.03);
            glVertex2f(0.41, 1.51);
        glEnd();

        // Tree Green Left
        if (isDay){
            glColor3ub(41,107,12);    // Day green
        }
        else{
            glColor3ub(20, 60, 20);     // Night green (darker)
        }
        glBegin(GL_POLYGON);
            glVertex2f(0.22, 1.53);
            glVertex2f(0.2, 1.54);
            glVertex2f(0.18, 1.54);
            glVertex2f(0.16, 1.53);
            glVertex2f(0.14, 1.53);
            glVertex2f(0.13, 1.51);
            glVertex2f(0.11, 1.50);
            glVertex2f(0.10, 1.49);
            glVertex2f(0.10, 1.47);
            glVertex2f(0.10, 1.46);
            glVertex2f(0.09, 1.45);
            glVertex2f(0.07, 1.43);
            glVertex2f(0.07, 1.40);
            glVertex2f(0.07, 1.38);
            glVertex2f(0.09, 1.36);
            glVertex2f(0.10, 1.35);
            glVertex2f(0.12, 1.34);
            glVertex2f(0.15, 1.34);
            glVertex2f(0.17, 1.34);
            glVertex2f(0.19, 1.34);
            glVertex2f(0.21, 1.35);
            glVertex2f(0.22, 1.36);
            glVertex2f(0.23, 1.35);
            glVertex2f(0.24, 1.35);
            glVertex2f(0.26, 1.34);
            glVertex2f(0.29, 1.34);
            glVertex2f(0.31, 1.34);
            glVertex2f(0.33, 1.35);
            glVertex2f(0.34, 1.36);
            glVertex2f(0.36, 1.38);
            glVertex2f(0.38, 1.40);
            glVertex2f(0.39, 1.42);
            glVertex2f(0.4, 1.45);
            glVertex2f(0.38, 1.47);
            glVertex2f(0.37, 1.48);
            glVertex2f(0.36, 1.50);
            glVertex2f(0.34, 1.51);
            glVertex2f(0.22, 1.53);
        glEnd();

        // Tree Green Middle
        if (isDay){
            glColor3ub(41,107,12);    // Day green
        }
        else{
            glColor3ub(20, 60, 20);     // Night green (darker)
        }
        glBegin(GL_POLYGON);
            glVertex2f(0.22, 1.53);
            glVertex2f(0.2, 1.54);
            glVertex2f(0.19, 1.55);
            glVertex2f(0.18, 1.58);
            glVertex2f(0.19, 1.60);
            glVertex2f(0.13, 1.51);
            glVertex2f(0.21, 1.65);
            glVertex2f(0.23, 1.66);
            glVertex2f(0.23, 1.68);
            glVertex2f(0.23, 1.70);
            glVertex2f(0.24, 1.725);
            glVertex2f(0.26, 1.74);
            glVertex2f(0.28, 1.75);
            glVertex2f(0.30, 1.75);
            glVertex2f(0.33, 1.76);
            glVertex2f(0.37, 1.76);
            glVertex2f(0.40, 1.75);
            glVertex2f(0.42, 1.75);
            glVertex2f(0.45, 1.74);
            glVertex2f(0.47, 1.72);
            glVertex2f(0.49, 1.70);
            glVertex2f(0.50, 1.68);
            glVertex2f(0.51, 1.66);
            glVertex2f(0.51, 1.64);
            glVertex2f(0.51, 1.62);
            glVertex2f(0.53, 1.62);
            glVertex2f(0.55, 1.62);
            glVertex2f(0.56, 1.61);
            glVertex2f(0.57, 1.60);
            glVertex2f(0.43, 1.51);
            glVertex2f(0.41, 1.47);
            glVertex2f(0.34, 1.51);
            glVertex2f(0.22, 1.53);
        glEnd();

        // Tree Green Right
        if (isDay){
            glColor3ub(41,107,12);    // Day green
        }
        else{
            glColor3ub(20, 60, 20);     // Night green (darker)
        }
        glBegin(GL_POLYGON);
            glVertex2f(0.56, 1.61);
            glVertex2f(0.62, 1.61);
            glVertex2f(0.66, 1.60);
            glVertex2f(0.68, 1.58);
            glVertex2f(0.70, 1.55);
            glVertex2f(0.69, 1.52);
            glVertex2f(0.72, 1.52);
            glVertex2f(0.73, 1.50);
            glVertex2f(0.74, 1.48);
            glVertex2f(0.74, 1.46);
            glVertex2f(0.74, 1.43);
            glVertex2f(0.72, 1.40);
            glVertex2f(0.70, 1.38);
            glVertex2f(0.67, 1.37);
            glVertex2f(0.64, 1.37);
            glVertex2f(0.60, 1.37);
            glVertex2f(0.58, 1.36);
            glVertex2f(0.56, 1.36);
            glVertex2f(0.51, 1.36);
            glVertex2f(0.48, 1.38);
            glVertex2f(0.45, 1.40);
            glVertex2f(0.43, 1.43);
            glVertex2f(0.41, 1.47);
            glVertex2f(0.43, 1.51);
            glVertex2f(0.56, 1.61);
        glEnd();

        glPopMatrix();
    }
    glPopMatrix();



    //tree front of Airport Drawing
    glPushMatrix();
    glTranslatef(0.0, 3.50 - 0.98, 0.0);  // Shift down so tree base aligns with y=0.58
    for (int i = 0; i < 9; i++)
    {
        if (i == 7) continue;  // Skip index 3

        glPushMatrix();                         // Save current transformation
        glTranslatef(i * 2, 0.0, 0.0);        // Translate along X axis (every 2 units)
        glScalef(-0.5f, 1.0f, 0.5f);

        // Tree box white
        if (isDay){
            glColor3ub(235,235,235);    // Day green
        }
        else{
            glColor3ub(189,185,185);     // Night green (darker)
        }
        glBegin(GL_POLYGON);
            glVertex2f(0.25, 1.01);
            glVertex2f(0.55, 1.01);
            glVertex2f(0.55, 0.96);
            glVertex2f(0.25, 0.96);
        glEnd();

        // Tree box green
        if (isDay){
            glColor3ub(186,233,80);    // Day green
        }
        else{
            glColor3ub(93,151,68);     // Night green (darker)
        }
        glBegin(GL_POLYGON);
            glVertex2f(0.25, 1.01);
            glVertex2f(0.55, 1.01);
            glVertex2f(0.49, 1.05);
            glVertex2f(0.30, 1.05);
        glEnd();

        // Tree Wood
        glLineWidth(5);
        if (isDay){
            glColor3ub(151,88,23);    // Day green
        }
        else{
            glColor3ub(83,55,11);     // Night green (darker)
        }
        glBegin(GL_LINE_LOOP);
            glVertex2f(0.41, 1.03);
            glVertex2f(0.41, 1.51);
        glEnd();

        // Tree Green Left
        if (isDay){
            glColor3ub(41,107,12);    // Day green
        }
        else{
            glColor3ub(20, 60, 20);     // Night green (darker)
        }
        glBegin(GL_POLYGON);
            glVertex2f(0.22, 1.53);
            glVertex2f(0.2, 1.54);
            glVertex2f(0.18, 1.54);
            glVertex2f(0.16, 1.53);
            glVertex2f(0.14, 1.53);
            glVertex2f(0.13, 1.51);
            glVertex2f(0.11, 1.50);
            glVertex2f(0.10, 1.49);
            glVertex2f(0.10, 1.47);
            glVertex2f(0.10, 1.46);
            glVertex2f(0.09, 1.45);
            glVertex2f(0.07, 1.43);
            glVertex2f(0.07, 1.40);
            glVertex2f(0.07, 1.38);
            glVertex2f(0.09, 1.36);
            glVertex2f(0.10, 1.35);
            glVertex2f(0.12, 1.34);
            glVertex2f(0.15, 1.34);
            glVertex2f(0.17, 1.34);
            glVertex2f(0.19, 1.34);
            glVertex2f(0.21, 1.35);
            glVertex2f(0.22, 1.36);
            glVertex2f(0.23, 1.35);
            glVertex2f(0.24, 1.35);
            glVertex2f(0.26, 1.34);
            glVertex2f(0.29, 1.34);
            glVertex2f(0.31, 1.34);
            glVertex2f(0.33, 1.35);
            glVertex2f(0.34, 1.36);
            glVertex2f(0.36, 1.38);
            glVertex2f(0.38, 1.40);
            glVertex2f(0.39, 1.42);
            glVertex2f(0.4, 1.45);
            glVertex2f(0.38, 1.47);
            glVertex2f(0.37, 1.48);
            glVertex2f(0.36, 1.50);
            glVertex2f(0.34, 1.51);
            glVertex2f(0.22, 1.53);
        glEnd();

        // Tree Green Middle
        if (isDay){
            glColor3ub(41,107,12);    // Day green
        }
        else{
            glColor3ub(20, 60, 20);     // Night green (darker)
        }
        glBegin(GL_POLYGON);
            glVertex2f(0.22, 1.53);
            glVertex2f(0.2, 1.54);
            glVertex2f(0.19, 1.55);
            glVertex2f(0.18, 1.58);
            glVertex2f(0.19, 1.60);
            glVertex2f(0.13, 1.51);
            glVertex2f(0.21, 1.65);
            glVertex2f(0.23, 1.66);
            glVertex2f(0.23, 1.68);
            glVertex2f(0.23, 1.70);
            glVertex2f(0.24, 1.725);
            glVertex2f(0.26, 1.74);
            glVertex2f(0.28, 1.75);
            glVertex2f(0.30, 1.75);
            glVertex2f(0.33, 1.76);
            glVertex2f(0.37, 1.76);
            glVertex2f(0.40, 1.75);
            glVertex2f(0.42, 1.75);
            glVertex2f(0.45, 1.74);
            glVertex2f(0.47, 1.72);
            glVertex2f(0.49, 1.70);
            glVertex2f(0.50, 1.68);
            glVertex2f(0.51, 1.66);
            glVertex2f(0.51, 1.64);
            glVertex2f(0.51, 1.62);
            glVertex2f(0.53, 1.62);
            glVertex2f(0.55, 1.62);
            glVertex2f(0.56, 1.61);
            glVertex2f(0.57, 1.60);
            glVertex2f(0.43, 1.51);
            glVertex2f(0.41, 1.47);
            glVertex2f(0.34, 1.51);
            glVertex2f(0.22, 1.53);
        glEnd();

        // Tree Green Right
        if (isDay){
            glColor3ub(41,107,12);    // Day green
        }
        else{
            glColor3ub(20, 60, 20);     // Night green (darker)
        }
        glBegin(GL_POLYGON);
            glVertex2f(0.56, 1.61);
            glVertex2f(0.62, 1.61);
            glVertex2f(0.66, 1.60);
            glVertex2f(0.68, 1.58);
            glVertex2f(0.70, 1.55);
            glVertex2f(0.69, 1.52);
            glVertex2f(0.72, 1.52);
            glVertex2f(0.73, 1.50);
            glVertex2f(0.74, 1.48);
            glVertex2f(0.74, 1.46);
            glVertex2f(0.74, 1.43);
            glVertex2f(0.72, 1.40);
            glVertex2f(0.70, 1.38);
            glVertex2f(0.67, 1.37);
            glVertex2f(0.64, 1.37);
            glVertex2f(0.60, 1.37);
            glVertex2f(0.58, 1.36);
            glVertex2f(0.56, 1.36);
            glVertex2f(0.51, 1.36);
            glVertex2f(0.48, 1.38);
            glVertex2f(0.45, 1.40);
            glVertex2f(0.43, 1.43);
            glVertex2f(0.41, 1.47);
            glVertex2f(0.43, 1.51);
            glVertex2f(0.56, 1.61);
        glEnd();

        glPopMatrix();
    }
    glPopMatrix();



    //Road light

glPushMatrix();
glTranslatef(0.0f, 0.58f - 1.00f, 0.0f);  // Align base with road

for (int i = 0; i < 6; i++)
{
    glPushMatrix();
    glTranslatef(i * 2.09f, 0.0f, 0.0f);  // Position each lamp


    glLineWidth(5);
    glColor3ub(49,67,116); //Steel light line

    glBegin(GL_LINE_LOOP);
        glVertex2f(1.49,2.22);
        glVertex2f(1.49,1.02);
    glEnd();

    glColor3ub(49,67,116); // Base part
    glBegin(GL_POLYGON);
        glVertex2f(1.42, 1.00);
        glVertex2f(1.44, 1.02);
        glVertex2f(1.54, 1.02);
        glVertex2f(1.55, 1.00);
        glVertex2f(1.55, 0.98);
        glVertex2f(1.42, 0.98);
        glVertex2f(1.42, 1.00);
    glEnd();

    glLineWidth(2.5);
    glColor3ub(49,67,116); // Upper line
    glBegin(GL_LINE_LOOP);
        glVertex2f(1.49,2.22);
        glVertex2f(1.51,2.25);
        glVertex2f(1.53,2.27);
        glVertex2f(1.58,2.30);
        glVertex2f(1.59,2.31);
    glEnd();

    glColor3ub(49,67,116); // Right head
    glBegin(GL_POLYGON);
        glVertex2f(1.59, 2.32);
        glVertex2f(1.65, 2.35);
        glVertex2f(1.69, 2.36);
        glVertex2f(1.73, 2.37);
        glVertex2f(1.76, 2.36);
        glVertex2f(1.77, 2.35);
        glVertex2f(1.78, 2.34);
        glVertex2f(1.76, 2.32);
        glVertex2f(1.75, 2.32);
        glVertex2f(1.73, 2.33);
        glVertex2f(1.70, 2.32);
        glVertex2f(1.67, 2.32);
        glVertex2f(1.66, 2.31);
        glVertex2f(1.64, 2.30);
        glVertex2f(1.60, 2.30);
        glVertex2f(1.59, 2.32);
    glEnd();

    //day
    if (isDay) {
        glColor3ub(255,255,255);    // Day head white
    } else {
        glColor3ub(248,133,0);     // Night head orange
    }
    glBegin(GL_POLYGON);
        glVertex2f(1.64, 2.30);
        glVertex2f(1.66, 2.31);
        glVertex2f(1.67, 2.32);
        glVertex2f(1.70, 2.32);
        glVertex2f(1.73, 2.33);
        glVertex2f(1.75, 2.32);
        glVertex2f(1.76, 2.32);
        glVertex2f(1.72, 2.30);
        glVertex2f(1.68, 2.30);
        glVertex2f(1.64, 2.30);
    glEnd();

    glColor3ub(49,67,116); // Left head
    glBegin(GL_POLYGON);
        glVertex2f(1.37, 2.33);
        glVertex2f(1.36, 2.34);
        glVertex2f(1.32, 2.35);
        glVertex2f(1.29, 2.37);
        glVertex2f(1.27, 2.37);
        glVertex2f(1.25, 2.37);
        glVertex2f(1.22, 2.37);
        glVertex2f(1.20, 2.36);
        glVertex2f(1.19, 2.33);
        glVertex2f(1.20, 2.32);
        glVertex2f(1.23, 2.33);
        glVertex2f(1.25, 2.33);
        glVertex2f(1.26, 2.32);
        glVertex2f(1.28, 2.32);
        glVertex2f(1.31, 2.31);
        glVertex2f(1.32, 2.30);
        glVertex2f(1.37, 2.30);
        glVertex2f(1.37, 2.33);
    glEnd();


    if (isDay) {
        glColor3ub(255,255,255);    // Day head white
    } else {
        glColor3ub(248,133,0);     // Night head orange
    }
    glBegin(GL_POLYGON);
        glVertex2f(1.20, 2.32);
        glVertex2f(1.23, 2.33);
        glVertex2f(1.25, 2.33);
        glVertex2f(1.26, 2.32);
        glVertex2f(1.28, 2.32);
        glVertex2f(1.31, 2.31);
        glVertex2f(1.32, 2.30);
        glVertex2f(1.27, 2.30);
        glVertex2f(1.24, 2.31);
        glVertex2f(1.21, 2.32);
        glVertex2f(1.20, 2.32);
    glEnd();

    glLineWidth(2.5);
    glColor3ub(49,67,116);
    glBegin(GL_LINE_LOOP);
        glVertex2f(1.49,2.22);
        glVertex2f(1.46,2.25);
        glVertex2f(1.44,2.27);
        glVertex2f(1.42,2.29);
        glVertex2f(1.39,2.31);
        glVertex2f(1.37,2.32);
    glEnd();

    //glow light effect
    if (!isDay) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        glColor4f(1.0, 0.7, 0.2, 0.25);  // Soft orange glow

        // Glow under RIGHT head
        glBegin(GL_TRIANGLES);
            glVertex2f(1.70, 2.35);
            glVertex2f(1.40, 1.00);
            glVertex2f(2.00, 1.00);
        glEnd();

        // Glow under LEFT head
        glBegin(GL_TRIANGLES);
            glVertex2f(1.25, 2.32);
            glVertex2f(0.95, 1.00);
            glVertex2f(1.55, 1.00);
        glEnd();

        glDisable(GL_BLEND);
    }

    glPopMatrix();
}
glPopMatrix();



   //Road light front Airport

glPushMatrix();
glTranslatef(0.0f, 3.40f -0.50f, 0.0f);  // Align base with road

for (int i = 1; i < 6; i++)
{
    glPushMatrix();
    glTranslatef(i * 2.0f, 0.0f, 0.0f);  // Position each lamp
   glScalef(0.5f, 0.5f, 0.5f);  // Adjust Y scale

    // Translate along X axis (every 2.09 units)

    glLineWidth(5);
    glColor3ub(49,67,116); //Steel light line

    glBegin(GL_LINE_LOOP);
        glVertex2f(1.49,2.22);
        glVertex2f(1.49,1.02);
    glEnd();

    glColor3ub(49,67,116); // Base part
    glBegin(GL_POLYGON);
        glVertex2f(1.42, 1.00);
        glVertex2f(1.44, 1.02);
        glVertex2f(1.54, 1.02);
        glVertex2f(1.55, 1.00);
        glVertex2f(1.55, 0.98);
        glVertex2f(1.42, 0.98);
        glVertex2f(1.42, 1.00);
    glEnd();

    glLineWidth(2.5);
    glColor3ub(49,67,116); // Upper line
    glBegin(GL_LINE_LOOP);
        glVertex2f(1.49,2.22);
        glVertex2f(1.51,2.25);
        glVertex2f(1.53,2.27);
        glVertex2f(1.58,2.30);
        glVertex2f(1.59,2.31);
    glEnd();

    glColor3ub(49,67,116); // Right head
    glBegin(GL_POLYGON);
        glVertex2f(1.59, 2.32);
        glVertex2f(1.65, 2.35);
        glVertex2f(1.69, 2.36);
        glVertex2f(1.73, 2.37);
        glVertex2f(1.76, 2.36);
        glVertex2f(1.77, 2.35);
        glVertex2f(1.78, 2.34);
        glVertex2f(1.76, 2.32);
        glVertex2f(1.75, 2.32);
        glVertex2f(1.73, 2.33);
        glVertex2f(1.70, 2.32);
        glVertex2f(1.67, 2.32);
        glVertex2f(1.66, 2.31);
        glVertex2f(1.64, 2.30);
        glVertex2f(1.60, 2.30);
        glVertex2f(1.59, 2.32);
    glEnd();


    if (isDay) {
        glColor3ub(255,255,255);    // Day head white
    } else {
        glColor3ub(248,133,0);     // Night head orange
    }
    glBegin(GL_POLYGON);
        glVertex2f(1.64, 2.30);
        glVertex2f(1.66, 2.31);
        glVertex2f(1.67, 2.32);
        glVertex2f(1.70, 2.32);
        glVertex2f(1.73, 2.33);
        glVertex2f(1.75, 2.32);
        glVertex2f(1.76, 2.32);
        glVertex2f(1.72, 2.30);
        glVertex2f(1.68, 2.30);
        glVertex2f(1.64, 2.30);
    glEnd();

    glColor3ub(49,67,116); // Left head
    glBegin(GL_POLYGON);
        glVertex2f(1.37, 2.33);
        glVertex2f(1.36, 2.34);
        glVertex2f(1.32, 2.35);
        glVertex2f(1.29, 2.37);
        glVertex2f(1.27, 2.37);
        glVertex2f(1.25, 2.37);
        glVertex2f(1.22, 2.37);
        glVertex2f(1.20, 2.36);
        glVertex2f(1.19, 2.33);
        glVertex2f(1.20, 2.32);
        glVertex2f(1.23, 2.33);
        glVertex2f(1.25, 2.33);
        glVertex2f(1.26, 2.32);
        glVertex2f(1.28, 2.32);
        glVertex2f(1.31, 2.31);
        glVertex2f(1.32, 2.30);
        glVertex2f(1.37, 2.30);
        glVertex2f(1.37, 2.33);
    glEnd();


    if (isDay) {
        glColor3ub(255,255,255);    // Day head white
    } else {
        glColor3ub(248,133,0);     // Night head orange
    }
    glBegin(GL_POLYGON);
        glVertex2f(1.20, 2.32);
        glVertex2f(1.23, 2.33);
        glVertex2f(1.25, 2.33);
        glVertex2f(1.26, 2.32);
        glVertex2f(1.28, 2.32);
        glVertex2f(1.31, 2.31);
        glVertex2f(1.32, 2.30);
        glVertex2f(1.27, 2.30);
        glVertex2f(1.24, 2.31);
        glVertex2f(1.21, 2.32);
        glVertex2f(1.20, 2.32);
    glEnd();

    glLineWidth(2.5);
    glColor3ub(49,67,116);
    glBegin(GL_LINE_LOOP);
        glVertex2f(1.49,2.22);
        glVertex2f(1.46,2.25);
        glVertex2f(1.44,2.27);
        glVertex2f(1.42,2.29);
        glVertex2f(1.39,2.31);
        glVertex2f(1.37,2.32);
    glEnd();

    //glow light effect
    if (!isDay) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        glColor4f(1.0, 0.7, 0.2, 0.25);  // Soft orange glow

        // Glow under RIGHT head
        glBegin(GL_TRIANGLES);
            glVertex2f(1.70, 2.35);
            glVertex2f(1.40, 1.00);
            glVertex2f(2.00, 1.00);
        glEnd();

        // Glow under LEFT head
        glBegin(GL_TRIANGLES);
            glVertex2f(1.25, 2.32);
            glVertex2f(0.95, 1.00);
            glVertex2f(1.55, 1.00);
        glEnd();

        glDisable(GL_BLEND);
    }

    glPopMatrix();
}
glPopMatrix();

drawRain();

drawAirplane();

    glFlush();

}
void initLaunch() {
    glClearColor(0.0, 0.0, 0.0, 1.0); // Black background
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0.0, 14.0, 0.0, 9.0);
    glMatrixMode(GL_MODELVIEW);
}


void drawCircleLaunch(float centerX, float centerY, float radius, int segments) {

      glBegin(GL_TRIANGLE_FAN);
    glVertex2f(centerX, centerY); // Center of the circle
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * M_PI * i / segments;
        glVertex2f(centerX + radius * cos(angle), centerY + radius * sin(angle));
    }
    glEnd();
}

void drawTextLaunch(const std::string& text, float x, float y, void* font, float r, float g, float b) {
    // Launchterminal drawText()
     glColor3f(r, g, b);
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(font, c);
    }
}

void displayLaunch() {
    // Launchterminal display()
    glClear(GL_COLOR_BUFFER_BIT);

// Draw Sky
if (isDay) {
    glColor3f(0.53f, 0.81f, 0.92f); // Light blue for day
} else {
    glColor3f(0.05f, 0.05f, 0.2f); // Dark blue for night sky
}
glBegin(GL_QUADS);
    glVertex2f(0.0f, 5.10f);
    glVertex2f(14.0f, 5.06f);
    glVertex2f(14.0f, 8.97f);
    glVertex2f(0.0f, 8.95f);
glEnd();

// Draw Sun
if (isDay) {
    glColor3f(1.0f, 1.0f, 0.0f); // Yellow for sun
    drawCircle(9.0f, 7.0f, 0.5f, 30); // Sun at (9,7)
} else {
    glColor3f(0.9f, 0.9f, 0.9f); // Light gray/white for moon
    drawCircle(9.0f, 7.0f, 0.5f, 30); // Moon at same position as sun
}

// Draw Field
glColor3f(0.0f, 1.0f, 0.0f); // Green
glBegin(GL_QUADS);
    glVertex2f(0.0f, 4.27f);  // Bottom-left
    glVertex2f(14.0f, 4.54f); // Bottom-right
    glVertex2f(14.0f, 5.06f); // Top-right
    glVertex2f(0.0f, 5.12f);  // Top-left
glEnd();


// Draw Water (Blue)
glColor3f(0.0f, 0.4f, 1.0f); // Blue water
glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.0f);   // Bottom-left
    glVertex2f(14.0f, 0.0f);  // Bottom-right
    glVertex2f(14.0f, 4.54f); // Top-right
    glVertex2f(0.0f, 4.27f);  // Top-left
glEnd();


// Terminal 1


if (isDay) {
    // Top Floor (Gray: K, N edges)
    glBegin(GL_QUADS);
        glColor3f(0.5f, 0.5f, 0.5f); // Gray edge
        glVertex2f(0.60f, 5.10f); // K
        glVertex2f(0.60f, 6.64f); // L
        glColor3f(0.8f, 0.8f, 0.8f); // Gray fill
        glVertex2f(4.58f, 6.61f); // M
        glVertex2f(4.58f, 5.09f); // N
    glEnd();

    // Middle Floor (Navy Blue: O,P,Q,R)
    glColor3f(0.0f, 0.0f, 0.5f); // Navy Blue fill
    glBegin(GL_QUADS);
        glVertex2f(0.59f, 6.27f); // O
        glVertex2f(4.58f, 6.27f); // P
        glVertex2f(4.58f, 5.88f); // R
        glVertex2f(0.59f, 5.90f); // Q
    glEnd();

    // Bottom Floor (Gray: S, T edges)
    glBegin(GL_QUADS);
        glColor3f(0.5f, 0.5f, 0.5f); // Gray edge
        glVertex2f(0.59f, 5.55f); // S
        glVertex2f(4.58f, 5.54f); // T
        glColor3f(0.8f, 0.8f, 0.8f); // Gray fill
        glVertex2f(4.58f, 5.88f); // R
        glVertex2f(0.59f, 5.90f); // Q
    glEnd();

    // Bottom Floor
    glColor3f(0.0f, 0.0f, 0.5f); // Navy Blue fill
    glBegin(GL_QUADS);
        glVertex2f(0.59f, 5.55f); // S
        glVertex2f(4.58f, 5.54f); // T
        glVertex2f(4.58f, 5.09f); // N
        glVertex2f(0.59f, 5.10f); // K
    glEnd();

} else {

    // Top Floor (Off-White: K, N edges)
    glBegin(GL_QUADS);
        glColor3f(1.0f, 1.0f, 1.0f); // White edge
        glVertex2f(0.60f, 5.10f); // K
        glVertex2f(0.60f, 6.64f); // L
        glColor3f(0.95f, 0.95f, 0.95f); // Off-White fill
        glVertex2f(4.58f, 6.61f); // M
        glVertex2f(4.58f, 5.09f); // N
    glEnd();

    // Middle Floor (Sky Blue)
    glColor3f(0.5f, 0.7f, 1.0f); // Sky Blue fill
    glBegin(GL_QUADS);
        glVertex2f(0.59f, 6.27f); // O
        glVertex2f(4.58f, 6.27f); // P
        glVertex2f(4.58f, 5.88f); // R
        glVertex2f(0.59f, 5.90f); // Q
    glEnd();

    // Bottom Floor
    glBegin(GL_QUADS);
        glColor3f(1.0f, 1.0f, 1.0f); // White edge
        glVertex2f(0.59f, 5.55f); // S
        glVertex2f(4.58f, 5.54f); // T
        glColor3f(0.95f, 0.95f, 0.95f); // Off-White fill
        glVertex2f(4.58f, 5.88f); // R
        glVertex2f(0.59f, 5.90f); // Q
    glEnd();

    // Bottom Floor (Sky Blue fill)
    glColor3f(0.5f, 0.7f, 1.0f); // Sky Blue fill
    glBegin(GL_QUADS);
        glVertex2f(0.59f, 5.55f); // S
        glVertex2f(4.58f, 5.54f); // T
        glVertex2f(4.58f, 5.09f); // N
        glVertex2f(0.59f, 5.10f); // K
    glEnd();
}

// Terminal Label
drawText("Launch Terminal", 1.8f, 6.7f, GLUT_BITMAP_HELVETICA_12, 1.0f, 0.5f, 0.5f);


// Waiting Room2 (Brown)
glColor3f(0.65f, 0.16f, 0.16f); // Brown
glBegin(GL_QUADS);
    glVertex2f(5.92f, 5.44f); // U
    glVertex2f(6.29f, 5.78f); // V
    glVertex2f(8.13f, 5.79f); // W
    glVertex2f(8.60f, 5.43f); // Z
glEnd();

// Yellow color for all stands
glColor3f(1.0f, 1.0f, 0.0f); // Yellow

//  Stand 1
glBegin(GL_POLYGON);
    glVertex2f(6.09f, 5.42f);
    glVertex2f(6.09f, 4.60f);
    glVertex2f(6.25f, 4.60f);
    glVertex2f(6.25f, 5.42f);
glEnd();

// Stand 2
glBegin(GL_POLYGON);
    glVertex2f(6.80f, 5.43f);
    glVertex2f(6.80f, 4.60f);
    glVertex2f(6.95f, 4.59f);
    glVertex2f(6.95f, 5.43f);
glEnd();

//Stand 3
glBegin(GL_POLYGON);
    glVertex2f(8.12f, 5.42f);
    glVertex2f(8.12f, 4.61f);
    glVertex2f(8.28f, 4.61f);
    glVertex2f(8.28f, 5.42f);
glEnd();

// Waiting Room2 (Brown)
glColor3f(0.65f, 0.16f, 0.16f); // Brown
glBegin(GL_POLYGON);
    glVertex2f(8.60f, 5.45f);  // Z
    glVertex2f(8.89f, 5.82f);  // M1
    glVertex2f(10.92f, 5.82f); // N1
    glVertex2f(12.18f, 5.81f); // O1
    glVertex2f(12.88f, 5.81f); // P1
    glVertex2f(13.41f, 5.45f); // Q1
    glVertex2f(11.93f, 5.45f); // R1
    glVertex2f(10.52f, 5.45f); // S1
    glVertex2f(8.60f, 5.45f);  // Back to Z (closing loop)
glEnd();

// Yellow color for all stands
glColor3f(1.0f, 1.0f, 0.0f); // Yellow

//Stand 1
glBegin(GL_POLYGON);
    glVertex2f(8.98f, 5.42f); // T1
    glVertex2f(8.98f, 4.65f); // U1
    glVertex2f(9.19f, 4.65f); // V1
    glVertex2f(9.19f, 5.42f); // W1
glEnd();

// Stand 2
glBegin(GL_POLYGON);
    glVertex2f(10.37f, 5.43f); // B2
    glVertex2f(10.37f, 4.64f); // A2
    glVertex2f(10.56f, 4.64f); // Z1
    glVertex2f(10.56f, 5.43f); // S1
glEnd();

// Stand 3
glBegin(GL_POLYGON);
    glVertex2f(13.06f, 5.45f); // Q1
    glVertex2f(13.06f, 4.68f); // C2
    glVertex2f(13.25f, 4.68f); // D2
    glVertex2f(13.25f, 5.45f); // E2
glEnd();

    //Tree Trunk
    glColor3f(0.55f, 0.27f, 0.07f); // Brown
    glBegin(GL_POLYGON);
        glVertex2f(5.1f, 5.0f);  // bottom-left
        glVertex2f(5.3f, 5.0f);  // bottom-right
        glVertex2f(5.3f, 5.6f);  // top-right
        glVertex2f(5.1f, 5.6f);  // top-left
    glEnd();

    //Tree Top
    glColor3f(0.0f, 0.6f, 0.0f); // Green
    glBegin(GL_TRIANGLES);
        glVertex2f(4.8f, 5.6f);   // left
        glVertex2f(5.6f, 5.6f);   // right
        glVertex2f(5.2f, 6.4f);   // top
    glEnd();

    //Tree Trunk
    glColor3f(0.55f, 0.27f, 0.07f); // Brown
    glBegin(GL_POLYGON);
        glVertex2f(13.5f, 5.0f); // bottom-left
        glVertex2f(13.7f, 5.0f); // bottom-right
        glVertex2f(13.7f, 6.0f); // top-right
        glVertex2f(13.5f, 6.0f); // top-left
    glEnd();

    //Tree Top
    glColor3f(0.0f, 0.6f, 0.0f); // Green
    glBegin(GL_TRIANGLES);
        glVertex2f(13.2f, 6.0f);  // left
        glVertex2f(14.0f, 6.0f);  // right
        glVertex2f(13.6f, 7.0f);  // top
    glEnd();

static float launchOffsetX = 0.0f;


launchOffsetX += 0.0006f;
if (launchOffsetX > 14.0f)
    launchOffsetX = 0.0f;


//Launch1
glPushMatrix();
glTranslatef(launchOffsetX, 0.0f, 0.0f);


// Light Brown color for launch1
glColor3f(0.82f, 0.71f, 0.55f); // Light brown (similar to wheat/tan)

// --- Launch1 Shape ---
glBegin(GL_POLYGON);
    glVertex2f(6.23f, 2.85f);
    glVertex2f(6.31f, 2.61f);
    glVertex2f(6.51f, 2.47f);
    glVertex2f(6.77f, 2.30f);
    glVertex2f(7.07f, 2.16f);
    glVertex2f(7.46f, 1.99f);
    glVertex2f(7.82f, 1.89f);
    glVertex2f(8.13f, 1.81f);
    glVertex2f(8.49f, 1.73f);
    glVertex2f(8.84f, 1.73f);
    glVertex2f(9.24f, 1.75f);
    glVertex2f(9.63f, 1.84f);
    glVertex2f(9.76f, 1.86f);
    glVertex2f(9.88f, 2.00f);
    glVertex2f(9.90f, 2.11f);
    glVertex2f(9.60f, 2.00f);
    glVertex2f(9.34f, 1.94f);
    glVertex2f(9.03f, 1.90f);
    glVertex2f(8.76f, 1.89f);
    glVertex2f(8.56f, 1.88f);
    glVertex2f(8.16f, 1.95f);
    glVertex2f(7.85f, 2.02f);
    glVertex2f(7.53f, 2.11f);
    glVertex2f(7.27f, 2.21f);
    glVertex2f(7.05f, 2.29f);
    glVertex2f(6.84f, 2.39f);
    glVertex2f(6.68f, 2.51f);
    glVertex2f(6.53f, 2.60f);
    glVertex2f(6.40f, 2.71f);
    glVertex2f(6.23f, 2.85f); // Closing point
glEnd();

// Brown color for launch1
glColor3f(0.65f, 0.16f, 0.16f); // Brown

// --- Launch1 Shape ---
glBegin(GL_POLYGON);
    glVertex2f(6.31f, 2.61f);
    glVertex2f(6.57f, 2.11f);
    glVertex2f(6.80f, 2.00f);
    glVertex2f(7.18f, 1.84f);
    glVertex2f(7.66f, 1.69f);
    glVertex2f(8.11f, 1.57f);
    glVertex2f(8.58f, 1.47f);
    glVertex2f(9.04f, 1.43f);
    glVertex2f(9.37f, 1.45f);
    glVertex2f(9.54f, 1.48f);
    glVertex2f(9.65f, 1.69f);
    glVertex2f(9.76f, 1.86f);
glEnd();


glColor3f(1.0f, 1.0f, 0.8f); // Off Light Yellow

// Launch1 Section Polygon
glBegin(GL_POLYGON);
    glVertex2f(6.53f, 2.60f);
    glVertex2f(6.53f, 3.17f);
    glVertex2f(6.69f, 3.11f);
    glVertex2f(6.85f, 3.05f);
    glVertex2f(7.03f, 2.98f);
    glVertex2f(7.28f, 2.92f);
    glVertex2f(7.50f, 2.86f);
    glVertex2f(7.68f, 2.82f);
    glVertex2f(7.89f, 2.77f);
    glVertex2f(8.11f, 2.72f);
    glVertex2f(8.34f, 2.68f);
    glVertex2f(8.50f, 2.66f);
    glVertex2f(8.51f, 2.52f);
    glVertex2f(8.51f, 2.27f);
    glVertex2f(8.51f, 2.05f);
    glVertex2f(8.51f, 1.89f);
    glVertex2f(8.50f, 2.66f);
    glVertex2f(8.72f, 2.66f);
    glVertex2f(8.96f, 2.68f);
    glVertex2f(9.19f, 2.71f);
    glVertex2f(9.39f, 2.73f);
    glVertex2f(9.53f, 2.77f);
    glVertex2f(9.53f, 2.51f);
    glVertex2f(9.53f, 2.22f);
    glVertex2f(9.53f, 1.98f);
    glVertex2f(9.34f, 1.94f);
    glVertex2f(9.03f, 1.90f);
    glVertex2f(8.76f, 1.89f);
    glVertex2f(8.56f, 1.88f);
    glVertex2f(8.51f, 1.89f);
glEnd();

// Dark Navy Blue polygon
glColor3f(0.05f, 0.05f, 0.3f); // Dark Navy Blue

// First section
glBegin(GL_POLYGON);
    glVertex2f(6.68f, 2.51f);
    glVertex2f(6.68f, 2.75f);
    glVertex2f(6.83f, 2.69f);
    glVertex2f(7.05f, 2.59f);
    glVertex2f(7.05f, 2.29f);
    glVertex2f(6.84f, 2.39f);
glEnd();

// Second section
glBegin(GL_POLYGON);
    glVertex2f(7.60f, 2.10f);
    glVertex2f(7.60f, 2.41f);
    glVertex2f(7.90f, 2.33f);
    glVertex2f(7.90f, 2.01f);
    glVertex2f(7.85f, 2.02f);
glEnd();

// Third section
glBegin(GL_POLYGON);
    glVertex2f(6.69f, 3.11f);
    glVertex2f(6.69f, 2.91f);
    glVertex2f(7.05f, 2.76f);
    glVertex2f(7.05f, 2.98f);
    glVertex2f(6.85f, 3.05f);
glEnd();

// Fourth section
glBegin(GL_POLYGON);
    glVertex2f(7.59f, 2.84f);
    glVertex2f(7.59f, 2.60f);
    glVertex2f(7.93f, 2.53f);
    glVertex2f(7.93f, 2.76f);
    glVertex2f(7.68f, 2.82f);
glEnd();

// Black lines for the two sections
glColor3f(0.0f, 0.0f, 0.0f); // Black

// 1st line section (left)
glBegin(GL_LINE_STRIP);
    glVertex2f(8.51f, 2.66f);
    glVertex2f(8.51f, 2.52f);
    glVertex2f(8.51f, 2.40f);
    glVertex2f(8.51f, 2.27f);
    glVertex2f(8.51f, 2.18f);
    glVertex2f(8.51f, 2.05f);
    glVertex2f(8.51f, 1.89f);
glEnd();

//2nd line section (right)
glBegin(GL_LINE_STRIP);
    glVertex2f(9.53f, 2.77f);
    glVertex2f(9.53f, 2.51f);
    glVertex2f(9.53f, 2.43f);
    glVertex2f(9.53f, 2.25f);
    glVertex2f(9.53f, 2.22f);
    glVertex2f(9.53f, 1.98f);
glEnd();

// Gray polygon
glColor3f(0.6f, 0.6f, 0.6f); // Gray color

glBegin(GL_POLYGON);
    glVertex2f(8.51f, 2.40f);
    glVertex2f(8.73f, 2.38f);
    glVertex2f(8.95f, 2.39f);
    glVertex2f(9.22f, 2.40f);
    glVertex2f(9.42f, 2.42f);
    glVertex2f(9.53f, 2.43f);
    glVertex2f(9.53f, 2.25f);
    glVertex2f(9.42f, 2.23f);
    glVertex2f(9.25f, 2.21f);
    glVertex2f(8.99f, 2.18f);
    glVertex2f(8.74f, 2.17f);
    glVertex2f(8.51f, 2.18f);
    glVertex2f(8.51f, 2.27f);
    glVertex2f(8.51f, 2.40f); // Closing the loop
glEnd();

// Brown polygon
glColor3f(0.65f, 0.16f, 0.16f); // Brown color

glBegin(GL_POLYGON);
    glVertex2f(6.53f, 3.17f);
    glVertex2f(7.06f, 3.37f);
    glVertex2f(7.45f, 3.30f);
    glVertex2f(7.87f, 3.22f);
    glVertex2f(8.34f, 3.13f);
    glVertex2f(8.86f, 3.01f);
    glVertex2f(9.29f, 2.87f);
    glVertex2f(9.53f, 2.77f);
    glVertex2f(9.39f, 2.73f);
    glVertex2f(9.19f, 2.71f);
    glVertex2f(8.96f, 2.68f);
    glVertex2f(8.72f, 2.66f);
    glVertex2f(8.50f, 2.66f);
    glVertex2f(8.38f, 2.68f);
    glVertex2f(8.34f, 2.68f);
    glVertex2f(8.11f, 2.72f);
    glVertex2f(8.03f, 2.74f);
    glVertex2f(7.93f, 2.76f);
    glVertex2f(7.89f, 2.77f);
    glVertex2f(7.68f, 2.82f);
    glVertex2f(7.59f, 2.84f);
    glVertex2f(7.50f, 2.86f);
    glVertex2f(7.28f, 2.92f);
    glVertex2f(7.15f, 2.96f);
    glVertex2f(7.05f, 2.98f);
    glVertex2f(7.03f, 2.98f);
    glVertex2f(6.85f, 3.04f);
    glVertex2f(6.69f, 3.11f);
    glVertex2f(6.53f, 3.17f); // Closing the polygon
glEnd();
glPopMatrix();

//Launch2
glPushMatrix();
glTranslatef(launchOffsetX, 0.0f, 0.0f); // Same shared offset

// ---------------- Light Brown Base ----------------
// Light Brown color for launch1
glColor3f(0.82f, 0.71f, 0.55f); // Light brown (similar to wheat/tan)

// --- Launch1 Shape with your points ---
glBegin(GL_POLYGON);
    glVertex2f(10.54f, 4.37f);
    glVertex2f(10.84f, 4.23f);
    glVertex2f(11.14f, 4.14f);
    glVertex2f(11.53f, 4.06f);
    glVertex2f(11.86f, 4.00f);
    glVertex2f(12.23f, 3.95f);
    glVertex2f(12.67f, 3.95f);
    glVertex2f(13.06f, 3.98f);
    glVertex2f(13.48f, 4.08f);
    glVertex2f(13.76f, 4.14f);
    glVertex2f(13.70f, 4.00f);
    glVertex2f(13.49f, 3.94f);
    glVertex2f(13.24f, 3.89f);
    glVertex2f(13.00f, 3.85f);
    glVertex2f(12.73f, 3.83f);
    glVertex2f(12.51f, 3.83f);
    glVertex2f(12.28f, 3.84f);
    glVertex2f(12.06f, 3.87f);
    glVertex2f(11.80f, 3.90f);
    glVertex2f(11.54f, 3.94f);
    glVertex2f(11.30f, 4.00f);
    glVertex2f(11.04f, 4.07f);
    glVertex2f(10.86f, 4.13f);
    glVertex2f(10.72f, 4.19f);
    glVertex2f(10.60f, 4.25f);
    glVertex2f(10.54f, 4.37f); // Closing point
glEnd();
// Brown color for launch2
glColor3f(0.65f, 0.16f, 0.16f); // Brown

// --- Launch2 Shape with your points ---
glBegin(GL_POLYGON);
    glVertex2f(13.70f, 4.00f);
    glVertex2f(13.49f, 3.94f);
    glVertex2f(13.24f, 3.89f);
    glVertex2f(13.00f, 3.85f);
    glVertex2f(12.73f, 3.83f);
    glVertex2f(12.51f, 3.83f);
    glVertex2f(12.28f, 3.84f);
    glVertex2f(12.06f, 3.87f);
    glVertex2f(11.80f, 3.90f);
    glVertex2f(11.54f, 3.94f);
    glVertex2f(11.30f, 4.00f);
    glVertex2f(11.04f, 4.07f);
    glVertex2f(10.86f, 4.13f);
    glVertex2f(10.72f, 4.19f);
    glVertex2f(10.60f, 4.25f);
    glVertex2f(10.71f, 4.06f);
    glVertex2f(10.80f, 3.90f);
    glVertex2f(11.00f, 3.83f);
    glVertex2f(11.28f, 3.75f);
    glVertex2f(11.60f, 3.70f);
    glVertex2f(11.91f, 3.64f);
    glVertex2f(12.23f, 3.61f);
    glVertex2f(12.63f, 3.59f);
    glVertex2f(13.02f, 3.59f);
    glVertex2f(13.46f, 3.61f);
    glVertex2f(13.70f, 4.00f); // Closing point
glEnd();

// Off Light Yellow color for structure
glColor3f(1.0f, 1.0f, 0.8f); // Off Light Yellow

// --- Launch2 Section Polygon with your points ---
glBegin(GL_POLYGON);
    glVertex2f(13.32f, 4.04f);
    glVertex2f(13.06f, 3.98f);
    glVertex2f(12.67f, 3.95f);
    glVertex2f(12.23f, 3.95f);
    glVertex2f(11.86f, 4.00f);
    glVertex2f(11.53f, 4.06f);
    glVertex2f(11.14f, 4.14f);
    glVertex2f(10.97f, 4.19f);
    glVertex2f(10.98f, 4.64f);
    glVertex2f(10.98f, 4.93f);
    glVertex2f(11.23f, 4.88f);
    glVertex2f(11.54f, 4.84f);
    glVertex2f(11.85f, 4.81f);
    glVertex2f(12.13f, 4.79f);
    glVertex2f(12.42f, 4.78f);
    glVertex2f(12.67f, 4.81f);
    glVertex2f(12.86f, 4.82f);
    glVertex2f(12.95f, 4.90f);
    glVertex2f(12.95f, 4.70f);
    glVertex2f(12.95f, 4.56f);
    glVertex2f(13.10f, 4.50f);
    glVertex2f(13.32f, 4.42f);
    glVertex2f(13.32f, 4.04f); // Closing point
glEnd();

// Dark Navy Blue windows
glColor3f(0.05f, 0.05f, 0.3f); // Dark Navy Blue

// --- Window 1 ---
glBegin(GL_POLYGON);
    glVertex2f(11.08f, 4.16f);
    glVertex2f(11.07f, 4.46f);
    glVertex2f(11.24f, 4.43f);
    glVertex2f(11.25f, 4.12f);
    glVertex2f(11.14f, 4.14f);
    glVertex2f(11.08f, 4.16f);
glEnd();

// --- Window 2 ---
glBegin(GL_POLYGON);
    glVertex2f(11.60f, 4.05f);
    glVertex2f(11.60f, 4.32f);
    glVertex2f(11.79f, 4.27f);
    glVertex2f(11.79f, 4.01f);
    glVertex2f(11.60f, 4.05f);
glEnd();

// --- Window 3 ---
glBegin(GL_POLYGON);
    glVertex2f(12.17f, 3.97f);
    glVertex2f(12.18f, 4.24f);
    glVertex2f(12.36f, 4.24f);
    glVertex2f(12.36f, 3.95f);
    glVertex2f(12.23f, 3.95f);
    glVertex2f(12.17f, 3.97f);
glEnd();

// --- Window 4 ---
glBegin(GL_POLYGON);
    glVertex2f(12.80f, 3.96f);
    glVertex2f(12.80f, 4.20f);
    glVertex2f(12.97f, 4.21f);
    glVertex2f(12.97f, 3.97f);
    glVertex2f(12.80f, 3.96f);
glEnd();

// --- Window 5 ---
glBegin(GL_POLYGON);
    glVertex2f(13.24f, 4.02f);
    glVertex2f(13.23f, 4.24f);
    glVertex2f(13.32f, 4.26f);
    glVertex2f(13.32f, 4.04f);
    glVertex2f(13.24f, 4.02f);
glEnd();

// --- Window 6 ---
glBegin(GL_POLYGON);
    glVertex2f(11.06f, 4.61f);
    glVertex2f(11.07f, 4.79f);
    glVertex2f(11.19f, 4.78f);
    glVertex2f(11.19f, 4.62f);
    glVertex2f(11.06f, 4.61f);
glEnd();

// --- Window 7 ---
glBegin(GL_POLYGON);
    glVertex2f(11.45f, 4.74f);
    glVertex2f(11.45f, 4.56f);
    glVertex2f(11.60f, 4.55f);
    glVertex2f(11.61f, 4.73f);
    glVertex2f(11.45f, 4.74f);
glEnd();

// --- Window 8 ---
glBegin(GL_POLYGON);
    glVertex2f(11.93f, 4.72f);
    glVertex2f(11.93f, 4.52f);
    glVertex2f(12.13f, 4.52f);
    glVertex2f(12.13f, 4.72f);
    glVertex2f(11.93f, 4.72f);
glEnd();

// --- Window 9 ---
glBegin(GL_POLYGON);
    glVertex2f(12.49f, 4.70f);
    glVertex2f(12.49f, 4.49f);
    glVertex2f(12.72f, 4.49f);
    glVertex2f(12.71f, 4.70f);
    glVertex2f(12.49f, 4.70f);
glEnd();

// Brown color for launch2
glColor3f(0.65f, 0.16f, 0.16f); // Brown

// --- Launch2 Shape (Second Part with your points) ---
glBegin(GL_POLYGON);
    glVertex2f(10.98f, 4.93f);
    glVertex2f(11.23f, 4.88f);
    glVertex2f(11.54f, 4.84f);
    glVertex2f(11.85f, 4.81f);
    glVertex2f(12.13f, 4.79f);
    glVertex2f(12.42f, 4.78f);
    glVertex2f(12.67f, 4.81f);
    glVertex2f(12.86f, 4.82f);
    glVertex2f(12.95f, 4.90f);
    glVertex2f(12.50f, 4.96f);
    glVertex2f(12.02f, 5.00f);
    glVertex2f(11.62f, 5.02f);
    glVertex2f(11.29f, 5.04f);
    glVertex2f(11.04f, 5.05f);
    glVertex2f(10.98f, 4.93f); // Closing point
glEnd();

// ... (other parts of Launch2: Brown, Yellow, Windows, etc.)

glPopMatrix();



glutPostRedisplay(); // Refresh display

/**.......................................Cloud1..........................................**/

// Move Cloud1 horizontally using a static offset variable
static float cloud1OffsetX = 0.0f;

cloud1OffsetX += 0.0005f;  // Reduced speed
if (cloud1OffsetX > 14.0f) // Reset when it moves off-screen
    cloud1OffsetX = 0.0f;

glPushMatrix();
glTranslatef(cloud1OffsetX, 0.0f, 0.0f); // Horizontal movement

// Cloud1 Drawing - White
glColor3ub(255, 255, 255);

glBegin(GL_POLYGON);
    glVertex2f(13.14f, 8.14f);
    glVertex2f(12.31f, 8.13f);
    glVertex2f(11.53f, 8.14f);
    glVertex2f(11.50f, 8.20f);
    glVertex2f(11.52f, 8.26f);
    glVertex2f(11.58f, 8.29f);
    glVertex2f(11.64f, 8.29f);
    glVertex2f(11.69f, 8.26f);
    glVertex2f(11.71f, 8.36f);
    glVertex2f(11.75f, 8.41f);
    glVertex2f(11.81f, 8.46f);
    glVertex2f(11.88f, 8.49f);
    glVertex2f(11.96f, 8.50f);
    glVertex2f(12.03f, 8.48f);
    glVertex2f(12.09f, 8.46f);
    glVertex2f(12.09f, 8.52f);
    glVertex2f(12.14f, 8.59f);
    glVertex2f(12.19f, 8.65f);
    glVertex2f(12.26f, 8.70f);
    glVertex2f(12.33f, 8.73f);
    glVertex2f(12.40f, 8.73f);
    glVertex2f(12.48f, 8.72f);
    glVertex2f(12.55f, 8.69f);
    glVertex2f(12.62f, 8.66f);
    glVertex2f(12.66f, 8.61f);
    glVertex2f(12.69f, 8.55f);
    glVertex2f(12.71f, 8.45f);
    glVertex2f(12.76f, 8.47f);
    glVertex2f(12.84f, 8.47f);
    glVertex2f(12.91f, 8.44f);
    glVertex2f(12.94f, 8.38f);
    glVertex2f(13.01f, 8.38f);
    glVertex2f(13.02f, 8.29f);
    glVertex2f(13.09f, 8.27f);
    glVertex2f(13.14f, 8.24f);
    glVertex2f(13.20f, 8.20f);
    glVertex2f(13.14f, 8.14f); // Closing the cloud
glEnd();

glPopMatrix();

/**.......................................Cloud2..........................................**/

// Move Cloud2 horizontally using a separate static offset variable
static float cloud2OffsetX = 0.0f;

cloud2OffsetX += 0.0006f; // Reduced speed
if (cloud2OffsetX > 14.0f) // Reset when it moves off screen
    cloud2OffsetX = 0.0f;

glPushMatrix();
glTranslatef(cloud2OffsetX, 0.0f, 0.0f); // Horizontal movement

// Cloud2 Drawing - Light White
glColor3f(0.95f, 0.95f, 0.95f);

glBegin(GL_POLYGON);
    glVertex2f(1.17f, 8.16f);
    glVertex2f(2.56f, 8.14f);
    glVertex2f(2.60f, 8.24f);
    glVertex2f(2.56f, 8.34f);
    glVertex2f(2.45f, 8.38f);
    glVertex2f(2.36f, 8.31f);
    glVertex2f(2.32f, 8.41f);
    glVertex2f(2.22f, 8.48f);
    glVertex2f(2.08f, 8.44f);
    glVertex2f(2.09f, 8.55f);
    glVertex2f(2.02f, 8.64f);
    glVertex2f(1.89f, 8.73f);
    glVertex2f(1.73f, 8.73f);
    glVertex2f(1.60f, 8.70f);
    glVertex2f(1.52f, 8.60f);
    glVertex2f(1.50f, 8.50f);
    glVertex2f(1.51f, 8.41f);
    glVertex2f(1.40f, 8.48f);
    glVertex2f(1.30f, 8.48f);
    glVertex2f(1.23f, 8.45f);
    glVertex2f(1.16f, 8.37f);
    glVertex2f(1.15f, 8.29f);
    glVertex2f(1.17f, 8.16f); // Close the cloud
glEnd();

glPopMatrix();

glutPostRedisplay(); // Refresh display


// Grass patch - Dark Green
glColor3f(0.0f, 0.5f, 0.0f); // Dark green color for grass

glBegin(GL_POLYGON);
    glVertex2f(0.01f, 4.27f);
    glVertex2f(0.0f, 4.80f);
    glVertex2f(0.08f, 4.87f);
    glVertex2f(0.16f, 4.88f);
    glVertex2f(0.24f, 4.84f);
    glVertex2f(0.30f, 4.92f);
    glVertex2f(0.38f, 4.96f);
    glVertex2f(0.50f, 4.95f);
    glVertex2f(0.56f, 4.90f);
    glVertex2f(0.62f, 4.84f);
    glVertex2f(0.70f, 4.88f);
    glVertex2f(0.78f, 4.89f);
    glVertex2f(0.87f, 4.86f);
    glVertex2f(0.93f, 4.80f);
    glVertex2f(0.96f, 4.72f);
    glVertex2f(0.95f, 4.67f);
    glVertex2f(1.01f, 4.68f);
    glVertex2f(1.07f, 4.67f);
    glVertex2f(1.15f, 4.62f);
    glVertex2f(1.20f, 4.52f);
    glVertex2f(1.20f, 4.40f);
    glVertex2f(1.20f, 4.29f);
    glVertex2f(0.01f, 4.27f); // Close the grass patch
glEnd();

// Another Grass patch - Dark Green
glColor3f(0.0f, 0.5f, 0.0f); // Dark green color

glBegin(GL_POLYGON);
    glVertex2f(1.20f, 4.29f);
    glVertex2f(1.20f, 4.40f);
    glVertex2f(1.20f, 4.52f);
    glVertex2f(1.15f, 4.62f);
    glVertex2f(1.20f, 4.74f);
    glVertex2f(1.30f, 4.81f);
    glVertex2f(1.43f, 4.83f);
    glVertex2f(1.50f, 4.80f);
    glVertex2f(1.50f, 4.90f);
    glVertex2f(1.65f, 4.94f);
    glVertex2f(1.76f, 4.93f);
    glVertex2f(1.84f, 4.88f);
    glVertex2f(1.87f, 4.80f);
    glVertex2f(1.94f, 4.86f);
    glVertex2f(2.02f, 4.87f);
    glVertex2f(2.10f, 4.84f);
    glVertex2f(2.16f, 4.78f);
    glVertex2f(2.17f, 4.70f);
    glVertex2f(2.24f, 4.70f);
    glVertex2f(2.32f, 4.67f);
    glVertex2f(2.35f, 4.61f);
    glVertex2f(2.38f, 4.51f);
    glVertex2f(2.38f, 4.39f);
    glVertex2f(2.38f, 4.31f);
    glVertex2f(1.20f, 4.29f);
glEnd();

    // ---- Stem ----
    glColor3f(0.0f, 0.5f, 0.0f); // Dark green
    glBegin(GL_POLYGON);
        glVertex2f(0.48f, 4.80f);
        glVertex2f(0.52f, 4.80f);
        glVertex2f(0.52f, 5.40f); // taller stem
        glVertex2f(0.48f, 5.40f);
    glEnd();

    // ---- Flower Petals (Pink) ----
    glColor3f(1.0f, 0.4f, 0.7f); // Pink petals

    // Petal 1
    glBegin(GL_POLYGON);
        glVertex2f(0.50f, 5.40f);
        glVertex2f(0.42f, 5.55f);
        glVertex2f(0.46f, 5.68f);
        glVertex2f(0.54f, 5.68f);
        glVertex2f(0.58f, 5.55f);
    glEnd();

    // Petal 2
    glBegin(GL_POLYGON);
        glVertex2f(0.50f, 5.40f);
        glVertex2f(0.40f, 5.44f);
        glVertex2f(0.38f, 5.60f);
        glVertex2f(0.46f, 5.62f);
    glEnd();

    // Petal 3
    glBegin(GL_POLYGON);
        glVertex2f(0.50f, 5.40f);
        glVertex2f(0.60f, 5.44f);
        glVertex2f(0.62f, 5.60f);
        glVertex2f(0.54f, 5.62f);
    glEnd();


    // ---- Flower Center (Yellow) ----
    glColor3f(1.0f, 1.0f, 0.0f); // Yellow
    glBegin(GL_POLYGON);
        glVertex2f(0.48f, 5.45f);
        glVertex2f(0.52f, 5.45f);
        glVertex2f(0.52f, 5.50f);
        glVertex2f(0.48f, 5.50f);
    glEnd();

        // ---- Stem ----
    glColor3f(0.0f, 0.5f, 0.0f); // Dark green
    glBegin(GL_POLYGON);
        glVertex2f(1.19f, 4.60f);
        glVertex2f(1.21f, 4.60f);
        glVertex2f(1.21f, 5.30f); // taller stem
        glVertex2f(1.19f, 5.30f);
    glEnd();

    // ---- Flower Petal 1 (Top) ----
    glColor3f(1.0f, 0.4f, 0.7f); // Pink
    glBegin(GL_POLYGON);
        glVertex2f(1.20f, 5.30f);
        glVertex2f(1.14f, 5.45f);
        glVertex2f(1.16f, 5.58f);
        glVertex2f(1.24f, 5.58f);
        glVertex2f(1.26f, 5.45f);
    glEnd();

    // ---- Flower Petal 2 (Left) ----
    glBegin(GL_POLYGON);
        glVertex2f(1.20f, 5.30f);
        glVertex2f(1.13f, 5.34f);
        glVertex2f(1.11f, 5.50f);
        glVertex2f(1.17f, 5.52f);
    glEnd();

    // ---- Flower Petal 3 (Right) ----
    glBegin(GL_POLYGON);
        glVertex2f(1.20f, 5.30f);
        glVertex2f(1.27f, 5.34f);
        glVertex2f(1.29f, 5.50f);
        glVertex2f(1.23f, 5.52f);
    glEnd();

    // ---- Flower Center ----
    glColor3f(1.0f, 1.0f, 0.0f); // Yellow
    glBegin(GL_POLYGON);
        glVertex2f(1.18f, 5.35f);
        glVertex2f(1.22f, 5.35f);
        glVertex2f(1.22f, 5.40f);
        glVertex2f(1.18f, 5.40f);
    glEnd();

    glFlush(); // Render the scene
}


// ===== Trainstation Functions =====
void initTrain() {
    // ---- Paste your Trainstation init() code here ----
        glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 14.0, 0.0, 9.0);
    glClearColor(0.8f,0.8f,0.8f,1.0f);
}

void drawWheel(float cx,float cy,float radius,int spokes) {
    // ---- Paste your Trainstation drawWheel() code here ----
    glPushMatrix();
    glTranslatef(cx, cy, 0.0f);
    glRotatef(wheelAngle, 0.0f, 0.0f, 1.0f);

    // circle
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(0.0f,0.0f);
        for(int i=0;i<=100;i++){
            float theta=2.0f*3.1415926f*i/100;
            glVertex2f(radius*cosf(theta), radius*sinf(theta));
        }
    glEnd();

    // spokes
    glColor3f(0.3f,0.3f,0.3f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        for(int i=0;i<spokes;i++){
            float a=2.0f*3.1415926f*i/spokes;
            glVertex2f(0.0f,0.0f);
            glVertex2f(radius*cosf(a), radius*sinf(a));
        }
    glEnd();

    glPopMatrix();
}

void updatetrain(int value) {
    trainPos-=trainSpeed;
    if(trainPos<-8.0f) trainPos=14.0f;
    wheelAngle-= (trainSpeed/2.0f)*360.0f;
    if(wheelAngle<0.0f) wheelAngle+=360.0f;
    glutPostRedisplay();
    glutTimerFunc(50,update,0);
}

void drawSun(float cx, float cy, float radius) {
    // ---- Paste your Trainstation drawSun() code here ----
     glColor3f(1.0f, 1.0f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for(int i=0;i<=100;i++){
            float theta=2.0f*3.1415926f*i/100;
            glVertex2f(cx+radius*cosf(theta), cy+radius*sinf(theta));
        }
    glEnd();
}

void drawStationBuilding() {
    // ---- Paste your Trainstation drawStationBuilding() code here ----
    // Main station body
    glColor3f(0.9f,0.8f,0.7f);
    glBegin(GL_QUADS);
        glVertex2f(1.0f,4.0f);
        glVertex2f(7.0f,4.0f);
        glVertex2f(7.0f,8.0f);
        glVertex2f(1.0f,8.0f);
    glEnd();

    // Station roof
    glColor3f(0.8f,0.2f,0.1f);
    glBegin(GL_QUADS);
        glVertex2f(0.5f,8.0f);
        glVertex2f(7.5f,8.0f);
        glVertex2f(7.0f,8.8f);
        glVertex2f(1.0f,8.8f);
    glEnd();

    // Main entrance
    glColor3f(0.5f,0.3f,0.2f);
    glBegin(GL_QUADS);
        glVertex2f(3.0f,4.0f);
        glVertex2f(5.0f,4.0f);
        glVertex2f(5.0f,6.5f);
        glVertex2f(3.0f,6.5f);
    glEnd();

    // Windows - left side
    glColor3f(0.2f,0.5f,0.9f);
    glBegin(GL_QUADS);
        glVertex2f(1.5f,5.5f);
        glVertex2f(2.5f,5.5f);
        glVertex2f(2.5f,7.0f);
        glVertex2f(1.5f,7.0f);
    glEnd();

    // Windows - right side
    glBegin(GL_QUADS);
        glVertex2f(5.5f,5.5f);
        glVertex2f(6.5f,5.5f);
        glVertex2f(6.5f,7.0f);
        glVertex2f(5.5f,7.0f);
    glEnd();

    // Station signboard
    glColor3f(0.3f,0.6f,0.9f);
    glBegin(GL_QUADS);
        glVertex2f(3.2f,8.8f);
        glVertex2f(4.8f,8.8f);
        glVertex2f(4.8f,9.2f);
        glVertex2f(3.2f,9.2f);
    glEnd();


}

void drawPlatformSignboard() {
    // ---- Paste your Trainstation drawPlatformSignboard() code here ----
     // Signboard pole
    glColor3f(0.5f,0.5f,0.5f);
    glBegin(GL_QUADS);
        glVertex2f(10.5f,4.0f);
        glVertex2f(10.7f,4.0f);
        glVertex2f(10.7f,6.0f);
        glVertex2f(10.5f,6.0f);
    glEnd();

    // Signboard
    glColor3f(0.9f,0.1f,0.1f);
    glBegin(GL_QUADS);
        glVertex2f(10.0f,6.0f);
        glVertex2f(11.2f,6.0f);
        glVertex2f(11.2f,6.8f);
        glVertex2f(10.0f,6.8f);
    glEnd();

    // Text on signboard
    glColor3f(1.0f,1.0f,1.0f);
    glRasterPos2f(10.2f, 6.4f);
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, 'K');
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, 'A');
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, 'M');
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, 'L');
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, 'A');
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, 'P');
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, 'U');
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, 'R');

}

void drawRailLine() {
    // ---- Paste your Trainstation drawRailLine() code here ----
     // Main rail track
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f,1.0f);
        glVertex2f(14.0f,1.0f);
        glVertex2f(14.0f,1.5f);
        glVertex2f(0.0f,1.5f);
    glEnd();
    //lower rail track
    glBegin(GL_QUADS);
        glVertex2f(0.0f,0.0f);
        glVertex2f(14.0f,0.0f);
        glVertex2f(14.0f,0.5f);
        glVertex2f(0.0f,0.5f);
    glEnd();

    // Railway sleepers
    glColor3f(0.7f,0.7f,0.7f);

    glBegin(GL_QUADS);
        glVertex2f(0.0f,1.0f);
        glVertex2f(0.2f,1.0f);
        glVertex2f(0.2f,1.5f);
        glVertex2f(0.0f,1.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(1.0f,1.0f);
        glVertex2f(1.2f,1.0f);
        glVertex2f(1.2f,1.5f);
        glVertex2f(1.0f,1.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(2.0f,1.0f);
        glVertex2f(2.2f,1.0f);
        glVertex2f(2.2f,1.5f);
        glVertex2f(2.0f,1.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(3.0f,1.0f);
        glVertex2f(3.2f,1.0f);
        glVertex2f(3.2f,1.5f);
        glVertex2f(3.0f,1.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(4.0f,1.0f);
        glVertex2f(4.2f,1.0f);
        glVertex2f(4.2f,1.5f);
        glVertex2f(4.0f,1.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(5.0f,1.0f);
        glVertex2f(5.2f,1.0f);
        glVertex2f(5.2f,1.5f);
        glVertex2f(5.0f,1.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(6.0f,1.0f);
        glVertex2f(6.2f,1.0f);
        glVertex2f(6.2f,1.5f);
        glVertex2f(6.0f,1.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(7.0f,1.0f);
        glVertex2f(7.2f,1.0f);
        glVertex2f(7.2f,1.5f);
        glVertex2f(7.0f,1.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(8.0f,1.0f);
        glVertex2f(8.2f,1.0f);
        glVertex2f(8.2f,1.5f);
        glVertex2f(8.0f,1.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(9.0f,1.0f);
        glVertex2f(9.2f,1.0f);
        glVertex2f(9.2f,1.5f);
        glVertex2f(9.0f,1.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(10.0f,1.0f);
        glVertex2f(10.2f,1.0f);
        glVertex2f(10.2f,1.5f);
        glVertex2f(10.0f,1.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(11.0f,1.0f);
        glVertex2f(11.2f,1.0f);
        glVertex2f(11.2f,1.5f);
        glVertex2f(11.0f,1.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(12.0f,1.0f);
        glVertex2f(12.2f,1.0f);
        glVertex2f(12.2f,1.5f);
        glVertex2f(12.0f,1.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(13.0f,1.0f);
        glVertex2f(13.2f,1.0f);
        glVertex2f(13.2f,1.5f);
        glVertex2f(13.0f,1.5f);
    glEnd();

   // Railway sleepers - Lower track
    glBegin(GL_QUADS);
        glVertex2f(0.0f,0.0f);
        glVertex2f(0.2f,0.0f);
        glVertex2f(0.2f,0.5f);
        glVertex2f(0.0f,0.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(1.0f,0.0f);
        glVertex2f(1.2f,0.0f);
        glVertex2f(1.2f,0.5f);
        glVertex2f(1.0f,0.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(2.0f,0.0f);
        glVertex2f(2.2f,0.0f);
        glVertex2f(2.2f,0.5f);
        glVertex2f(2.0f,0.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(3.0f,0.0f);
        glVertex2f(3.2f,0.0f);
        glVertex2f(3.2f,0.5f);
        glVertex2f(3.0f,0.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(4.0f,0.0f);
        glVertex2f(4.2f,0.0f);
        glVertex2f(4.2f,0.5f);
        glVertex2f(4.0f,0.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(5.0f,0.0f);
        glVertex2f(5.2f,0.0f);
        glVertex2f(5.2f,0.5f);
        glVertex2f(5.0f,0.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(6.0f,0.0f);
        glVertex2f(6.2f,0.0f);
        glVertex2f(6.2f,0.5f);
        glVertex2f(6.0f,0.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(7.0f,0.0f);
        glVertex2f(7.2f,0.0f);
        glVertex2f(7.2f,0.5f);
        glVertex2f(7.0f,0.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(8.0f,0.0f);
        glVertex2f(8.2f,0.0f);
        glVertex2f(8.2f,0.5f);
        glVertex2f(8.0f,0.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(9.0f,0.0f);
        glVertex2f(9.2f,0.0f);
        glVertex2f(9.2f,0.5f);
        glVertex2f(9.0f,0.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(10.0f,0.0f);
        glVertex2f(10.2f,0.0f);
        glVertex2f(10.2f,0.5f);
        glVertex2f(10.0f,0.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(11.0f,0.0f);
        glVertex2f(11.2f,0.0f);
        glVertex2f(11.2f,0.5f);
        glVertex2f(11.0f,0.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(12.0f,0.0f);
        glVertex2f(12.2f,0.0f);
        glVertex2f(12.2f,0.5f);
        glVertex2f(12.0f,0.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(13.0f,0.0f);
        glVertex2f(13.2f,0.0f);
        glVertex2f(13.2f,0.5f);
        glVertex2f(13.0f,0.5f);
    glEnd();


}

void displayTrain() {
    // ---- Paste your Trainstation display() code here ----
        glClear(GL_COLOR_BUFFER_BIT);

    // ================= Sky =================
    glColor3f(0.6f,0.8f,1.0f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f,9.0f);
        glVertex2f(14.0f,9.0f);
        glVertex2f(14.0f,4.0f);
        glVertex2f(0.0f,4.0f);
    glEnd();

    // ================= Sun =================
    drawSun(12.0f, 7.5f, 0.8f);

    // ================= Platform =================
    glColor3f(0.0f,0.5f,1.0f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f,4.0f);
        glVertex2f(14.0f,4.0f);
        glVertex2f(14.0f,3.1f);
        glVertex2f(0.0f,3.1f);
    glEnd();

    // Platform steps
    glColor3f(0.0f,0.4f,0.8f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f,3.1f);
        glVertex2f(14.0f,3.1f);
        glVertex2f(14.0f,2.8f);
        glVertex2f(0.0f,2.8f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(0.0f,2.8f);
        glVertex2f(14.0f,2.8f);
        glVertex2f(14.0f,2.5f);
        glVertex2f(0.0f,2.5f);
    glEnd();

    // ================= Station Building =================
    drawStationBuilding();

    // ================= Platform Signboard =================
    drawPlatformSignboard();

    // ================= Rail Line =================
    drawRailLine();

    // ================= Train =================
    glPushMatrix();
    glTranslatef(trainPos,0.0f,0.0f);

    // ---- Box 1 ----
    glColor3f(0.0f, 0.6f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f,2.0f);
        glVertex2f(2.0f,2.0f);
        glVertex2f(2.0f,4.0f);
        glVertex2f(0.0f,4.0f);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_QUADS);
        glVertex2f(0.5f,2.7f);
        glVertex2f(1.5f,2.7f);
        glVertex2f(1.5f,3.7f);
        glVertex2f(0.5f,3.7f);
    glEnd();
    drawWheel(0.5f,1.5f,0.3f,8);
    drawWheel(1.5f,1.5f,0.3f,8);

    // ---- Box 2 ----
    glColor3f(0.0f, 0.6f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2f(2.0f,2.0f);
        glVertex2f(4.0f,2.0f);
        glVertex2f(4.0f,4.0f);
        glVertex2f(2.0f,4.0f);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_QUADS);
        glVertex2f(2.5f,2.7f);
        glVertex2f(3.5f,2.7f);
        glVertex2f(3.5f,3.7f);
        glVertex2f(2.5f,3.7f);
    glEnd();
    drawWheel(2.5f,1.5f,0.3f,8);
    drawWheel(3.5f,1.5f,0.3f,8);

    // ---- Box 3 ----
    glColor3f(0.0f, 0.6f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2f(4.0f,2.0f);
        glVertex2f(6.0f,2.0f);
        glVertex2f(6.0f,4.0f);
        glVertex2f(4.0f,4.0f);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_QUADS);
        glVertex2f(4.5f,2.7f);
        glVertex2f(5.5f,2.7f);
        glVertex2f(5.5f,3.7f);
        glVertex2f(4.5f,3.7f);
    glEnd();
    drawWheel(4.5f,1.5f,0.3f,8);
    drawWheel(5.5f,1.5f,0.3f,8);

    // ---- Box 4 ----
    glColor3f(0.0f, 0.6f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2f(6.0f,2.0f);
        glVertex2f(8.0f,2.0f);
        glVertex2f(8.0f,4.0f);
        glVertex2f(6.0f,4.0f);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_QUADS);
        glVertex2f(6.5f,2.7f);
        glVertex2f(7.5f,2.7f);
        glVertex2f(7.5f,3.7f);
        glVertex2f(6.5f,3.7f);
    glEnd();
    drawWheel(6.5f,1.5f,0.3f,8);
    drawWheel(7.5f,1.5f,0.3f,8);

    // ---- Box 5 (NEW) ----
    glColor3f(0.0f, 0.6f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2f(8.0f,2.0f);
        glVertex2f(10.0f,2.0f);
        glVertex2f(10.0f,4.0f);
        glVertex2f(8.0f,4.0f);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_QUADS);
        glVertex2f(8.5f,2.7f);
        glVertex2f(9.5f,2.7f);
        glVertex2f(9.5f,3.7f);
        glVertex2f(8.5f,3.7f);
    glEnd();
    drawWheel(8.5f,1.5f,0.3f,8);
    drawWheel(9.5f,1.5f,0.3f,8);

    glPopMatrix();

    glFlush();
}

// ===== Bus Functions =====
float random(float min, float max) {
    // ---- Paste your Bus random() code here ----
    return min + static_cast<float>(rand()) / RAND_MAX * (max - min);
}

void initBus() {
    // ---- Paste your Bus init() code here ----
    srand(static_cast<unsigned>(time(0))); // Seed random number generator
    glClearColor(0.0, 0.0, 0.0, 1.0); // Black background
    glEnable(GL_BLEND); // Enable blending for transparency
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 14.0, 0.0, 9.0); // Set orthographic projection
    glMatrixMode(GL_MODELVIEW);
}

void drawCircleBus(float centerX, float centerY, float radius, int segments) {
    // ---- Paste your Bus drawCircle() code here (renamed to avoid conflict) ----
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(centerX, centerY);
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * M_PI * i / segments;
        glVertex2f(centerX + radius * cos(angle), centerY + radius * sin(angle));
    }
    glEnd();
}

void drawTextBus(const std::string& text, float x, float y, void* font, float r, float g, float b) {
    // ---- Paste your Bus drawText() code here (renamed to avoid conflict) ----
        glColor3f(r, g, b);
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(font, c);
    }
}

void keyboardBus(unsigned char key, int x, int y) {
    // ---- Paste your Bus keyboard() code here (but integrate into main keyboard) ----
     switch (key) {
        case 'D':
        case 'd':
            isDay = true;
            glutPostRedisplay();
            break;
        case 'N':
        case 'n':
            isDay = false;
            glutPostRedisplay();
            break;
        case 'S':
        case 's':
            weather = 0; // Summer (normal)
            glutPostRedisplay();
            break;
        case 'R':
        case 'r':
            weather = 1; // Rain
            glutPostRedisplay();
            break;
        case 'W':
        case 'w':
            weather = 2; // Winter (foggy)
            glutPostRedisplay();
            break;
    }

}

void drawRainbus() {
    // ---- Paste your Bus drawRain() code here ----
    for (int i = 0; i < 150; i++) { // Increased raindrop count
        float x = random(0.0f, 14.0f); // Random x position
        float startY = fmod(rainOffsetY + random(0.0f, 9.0f), 9.0f);
        float length = random(0.3f, 0.6f); // Random raindrop length
        float endY = startY - length;
        float angle = random(-0.1f, 0.1f); // Slight angle variation
        float alpha = random(0.5f, 0.9f); // Varying transparency
        glLineWidth(random(1.0f, 2.0f)); // Varying thickness
        glColor4f(0.6f, 0.7f, 0.9f, alpha); // Blue-gray rain
        glBegin(GL_LINES);
        glVertex2f(x, startY);
        glVertex2f(x + angle, endY);
        glEnd();
        // Draw splash if raindrop hits ground (y <= 4.0)
        if (endY <= 4.0f && endY >= 3.8f) {
            glColor4f(0.6f, 0.7f, 0.9f, random(0.3f, 0.6f));
            drawCircle(x + angle, 4.0f, random(0.05f, 0.1f), 8);
        }
    }
    glLineWidth(1.0f); // Reset line width
}

void drawSnow() {
    // ---- Paste your Bus drawSnow() code here ----
    for (int i = 0; i < 80; i++) { // Increased snowflake count
        float x = random(0.0f, 14.0f) + sin(snowOffsetY + i * 0.2f) * 0.1f; // Wobble
        float y = fmod(snowOffsetY + random(0.0f, 9.0f), 9.0f);
        float radius = random(0.03f, 0.07f); // Random snowflake size
        glColor4f(1.0f, 1.0f, 1.0f, random(0.4f, 0.8f)); // Varying transparency
        drawCircle(x, y, radius, 8);
    }
}

void drawFog() {
    // ---- Paste your Bus drawFog() code here ----
    for (int layer = 0; layer < 3; layer++) { // Three fog layers
        float alpha = 0.4f - layer * 0.1f; // Denser at bottom
        float offset = fmod(fogOffsetX + layer * 0.5f, 14.0f); // Layer movement
        glColor4f(0.9f, 0.9f, 0.95f, alpha); // Blue-gray fog
        glBegin(GL_QUADS);
        glVertex2f(offset, 0.0f + layer * 2.0f);
        glVertex2f(offset + 14.0f, 0.0f + layer * 2.0f);
        glVertex2f(offset + 14.0f, 4.0f + layer * 2.0f);
        glVertex2f(offset, 4.0f + layer * 2.0f);
        glEnd();
    }
}

void applyFogDimming(float& r, float& g, float& b) {
    // ---- Paste your Bus applyFogDimming() code here ----
    if (weather == 2) {
        r *= 0.7f; // Dim colors by 30% in fog
        g *= 0.7f;
        b *= 0.7f;
    }
}

void displayBus() {
    // ---- Paste your Bus display() code here ----
     glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // Draw Sky
    float skyR, skyG, skyB;
    if (weather == 2) { // Winter
        if (isDay) {
            skyR = 0.7f; skyG = 0.7f; skyB = 0.8f; // Grayish-blue for winter day
        } else {
            skyR = 0.1f; skyG = 0.1f; skyB = 0.3f; // Darker gray-blue for winter night
        }
    } else { // Summer or Rain
        if (isDay) {
            skyR = 0.53f; skyG = 0.81f; skyB = 0.92f; // Light blue for day
        } else {
            skyR = 0.05f; skyG = 0.05f; skyB = 0.2f; // Dark blue for night
        }
    }
    applyFogDimming(skyR, skyG, skyB);
    glColor3f(skyR, skyG, skyB);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 4.0f);
        glVertex2f(14.0f, 4.0f);
        glVertex2f(14.0f, 9.0f);
        glVertex2f(0.0f, 9.0f);
    glEnd();

    // Draw Fog (Winter only, before other elements)
    if (weather == 2) {
        drawFog();
    }

    // Draw Sun or Moon
    if (isDay) {
        float sunR = 1.0f, sunG = 1.0f, sunB = (weather == 2 ? 0.5f : (weather == 1 ? 0.7f : 0.0f));
        applyFogDimming(sunR, sunG, sunB);
        glColor3f(sunR, sunG, sunB); // Yellow sun, dimmer in winter/rain
        drawCircle(12.0f, 7.0f, 0.5f, 30);
    } else {
        float moonR = 0.9f, moonG = 0.9f, moonB = (weather == 2 ? 0.7f : 0.9f);
        applyFogDimming(moonR, moonG, moonB);
        glColor3f(moonR, moonG, moonB); // Light gray moon, dimmer in winter
        drawCircle(12.0f, 7.0f, 0.5f, 30);
        // Draw stars (only in Summer or Rain night)
        if (weather != 2) {
            glPointSize(2.0f);
            float starR = 1.0f, starG = 1.0f, starB = 1.0f;
            applyFogDimming(starR, starG, starB);
            glColor3f(starR, starG, starB);
            glBegin(GL_POINTS);
                for (int i = 0; i < 50; i++) {
                    float x = fmod(i * 3.14f, 14.0f);
                    float y = 4.5f + fmod(i * 2.71f, 4.0f);
                    glVertex2f(x, y);
                }
            glEnd();
            glPointSize(1.0f);
        }
    }

    // Draw Clouds (only in Summer and Rain)
    if (weather != 2) {
        glPushMatrix();
        glTranslatef(cloud1OffsetX, 0.0f, 0.0f);
        float cloudR = (weather == 1 ? 0.7f : 0.95f), cloudG = cloudR, cloudB = cloudR;
        applyFogDimming(cloudR, cloudG, cloudB);
        glColor3f(cloudR, cloudG, cloudB); // Grayer in rain
        glBegin(GL_POLYGON);
            glVertex2f(1.17f, 8.16f);
            glVertex2f(2.56f, 8.14f);
            glVertex2f(2.60f, 8.24f);
            glVertex2f(2.56f, 8.34f);
            glVertex2f(2.45f, 8.38f);
            glVertex2f(2.36f, 8.31f);
            glVertex2f(2.32f, 8.41f);
            glVertex2f(2.22f, 8.48f);
            glVertex2f(2.08f, 8.44f);
            glVertex2f(2.09f, 8.55f);
            glVertex2f(2.02f, 8.64f);
            glVertex2f(1.89f, 8.73f);
            glVertex2f(1.73f, 8.73f);
            glVertex2f(1.60f, 8.70f);
            glVertex2f(1.52f, 8.60f);
            glVertex2f(1.50f, 8.50f);
            glVertex2f(1.51f, 8.41f);
            glVertex2f(1.40f, 8.48f);
            glVertex2f(1.30f, 8.48f);
            glVertex2f(1.23f, 8.45f);
            glVertex2f(1.16f, 8.37f);
            glVertex2f(1.15f, 8.29f);
            glVertex2f(1.17f, 8.16f);
        glEnd();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(cloud2OffsetX, 0.0f, 0.0f);
        glColor3f(cloudR, cloudG, cloudB); // Grayer in rain
        glBegin(GL_POLYGON);
            glVertex2f(11.53f, 8.14f);
            glVertex2f(12.31f, 8.13f);
            glVertex2f(13.14f, 8.14f);
            glVertex2f(13.20f, 8.20f);
            glVertex2f(13.14f, 8.24f);
            glVertex2f(13.09f, 8.27f);
            glVertex2f(13.02f, 8.29f);
            glVertex2f(13.01f, 8.38f);
            glVertex2f(12.94f, 8.38f);
            glVertex2f(12.91f, 8.44f);
            glVertex2f(12.84f, 8.47f);
            glVertex2f(12.76f, 8.47f);
            glVertex2f(12.71f, 8.45f);
            glVertex2f(12.69f, 8.55f);
            glVertex2f(12.66f, 8.61f);
            glVertex2f(12.62f, 8.66f);
            glVertex2f(12.55f, 8.69f);
            glVertex2f(12.48f, 8.72f);
            glVertex2f(12.40f, 8.73f);
            glVertex2f(12.33f, 8.73f);
            glVertex2f(12.26f, 8.70f);
            glVertex2f(12.19f, 8.65f);
            glVertex2f(12.14f, 8.59f);
            glVertex2f(12.09f, 8.52f);
            glVertex2f(12.09f, 8.46f);
            glVertex2f(12.03f, 8.48f);
            glVertex2f(11.96f, 8.50f);
            glVertex2f(11.88f, 8.49f);
            glVertex2f(11.81f, 8.46f);
            glVertex2f(11.75f, 8.41f);
            glVertex2f(11.71f, 8.36f);
            glVertex2f(11.69f, 8.26f);
            glVertex2f(11.64f, 8.29f);
            glVertex2f(11.58f, 8.29f);
            glVertex2f(11.52f, 8.26f);
            glVertex2f(11.50f, 8.20f);
            glVertex2f(11.53f, 8.14f);
        glEnd();
        glPopMatrix();
    }

    // Draw Birds (only in Summer)
    if (weather == 0) {
        glPushMatrix();
        glTranslatef(birdOffsetX, 0.0f, 0.0f);
        float birdR = 0.0f, birdG = 0.0f, birdB = 0.0f;
        applyFogDimming(birdR, birdG, birdB);
        glColor3f(birdR, birdG, birdB); // Black for birds
        for (float x = 2.0f; x <= 12.0f; x += 2.0f) {
            glBegin(GL_LINES);
                glVertex2f(x, 7.5f);
                glVertex2f(x + 0.1f, 7.6f);
                glVertex2f(x + 0.1f, 7.6f);
                glVertex2f(x + 0.2f, 7.5f);
            glEnd();
        }
        glPopMatrix();
    }

    // Draw Rain or Snow
    if (weather == 1) {
        drawRain();
    } else if (weather == 2) {
        drawSnow();
    }

    // Draw Ground
    float groundR, groundG, groundB;
    if (weather == 2) {
        groundR = 0.4f; groundG = 0.4f; groundB = 0.4f; // Gray for winter
    } else {
        groundR = 0.0f; groundG = 0.5f; groundB = 0.0f; // Green for summer/rain
    }
    applyFogDimming(groundR, groundG, groundB);
    glColor3f(groundR, groundG, groundB);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 0.0f);
        glVertex2f(14.0f, 0.0f);
        glVertex2f(14.0f, 4.0f);
        glVertex2f(0.0f, 4.0f);
    glEnd();

    // Draw Road
    float roadR = 0.3f, roadG = 0.3f, roadB = 0.3f;
    applyFogDimming(roadR, roadG, roadB);
    glColor3f(roadR, roadG, roadB); // Gray
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 1.5f);
        glVertex2f(14.0f, 1.5f);
        glVertex2f(14.0f, 3.0f);
        glVertex2f(0.0f, 3.0f);
    glEnd();

    // Draw Road Markings
    float markR = 1.0f, markG = 1.0f, markB = 1.0f;
    applyFogDimming(markR, markG, markB);
    glColor3f(markR, markG, markB); // White
    for (float i = 0.5f; i < 14.0f; i += 1.5f) {
        glBegin(GL_QUADS);
            glVertex2f(i, 2.2f);
            glVertex2f(i + 0.5f, 2.2f);
            glVertex2f(i + 0.5f, 2.3f);
            glVertex2f(i, 2.3f);
        glEnd();
    }

    // Draw Parking Lines near Car Terminal
    glColor3f(markR, markG, markB); // White
    for (float x = 9.0f; x <= 12.0f; x += 0.5f) {
        glBegin(GL_LINES);
            glVertex2f(x, 2.0f);
            glVertex2f(x, 2.5f);
        glEnd();
    }

    // Draw Streetlights
    for (float x = 2.0f; x <= 13.0f; x += 3.0f) {
        float poleR = 0.3f, poleG = 0.3f, poleB = 0.3f;
        applyFogDimming(poleR, poleG, poleB);
        glColor3f(poleR, poleG, poleB); // Gray pole
        glBegin(GL_QUADS);
            glVertex2f(x - 0.05f, 3.0f);
            glVertex2f(x + 0.05f, 3.0f);
            glVertex2f(x + 0.05f, 4.0f);
            glVertex2f(x - 0.05f, 4.0f);
        glEnd();
        float lightR, lightG, lightB;
        if (isDay) {
            lightR = 0.5f; lightG = 0.5f; lightB = 0.5f; // Gray light
        } else {
            lightR = 1.0f; lightG = 1.0f; lightB = 0.8f; // Yellow glow
        }
        applyFogDimming(lightR, lightG, lightB);
        glColor3f(lightR, lightG, lightB);
        drawCircle(x, 4.0f, 0.1f, 20);
    }

    // Draw Bus Terminal
    float busTermR, busTermG, busTermB;
    if (isDay) {
        busTermR = 0.5f; busTermG = 0.5f; busTermB = 0.5f; // Gray for day
    } else {
        busTermR = 0.95f; busTermG = 0.95f; busTermB = 0.95f; // Off-white for night
    }
    applyFogDimming(busTermR, busTermG, busTermB);
    glColor3f(busTermR, busTermG, busTermB);
    glBegin(GL_QUADS);
        glVertex2f(1.0f, 3.0f);
        glVertex2f(4.0f, 3.0f);
        glVertex2f(4.0f, 6.0f);
        glVertex2f(1.0f, 6.0f);
    glEnd();

    // Bus Terminal Floors
    float floorR, floorG, floorB;
    if (isDay) {
        floorR = 0.0f; floorG = 0.0f; floorB = 0.5f; // Navy blue for day
    } else {
        floorR = 0.5f; floorG = 0.7f; floorB = 1.0f; // Sky blue for night
    }
    applyFogDimming(floorR, floorG, floorB);
    glColor3f(floorR, floorG, floorB);
    glBegin(GL_QUADS);
        glVertex2f(1.0f, 4.5f);
        glVertex2f(4.0f, 4.5f);
        glVertex2f(4.0f, 5.0f);
        glVertex2f(1.0f, 5.0f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(1.0f, 3.5f);
        glVertex2f(4.0f, 3.5f);
        glVertex2f(4.0f, 4.0f);
        glVertex2f(1.0f, 4.0f);
    glEnd();

    // Bus Terminal Windows
    float winR, winG, winB;
    if (isDay) {
        winR = 0.7f; winG = 0.9f; winB = 1.0f; // Light blue for day
    } else {
        winR = 0.9f; winG = 0.9f; winB = 0.5f; // Yellow for lit windows
        applyFogDimming(winR, winG, winB);
        glColor3f(winR, winG, winB);
        glBegin(GL_QUADS);
            glVertex2f(1.2f, 4.0f);
            glVertex2f(1.8f, 4.0f);
            glVertex2f(1.8f, 4.5f);
            glVertex2f(1.2f, 4.5f);
        glEnd();
        glBegin(GL_QUADS);
            glVertex2f(2.2f, 5.0f);
            glVertex2f(2.8f, 5.0f);
            glVertex2f(2.8f, 5.5f);
            glVertex2f(2.2f, 5.5f);
        glEnd();
        winR = 0.1f; winG = 0.1f; winB = 0.3f; // Dark blue for other windows
    }
    applyFogDimming(winR, winG, winB);
    glColor3f(winR, winG, winB);
    for (float x = 1.2f; x <= 3.2f; x += 1.0f) {
        glBegin(GL_QUADS);
            glVertex2f(x, 3.5f);
            glVertex2f(x + 0.6f, 3.5f);
            glVertex2f(x + 0.6f, 4.0f);
            glVertex2f(x, 4.0f);
        glEnd();
        glBegin(GL_QUADS);
            glVertex2f(x, 4.5f);
            glVertex2f(x + 0.6f, 4.5f);
            glVertex2f(x + 0.6f, 5.0f);
            glVertex2f(x, 5.0f);
        glEnd();
        glBegin(GL_QUADS);
            glVertex2f(x, 5.0f);
            glVertex2f(x + 0.6f, 5.0f);
            glVertex2f(x + 0.6f, 5.5f);
            glVertex2f(x, 5.5f);
        glEnd();
    }
    // Bus Terminal Door
    float doorR = 0.4f, doorG = 0.2f, doorB = 0.0f;
    applyFogDimming(doorR, doorG, doorB);
    glColor3f(doorR, doorG, doorB); // Brown
    glBegin(GL_QUADS);
        glVertex2f(2.2f, 3.0f);
        glVertex2f(2.8f, 3.0f);
        glVertex2f(2.8f, 3.5f);
        glVertex2f(2.2f, 3.5f);
    glEnd();
    float textR = 1.0f, textG = 0.5f, textB = 0.5f;
    applyFogDimming(textR, textG, textB);
    drawText("Bus Terminal", 1.5f, 6.2f, GLUT_BITMAP_HELVETICA_12, textR, textG, textB);

    // Bus Terminal Signboard
    float signR = 0.6f, signG = 0.6f, signB = 0.6f;
    applyFogDimming(signR, signG, signB);
    glColor3f(signR, signG, signB); // Gray
    glBegin(GL_QUADS);
        glVertex2f(4.2f, 4.5f);
        glVertex2f(5.0f, 4.5f);
        glVertex2f(5.0f, 5.0f);
        glVertex2f(4.2f, 5.0f);
    glEnd();
    float borderR = 0.0f, borderG = 0.0f, borderB = 0.0f;
    applyFogDimming(borderR, borderG, borderB);
    glColor3f(borderR, borderG, borderB); // Black border
    glBegin(GL_LINE_LOOP);
        glVertex2f(4.2f, 4.5f);
        glVertex2f(5.0f, 4.5f);
        glVertex2f(5.0f, 5.0f);
        glVertex2f(4.2f, 5.0f);
    glEnd();
    drawText("Arrivals", 4.3f, 4.7f, GLUT_BITMAP_HELVETICA_10, borderR, borderG, borderB);

    // Draw Car Terminal
    float carTermR, carTermG, carTermB;
    if (isDay) {
        carTermR = 0.8f; carTermG = 0.8f; carTermB = 0.8f; // Light gray for day
    } else {
        carTermR = 0.4f; carTermG = 0.4f; carTermB = 0.4f; // Dark gray for night
    }
    applyFogDimming(carTermR, carTermG, carTermB);
    glColor3f(carTermR, carTermG, carTermB);
    glBegin(GL_QUADS);
        glVertex2f(9.0f, 3.0f);
        glVertex2f(12.0f, 3.0f);
        glVertex2f(12.0f, 5.5f);
        glVertex2f(9.0f, 5.5f);
    glEnd();

    // Car Terminal Floors
    float carFloorR, carFloorG, carFloorB;
    if (isDay) {
        carFloorR = 0.0f; carFloorG = 0.0f; carFloorB = 0.5f; // Navy blue for day
    } else {
        carFloorR = 0.5f; carFloorG = 0.7f; carFloorB = 1.0f; // Sky blue for night
    }
    applyFogDimming(carFloorR, carFloorG, carFloorB);
    glColor3f(carFloorR, carFloorG, carFloorB);
    glBegin(GL_QUADS);
        glVertex2f(9.0f, 4.0f);
        glVertex2f(12.0f, 4.0f);
        glVertex2f(12.0f, 4.5f);
        glVertex2f(9.0f, 4.5f);
    glEnd();

    // Car Terminal Windows
    float carWinR, carWinG, carWinB;
    if (isDay) {
        carWinR = 0.7f; carWinG = 0.9f; carWinB = 1.0f; // Light blue for day
    } else {
        carWinR = 0.9f; carWinG = 0.9f; carWinB = 0.5f; // Yellow for lit windows
        applyFogDimming(carWinR, carWinG, carWinB);
        glColor3f(carWinR, carWinG, carWinB);
        glBegin(GL_QUADS);
            glVertex2f(9.5f, 4.0f);
            glVertex2f(10.5f, 4.0f);
            glVertex2f(10.5f, 4.5f);
            glVertex2f(9.5f, 4.5f);
        glEnd();
        carWinR = 0.1f; carWinG = 0.1f; carWinB = 0.3f; // Dark blue for other windows
    }
    applyFogDimming(carWinR, carWinG, carWinB);
    glColor3f(carWinR, carWinG, carWinB);
    glBegin(GL_QUADS);
        glVertex2f(9.5f, 3.5f);
        glVertex2f(10.5f, 3.5f);
        glVertex2f(10.5f, 4.0f);
        glVertex2f(9.5f, 4.0f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(11.0f, 3.5f);
        glVertex2f(11.5f, 3.5f);
        glVertex2f(11.5f, 4.0f);
        glVertex2f(11.0f, 4.0f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(11.0f, 4.0f);
        glVertex2f(11.5f, 4.0f);
        glVertex2f(11.5f, 4.5f);
        glVertex2f(11.0f, 4.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(9.5f, 4.5f);
        glVertex2f(10.5f, 4.5f);
        glVertex2f(10.5f, 5.0f);
        glVertex2f(9.5f, 5.0f);
    glEnd();
    // Car Terminal Door
    float carDoorR = 0.4f, carDoorG = 0.2f, carDoorB = 0.0f;
    applyFogDimming(carDoorR, carDoorG, carDoorB);
    glColor3f(carDoorR, carDoorG, carDoorB); // Brown
    glBegin(GL_QUADS);
        glVertex2f(10.0f, 3.0f);
        glVertex2f(11.0f, 3.0f);
        glVertex2f(11.0f, 3.5f);
        glVertex2f(10.0f, 3.5f);
    glEnd();
    drawText("Car Terminal", 9.5f, 5.8f, GLUT_BITMAP_HELVETICA_12, textR, textG, textB);

    // Car Terminal Signboard
    float carSignR = 0.6f, carSignG = 0.6f, carSignB = 0.6f;
    applyFogDimming(carSignR, carSignG, carSignB);
    glColor3f(carSignR, carSignG, carSignB); // Gray
    glBegin(GL_QUADS);
        glVertex2f(8.2f, 4.0f);
        glVertex2f(8.8f, 4.0f);
        glVertex2f(8.8f, 4.5f);
        glVertex2f(8.2f, 4.5f);
    glEnd();
    float carBorderR = 0.0f, carBorderG = 0.0f, carBorderB = 0.0f;
    applyFogDimming(carBorderR, carBorderG, carBorderB);
    glColor3f(carBorderR, carBorderG, carBorderB); // Black border
    glBegin(GL_LINE_LOOP);
        glVertex2f(8.2f, 4.0f);
        glVertex2f(8.8f, 4.0f);
        glVertex2f(8.8f, 4.5f);
        glVertex2f(8.2f, 4.5f);
    glEnd();
    drawText("Parking", 8.3f, 4.2f, GLUT_BITMAP_HELVETICA_10, carBorderR, carBorderG, carBorderB);

    // Draw Bus Stop
    float busStopR, busStopG, busStopB;
    if (isDay) {
        busStopR = 0.2f; busStopG = 0.2f; busStopB = 0.5f; // Dark blue for day
    } else {
        busStopR = 0.1f; busStopG = 0.1f; busStopB = 0.3f; // Darker blue for night
    }
    applyFogDimming(busStopR, busStopG, busStopB);
    glColor3f(busStopR, busStopG, busStopB);
    glBegin(GL_QUADS);
        glVertex2f(6.0f, 3.0f);
        glVertex2f(7.0f, 3.0f);
        glVertex2f(7.0f, 4.5f);
        glVertex2f(6.0f, 4.5f);
    glEnd();
    // Bus Stop Roof
    float roofR = 0.5f, roofG = 0.5f, roofB = 0.5f;
    applyFogDimming(roofR, roofG, roofB);
    glColor3f(roofR, roofG, roofB); // Gray
    glBegin(GL_QUADS);
        glVertex2f(5.8f, 4.5f);
        glVertex2f(7.2f, 4.5f);
        glVertex2f(7.2f, 4.7f);
        glVertex2f(5.8f, 4.7f);
    glEnd();
    // Bus Stop Sign
    float signStopR = 1.0f, signStopG = 0.0f, signStopB = 0.0f;
    applyFogDimming(signStopR, signStopG, signStopB);
    glColor3f(signStopR, signStopG, signStopB); // Red
    glBegin(GL_QUADS);
        glVertex2f(6.8f, 4.7f);
        glVertex2f(7.2f, 4.7f);
        glVertex2f(7.2f, 5.2f);
        glVertex2f(6.8f, 5.2f);
    glEnd();
    float busTextR = 1.0f, busTextG = 1.0f, busTextB = 1.0f;
    applyFogDimming(busTextR, busTextG, busTextB);
    drawText("BUS", 6.85f, 5.0f, GLUT_BITMAP_HELVETICA_10, busTextR, busTextG, busTextB);
    // Bus Stop Bench
    float benchR = 0.5f, benchG = 0.3f, benchB = 0.1f;
    applyFogDimming(benchR, benchG, benchB);
    glColor3f(benchR, benchG, benchB); // Brown
    glBegin(GL_QUADS);
        glVertex2f(6.1f, 3.0f);
        glVertex2f(6.9f, 3.0f);
        glVertex2f(6.9f, 3.2f);
        glVertex2f(6.1f, 3.2f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(6.1f, 3.2f);
        glVertex2f(6.2f, 3.2f);
        glVertex2f(6.2f, 3.5f);
        glVertex2f(6.1f, 3.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(6.8f, 3.2f);
        glVertex2f(6.9f, 3.2f);
        glVertex2f(6.9f, 3.5f);
        glVertex2f(6.8f, 3.5f);
    glEnd();
    // People at Bus Stop
    float personR = 0.2f, personG = 0.2f, personB = 0.2f;
    applyFogDimming(personR, personG, personB);
    glColor3f(personR, personG, personB); // Dark gray for people
    for (float x = 6.2f; x <= 6.8f; x += 0.3f) {
        glBegin(GL_QUADS); // Body
            glVertex2f(x, 3.0f);
            glVertex2f(x + 0.2f, 3.0f);
            glVertex2f(x + 0.2f, 3.4f);
            glVertex2f(x, 3.4f);
        glEnd();
        float headR = 0.8f, headG = 0.6f, headB = 0.4f;
        applyFogDimming(headR, headG, headB);
        glColor3f(headR, headG, headB); // Beige head
        drawCircle(x + 0.1f, 3.5f, 0.1f, 20);
        glColor3f(personR, personG, personB); // Reset color
    }

    // Draw Trees (no leaves in Winter)
    float trunkR = 0.55f, trunkG = 0.27f, trunkB = 0.07f;
    applyFogDimming(trunkR, trunkG, trunkB);
    glColor3f(trunkR, trunkG, trunkB); // Brown trunk
    glBegin(GL_QUADS);
        glVertex2f(4.8f, 3.5f);
        glVertex2f(5.0f, 3.5f);
        glVertex2f(5.0f, 4.5f);
        glVertex2f(4.8f, 4.5f);
    glEnd();
    if (weather != 2) { // Green leaves for Summer and Rain
        float leafR = 0.0f, leafG = 0.6f, leafB = 0.0f;
        applyFogDimming(leafR, leafG, leafB);
        glColor3f(leafR, leafG, leafB);
        glBegin(GL_TRIANGLES);
            glVertex2f(4.5f, 4.5f);
            glVertex2f(5.3f, 4.5f);
            glVertex2f(4.9f, 5.5f);
        glEnd();
    }
    glColor3f(trunkR, trunkG, trunkB);
    glBegin(GL_QUADS);
        glVertex2f(12.5f, 3.5f);
        glVertex2f(12.7f, 3.5f);
        glVertex2f(12.7f, 4.5f);
        glVertex2f(12.5f, 4.5f);
    glEnd();
    if (weather != 2) {
        float leafR = 0.0f, leafG = 0.6f, leafB = 0.0f;
        applyFogDimming(leafR, leafG, leafB);
        glColor3f(leafR, leafG, leafB);
        glBegin(GL_TRIANGLES);
            glVertex2f(12.2f, 4.5f);
            glVertex2f(13.0f, 4.5f);
            glVertex2f(12.6f, 5.5f);
        glEnd();
    }
    glColor3f(trunkR, trunkG, trunkB);
    glBegin(GL_QUADS);
        glVertex2f(0.8f, 3.5f);
        glVertex2f(1.0f, 3.5f);
        glVertex2f(1.0f, 4.3f);
        glVertex2f(0.8f, 4.3f);
    glEnd();
    if (weather != 2) {
        float leafR = 0.0f, leafG = 0.6f, leafB = 0.0f;
        applyFogDimming(leafR, leafG, leafB);
        glColor3f(leafR, leafG, leafB);
        glBegin(GL_TRIANGLES);
            glVertex2f(0.5f, 4.3f);
            glVertex2f(1.3f, 4.3f);
            glVertex2f(0.9f, 5.3f);
        glEnd();
    }
    glColor3f(trunkR, trunkG, trunkB);
    glBegin(GL_QUADS);
        glVertex2f(7.5f, 3.5f);
        glVertex2f(7.7f, 3.5f);
        glVertex2f(7.7f, 4.3f);
        glVertex2f(7.5f, 4.3f);
    glEnd();
    if (weather != 2) {
        float leafR = 0.0f, leafG = 0.6f, leafB = 0.0f;
        applyFogDimming(leafR, leafG, leafB);
        glColor3f(leafR, leafG, leafB);
        glBegin(GL_TRIANGLES);
            glVertex2f(7.2f, 4.3f);
            glVertex2f(8.0f, 4.3f);
            glVertex2f(7.6f, 5.3f);
        glEnd();
    }

    // Draw Grass Patches (only in Summer and Rain)
    if (weather != 2) {
        float grassR = 0.0f, grassG = 0.5f, grassB = 0.0f;
        applyFogDimming(grassR, grassG, grassB);
        glColor3f(grassR, grassG, grassB); // Dark green
        glBegin(GL_POLYGON);
            glVertex2f(0.0f, 3.8f);
            glVertex2f(0.0f, 4.0f);
            glVertex2f(0.1f, 4.1f);
            glVertex2f(0.2f, 4.15f);
            glVertex2f(0.3f, 4.1f);
            glVertex2f(0.4f, 4.15f);
            glVertex2f(0.5f, 4.1f);
            glVertex2f(0.6f, 4.0f);
            glVertex2f(0.7f, 4.05f);
            glVertex2f(0.8f, 4.0f);
            glVertex2f(0.9f, 3.95f);
            glVertex2f(1.0f, 3.8f);
        glEnd();
        glBegin(GL_POLYGON);
            glVertex2f(13.0f, 3.8f);
            glVertex2f(13.0f, 4.0f);
            glVertex2f(13.1f, 4.1f);
            glVertex2f(13.2f, 4.15f);
            glVertex2f(13.3f, 4.1f);
            glVertex2f(13.4f, 4.15f);
            glVertex2f(13.5f, 4.1f);
            glVertex2f(13.6f, 4.0f);
            glVertex2f(13.7f, 4.05f);
            glVertex2f(13.8f, 4.0f);
            glVertex2f(13.9f, 3.95f);
            glVertex2f(14.0f, 3.8f);
        glEnd();
        glBegin(GL_POLYGON);
            glVertex2f(7.0f, 3.8f);
            glVertex2f(7.0f, 4.0f);
            glVertex2f(7.1f, 4.1f);
            glVertex2f(7.2f, 4.15f);
            glVertex2f(7.3f, 4.1f);
            glVertex2f(7.4f, 4.15f);
            glVertex2f(7.5f, 4.1f);
            glVertex2f(7.6f, 4.0f);
            glVertex2f(7.7f, 4.05f);
            glVertex2f(7.8f, 4.0f);
            glVertex2f(7.9f, 3.95f);
            glVertex2f(8.0f, 3.8f);
        glEnd();
    }

    // Draw Flowers (only in Summer)
    if (weather == 0) {
        float stemR = 0.0f, stemG = 0.5f, stemB = 0.0f;
        applyFogDimming(stemR, stemG, stemB);
        glColor3f(stemR, stemG, stemB); // Dark green stem
        glBegin(GL_QUADS);
            glVertex2f(0.5f, 3.8f);
            glVertex2f(0.55f, 3.8f);
            glVertex2f(0.55f, 4.2f);
            glVertex2f(0.5f, 4.2f);
        glEnd();
        float petalR = 1.0f, petalG = 0.4f, petalB = 0.7f;
        applyFogDimming(petalR, petalG, petalB);
        glColor3f(petalR, petalG, petalB); // Pink petals
        glBegin(GL_POLYGON);
            glVertex2f(0.525f, 4.2f);
            glVertex2f(0.475f, 4.3f);
            glVertex2f(0.5f, 4.4f);
            glVertex2f(0.55f, 4.4f);
            glVertex2f(0.575f, 4.3f);
        glEnd();
        glBegin(GL_POLYGON);
            glVertex2f(0.525f, 4.2f);
            glVertex2f(0.475f, 4.25f);
            glVertex2f(0.45f, 4.35f);
            glVertex2f(0.5f, 4.35f);
        glEnd();
        glBegin(GL_POLYGON);
            glVertex2f(0.525f, 4.2f);
            glVertex2f(0.575f, 4.25f);
            glVertex2f(0.6f, 4.35f);
            glVertex2f(0.55f, 4.35f);
        glEnd();
        float centerR = 1.0f, centerG = 1.0f, centerB = 0.0f;
        applyFogDimming(centerR, centerG, centerB);
        glColor3f(centerR, centerG, centerB); // Yellow center
        glBegin(GL_QUADS);
            glVertex2f(0.5f, 4.25f);
            glVertex2f(0.55f, 4.25f);
            glVertex2f(0.55f, 4.3f);
            glVertex2f(0.5f, 4.3f);
        glEnd();
        glColor3f(stemR, stemG, stemB); // Dark green stem
        glBegin(GL_QUADS);
            glVertex2f(7.5f, 3.8f);
            glVertex2f(7.55f, 3.8f);
            glVertex2f(7.55f, 4.2f);
            glVertex2f(7.5f, 4.2f);
        glEnd();
        float petal2R = 0.7f, petal2G = 0.4f, petal2B = 1.0f;
        applyFogDimming(petal2R, petal2G, petal2B);
        glColor3f(petal2R, petal2G, petal2B); // Purple petals
        glBegin(GL_POLYGON);
            glVertex2f(7.525f, 4.2f);
            glVertex2f(7.475f, 4.3f);
            glVertex2f(7.5f, 4.4f);
            glVertex2f(7.55f, 4.4f);
            glVertex2f(7.575f, 4.3f);
        glEnd();
        glBegin(GL_POLYGON);
            glVertex2f(7.525f, 4.2f);
            glVertex2f(7.475f, 4.25f);
            glVertex2f(7.45f, 4.35f);
            glVertex2f(7.5f, 4.35f);
        glEnd();
        glBegin(GL_POLYGON);
            glVertex2f(7.525f, 4.2f);
            glVertex2f(7.575f, 4.25f);
            glVertex2f(7.6f, 4.35f);
            glVertex2f(7.55f, 4.35f);
        glEnd();
        glColor3f(centerR, centerG, centerB); // Yellow center
        glBegin(GL_QUADS);
            glVertex2f(7.5f, 4.25f);
            glVertex2f(7.55f, 4.25f);
            glVertex2f(7.55f, 4.3f);
            glVertex2f(7.5f, 4.3f);
        glEnd();
    }

    // Draw Car 1
    glPushMatrix();
    glTranslatef(carOffsetX, 0.0f, 0.0f);
    float car1R = 0.1f, car1G = 0.1f, car1B = 0.8f;
    applyFogDimming(car1R, car1G, car1B);
    glColor3f(car1R, car1G, car1B); // Blue car
    glBegin(GL_QUADS);
        glVertex2f(3.0f, 2.7f);
        glVertex2f(3.0f, 3.2f);
        glVertex2f(4.2f, 3.2f);
        glVertex2f(4.2f, 2.7f);
    glEnd();
    float car1TopR = 0.08f, car1TopG = 0.08f, car1TopB = 0.64f;
    applyFogDimming(car1TopR, car1TopG, car1TopB);
    glColor3f(car1TopR, car1TopG, car1TopB); // Darker blue top
    glBegin(GL_QUADS);
        glVertex2f(3.2f, 3.2f);
        glVertex2f(3.2f, 3.5f);
        glVertex2f(4.0f, 3.5f);
        glVertex2f(4.0f, 3.2f);
    glEnd();
    float car1WinR = 0.7f, car1WinG = 0.9f, car1WinB = 1.0f;
    applyFogDimming(car1WinR, car1WinG, car1WinB);
    glColor3f(car1WinR, car1WinG, car1WinB); // Window
    glBegin(GL_QUADS);
        glVertex2f(3.3f, 3.25f);
        glVertex2f(3.3f, 3.45f);
        glVertex2f(3.9f, 3.45f);
        glVertex2f(3.9f, 3.25f);
    glEnd();
    float wheelR = 0.1f, wheelG = 0.1f, wheelB = 0.1f;
    applyFogDimming(wheelR, wheelG, wheelB);
    glColor3f(wheelR, wheelG, wheelB); // Wheels
    drawCircle(3.3f, 2.7f, 0.15f, 20);
    drawCircle(3.9f, 2.7f, 0.15f, 20);
    float headlightR = 1.0f, headlightG = 1.0f, headlightB = 0.8f;
    applyFogDimming(headlightR, headlightG, headlightB);
    glColor3f(headlightR, headlightG, headlightB); // Headlights
    drawCircle(4.2f, 2.8f, 0.05f, 10);
    drawCircle(4.2f, 3.1f, 0.05f, 10);
    glPopMatrix();

    // Draw Car 2
    glPushMatrix();
    glTranslatef(carOffsetX, 0.0f, 0.0f);
    float car2R = 0.8f, car2G = 0.1f, car2B = 0.1f;
    applyFogDimming(car2R, car2G, car2B);
    glColor3f(car2R, car2G, car2B); // Red car
    glBegin(GL_QUADS);
        glVertex2f(10.0f, 2.3f);
        glVertex2f(10.0f, 2.8f);
        glVertex2f(11.2f, 2.8f);
        glVertex2f(11.2f, 2.3f);
    glEnd();
    float car2TopR = 0.64f, car2TopG = 0.08f, car2TopB = 0.08f;
    applyFogDimming(car2TopR, car2TopG, car2TopB);
    glColor3f(car2TopR, car2TopG, car2TopB); // Darker red top
    glBegin(GL_QUADS);
        glVertex2f(10.2f, 2.8f);
        glVertex2f(10.2f, 3.1f);
        glVertex2f(11.0f, 3.1f);
        glVertex2f(11.0f, 2.8f);
    glEnd();
    float car2WinR = 0.7f, car2WinG = 0.9f, car2WinB = 1.0f;
    applyFogDimming(car2WinR, car2WinG, car2WinB);
    glColor3f(car2WinR, car2WinG, car2WinB); // Window
    glBegin(GL_QUADS);
        glVertex2f(10.3f, 2.85f);
        glVertex2f(10.3f, 3.05f);
        glVertex2f(10.9f, 3.05f);
        glVertex2f(10.9f, 2.85f);
    glEnd();
    glColor3f(wheelR, wheelG, wheelB); // Wheels
    drawCircle(10.3f, 2.3f, 0.15f, 20);
    drawCircle(10.9f, 2.3f, 0.15f, 20);
    glColor3f(headlightR, headlightG, headlightB); // Headlights
    drawCircle(11.2f, 2.4f, 0.05f, 10);
    drawCircle(11.2f, 2.7f, 0.05f, 10);
    glPopMatrix();

    // Draw Bus 1
    glPushMatrix();
    glTranslatef(busOffsetX, 0.0f, 0.0f);
    float bus1R = 0.8f, bus1G = 0.2f, bus1B = 0.2f;
    applyFogDimming(bus1R, bus1G, bus1B);
    glColor3f(bus1R, bus1G, bus1B); // Red bus
    glBegin(GL_QUADS);
        glVertex2f(5.0f, 2.6f);
        glVertex2f(5.0f, 3.6f);
        glVertex2f(7.0f, 3.6f);
        glVertex2f(7.0f, 2.6f);
    glEnd();
    float busWinR = 0.7f, busWinG = 0.9f, busWinB = 1.0f;
    applyFogDimming(busWinR, busWinG, busWinB);
    glColor3f(busWinR, busWinG, busWinB); // Windows
    for (float x = 5.2f; x <= 6.5f; x += 0.45f) {
        glBegin(GL_QUADS);
            glVertex2f(x, 3.1f);
            glVertex2f(x, 3.35f);
            glVertex2f(x + 0.3f, 3.35f);
            glVertex2f(x + 0.3f, 3.1f);
        glEnd();
    }
    glColor3f(wheelR, wheelG, wheelB); // Wheels
    drawCircle(5.5f, 2.6f, 0.2f, 20);
    drawCircle(6.5f, 2.6f, 0.2f, 20);
    glColor3f(headlightR, headlightG, headlightB); // Headlights
    drawCircle(7.0f, 2.8f, 0.05f, 10);
    drawCircle(7.0f, 3.4f, 0.05f, 10);
    glPopMatrix();

    // Draw Bus 2
    glPushMatrix();
    glTranslatef(busOffsetX, 0.0f, 0.0f);
    float bus2R = 0.2f, bus2G = 0.6f, bus2B = 0.2f;
    applyFogDimming(bus2R, bus2G, bus2B);
    glColor3f(bus2R, bus2G, bus2B); // Green bus
    glBegin(GL_QUADS);
        glVertex2f(1.0f, 2.2f);
        glVertex2f(1.0f, 3.2f);
        glVertex2f(3.0f, 3.2f);
        glVertex2f(3.0f, 2.2f);
    glEnd();
    glColor3f(busWinR, busWinG, busWinB); // Windows
    for (float x = 1.2f; x <= 2.5f; x += 0.45f) {
        glBegin(GL_QUADS);
            glVertex2f(x, 2.7f);
            glVertex2f(x, 2.95f);
            glVertex2f(x + 0.3f, 2.95f);
            glVertex2f(x + 0.3f, 2.7f);
        glEnd();
    }
    glColor3f(wheelR, wheelG, wheelB); // Wheels
    drawCircle(1.5f, 2.2f, 0.2f, 20);
    drawCircle(2.5f, 2.2f, 0.2f, 20);
    glColor3f(headlightR, headlightG, headlightB); // Headlights
    drawCircle(3.0f, 2.4f, 0.05f, 10);
    drawCircle(3.0f, 3.0f, 0.05f, 10);
    glPopMatrix();

    // Update animation
    carOffsetX += 0.005f; // Slower speed for cars
    if (carOffsetX > 14.0f) carOffsetX = -2.0f;
    busOffsetX += 0.00375f; // Slower speed for buses
    if (busOffsetX > 14.0f) busOffsetX = -3.0f;
    cloud1OffsetX += 0.00125f; // Slower speed for cloud 1
    if (cloud1OffsetX > 14.0f) cloud1OffsetX = -2.0f;
    cloud2OffsetX += 0.0015f; // Slower speed for cloud 2
    if (cloud2OffsetX > 14.0f) cloud2OffsetX = -2.0f;
    birdOffsetX += 0.0075f; // Slower speed for birds
    if (birdOffsetX > 14.0f) birdOffsetX = -2.0f;
    rainOffsetY -= random(0.04f, 0.06f); // Random rain speed
    if (rainOffsetY < -9.0f) rainOffsetY = 0.0f;
    snowOffsetY -= random(0.02f, 0.04f); // Random snow speed
    if (snowOffsetY < -9.0f) snowOffsetY = 0.0f;
    fogOffsetX += 0.002f; // Slow fog movement
    if (fogOffsetX > 14.0f) fogOffsetX = -14.0f;

    glFlush();
    glutPostRedisplay();
}

// ===== Scene Controller =====
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    if (currentScene == 0) {
        displayCover();       // Show Cover
    } else if (currentScene == 1) {
        displayAirport();     // Show Airport
    } else if (currentScene == 2) {
        displayLaunch();      // Show Launch Terminal
    } else if (currentScene == 3) {
        displayTrain();       // Show Trainstation
    } else if (currentScene == 4) {
        displayBus();         // Show Bus
    }

    glFlush();
}

// ===== Keyboard Handler =====
void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case '0':   // Switch to Cover
            currentScene = 0;
            glutPostRedisplay();
            break;
        case '1':   // Switch to Airport
            currentScene = 1;
            glutPostRedisplay();
            playSound();
            break;
        case '2':   // Switch to Launch Terminal
            currentScene = 2;
            glutPostRedisplay();
            playshipSound();
            break;
        case '3':   // Switch to Trainstation
            currentScene = 3;
            glutPostRedisplay();
            stopSound();
            break;
        case '4':   // Switch to Bus
            currentScene = 4;
            glutPostRedisplay();
            stopSound();
            break;
        case 'D':   // Day mode
        case 'd':
            isDay = true;
            glutPostRedisplay();
            break;
        case 'N':   // Night mode
        case 'n':
            isDay = false;
            glutPostRedisplay();
            break;
        case 'R':
        case 'r':
            rainEnabled = !rainEnabled;
            if (rainEnabled) {
                playRainSound();   // Start looping rain sound
            } else {
                playSound();       // Resume airport sound when rain stops
            }
            glutPostRedisplay();
            break;
        case 'S':
        case 's':
            if (currentScene == 4) { // Bus-specific weather
                weather = 0; // Summer (normal)
                glutPostRedisplay();
            }
            break;
        case 'W':
        case 'w':
            if (currentScene == 4) { // Bus-specific weather
                weather = 2; // Winter (foggy)
                glutPostRedisplay();
            }
            break;
    }
}

// ===== Main Function =====
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Graphics Project: Cover, Airport, Launch Terminal, Trainstation & Bus");

    // Initialize OpenGL settings
    initGL();        // Cover
    initAirport();   // Airport
    initLaunch();    // Launch Terminal
    initTrain();     // Trainstation
    initBus();       // Bus


    // Register callbacks
    glutDisplayFunc(display);     // Scene controller
    glutKeyboardFunc(keyboard);   // Keyboard input
    glutTimerFunc(16, update, 0); // Airport animation timer (add timers for others if needed)

    glutMainLoop();
    return 0;
}
