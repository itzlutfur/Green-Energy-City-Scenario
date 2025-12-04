/*
 Green Energy City Scene - OpenGL/GLUT Program
 Computer Graphics Lab Project

 Team Members:
 Lutfur Rahman Tanvir (ID: 221-15-5649)
 Rafi Ibn Anwar Labib (ID: 221-15-6016)
 Sanjida Abedin Mim (ID: 221-15-6019)
 Sadia Akter (ID: 221-15-5800)
    
 */

#include <GL/glut.h>
#include <cmath>
#include <iostream>

float turbineRotationAngle = 0.0f;
float cloudOffsetX = 0.0f;
float balloonOffsetY = 0.0f;
const float TURBINE_ROTATION_SPEED = 2.0f;
float cloudSpeed = 0.3f; 
const float BALLOON_SPEED = 0.2f;

// Interactive controls
bool turbineActive = true;  
bool isDayMode = true;      
float cloudSpeedMultiplier = 1.0f; 

// Window dimensions
const int WINDOW_WIDTH = 1200;
const int WINDOW_HEIGHT = 800;


struct Color {
    float r, g, b;
};

const Color SKY_BLUE = { 0.75f, 0.92f, 0.99f };        
const Color GRASS_GREEN = { 0.58f, 0.80f, 0.48f };     
const Color TREE_GREEN = { 0.40f, 0.65f, 0.16f };      
const Color SOLAR_BLUE = { 0.20f, 0.38f, 0.60f };      
const Color TURBINE_WHITE = { 0.98f, 0.98f, 0.98f };
const Color HOUSE_BEIGE = { 0.99f, 0.95f, 0.88f };     
const Color ROOF_TERRACOTTA = { 0.85f, 0.45f, 0.30f }; 
const Color CLOUD_WHITE = { 1.0f, 1.0f, 1.0f };
const Color SUN_YELLOW = { 1.0f, 0.95f, 0.45f };       
const Color BALLOON_RED = { 0.95f, 0.30f, 0.30f };
const Color BALLOON_BLUE = { 0.30f, 0.60f, 0.95f };
const Color BALLOON_PURPLE = { 0.75f, 0.35f, 0.85f };

// Night mode colors
const Color NIGHT_SKY = { 0.10f, 0.15f, 0.30f };       
const Color NIGHT_GRASS = { 0.25f, 0.35f, 0.20f };     
const Color MOON_YELLOW = { 0.95f, 0.95f, 0.80f };     


void setColor(Color c) {
    glColor3f(c.r, c.g, c.b);
}

void plotPixel(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}


void drawBitmapText(const char* string, float x, float y) {
    glRasterPos2f(x, y);
    for (const char* c = string; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }
}


void drawDDALine(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;

    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);

    float xIncrement = (float)dx / steps;
    float yIncrement = (float)dy / steps;

    float x = x1;
    float y = y1;

    for (int i = 0; i <= steps; i++) {
        plotPixel((int)round(x), (int)round(y));
        x += xIncrement;
        y += yIncrement;
    }
}


void drawBresenhamLine(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    int x = x1, y = y1;

    while (true) {
        plotPixel(x, y);

        if (x == x2 && y == y2) break;

        int e2 = 2 * err;

        if (e2 > -dy) {
            err -= dy;
            x += sx;
        }

        if (e2 < dx) {
            err += dx;
            y += sy;
        }
    }
}


void drawMidpointCircle(int xc, int yc, int radius) {
    int x = 0;
    int y = radius;
    int p = 1 - radius;

    // Plot initial points in all octants
    auto plotCirclePoints = [&](int x, int y) {
        plotPixel(xc + x, yc + y);
        plotPixel(xc - x, yc + y);
        plotPixel(xc + x, yc - y);
        plotPixel(xc - x, yc - y);
        plotPixel(xc + y, yc + x);
        plotPixel(xc - y, yc + x);
        plotPixel(xc + y, yc - x);
        plotPixel(xc - y, yc - x);
        };

    plotCirclePoints(x, y);

    while (x < y) {
        x++;

        if (p < 0) {
            p = p + 2 * x + 1;
        }
        else {
            y--;
            p = p + 2 * (x - y) + 1;
        }

        plotCirclePoints(x, y);
    }
}


void drawFilledCircle(int xc, int yc, int radius) {
    int x = 0;
    int y = radius;
    int p = 1 - radius;

    auto drawHorizontalLine = [](int x1, int x2, int y) {
        glBegin(GL_LINES);
        glVertex2i(x1, y);
        glVertex2i(x2, y);
        glEnd();
        };

    auto fillCircleLines = [&](int x, int y) {
        drawHorizontalLine(xc - x, xc + x, yc + y);
        drawHorizontalLine(xc - x, xc + x, yc - y);
        drawHorizontalLine(xc - y, xc + y, yc + x);
        drawHorizontalLine(xc - y, xc + y, yc - x);
        };

    fillCircleLines(x, y);

    while (x < y) {
        x++;

        if (p < 0) {
            p = p + 2 * x + 1;
        }
        else {
            y--;
            p = p + 2 * (x - y) + 1;
        }

        fillCircleLines(x, y);
    }
}


void drawSolidCircle(int xc, int yc, int radius) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2i(xc, yc); // Center point

    int numSegments = 50; 
    for (int i = 0; i <= numSegments; i++) {
        float angle = 2.0f * 3.14159f * i / numSegments;
        float x = radius * cos(angle);
        float y = radius * sin(angle);
        glVertex2f(xc + x, yc + y);
    }

    glEnd();
}


void drawSun() {
    glPushMatrix();

    setColor(isDayMode ? SUN_YELLOW : MOON_YELLOW);
    glPointSize(2.0f);

    
    int sunX = 1000;
    int sunY = 650;
    int sunRadius = 50;

   
    drawSolidCircle(sunX, sunY, sunRadius);

   
    drawMidpointCircle(sunX, sunY, sunRadius);

    glPopMatrix();
}


void drawCloud(float x, float y, float scale) {
    glPushMatrix();

    // Apply translation for animation
    glTranslatef(cloudOffsetX, 0.0f, 0.0f);
    glTranslatef(x, y, 0.0f);
    glScalef(scale, -scale, 1.0f);

    setColor(CLOUD_WHITE);
    glPointSize(2.0f);

    drawFilledCircle(0, 0, 25);
    drawFilledCircle(30, 5, 22);
    drawFilledCircle(-25, 0, 20);
    drawFilledCircle(15, -8, 18);
    drawFilledCircle(-10, -5, 15);

    glPopMatrix();
}


void drawBalloon(float x, float y, Color balloonColor) {
    glPushMatrix();

    
    glTranslatef(x, y + balloonOffsetY, 0.0f);

    setColor(balloonColor);
    glPointSize(2.0f);

    drawFilledCircle(0, 0, 35);

    drawMidpointCircle(0, 0, 35);

    setColor(Color{ balloonColor.r * 0.7f, balloonColor.g * 0.7f, balloonColor.b * 0.7f });
    glBegin(GL_LINES);
    glVertex2i(-25, 0);
    glVertex2i(-25, -20);
    glVertex2i(0, 30);
    glVertex2i(0, -30);
    glVertex2i(25, 0);
    glVertex2i(25, -20);
    glEnd();

    
    setColor(Color{ 0.6f, 0.4f, 0.2f }); 
    glBegin(GL_QUADS);
    glVertex2i(-12, -50);
    glVertex2i(12, -50);
    glVertex2i(10, -65);
    glVertex2i(-10, -65);
    glEnd();

    
    setColor(Color{ 0.4f, 0.3f, 0.2f });
    glPointSize(1.5f);
    drawDDALine(-10, -50, -25, -35);
    drawDDALine(10, -50, 25, -35);
    drawDDALine(-10, -50, -15, -35);
    drawDDALine(10, -50, 15, -35);

    glPopMatrix();
}


void drawTree(float x, float y, float scale) {
    glPushMatrix();

    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);

    
    setColor(Color{ 0.545f, 0.271f, 0.075f }); 
    glPointSize(2.0f);

    int trunkWidth = 15;
    int trunkHeight = 60;
    int trunkX = -trunkWidth / 2;
    int trunkY = 0;

    
    drawDDALine(trunkX, trunkY, trunkX + trunkWidth, trunkY);
    drawDDALine(trunkX + trunkWidth, trunkY, trunkX + trunkWidth, trunkY + trunkHeight);
    drawDDALine(trunkX + trunkWidth, trunkY + trunkHeight, trunkX, trunkY + trunkHeight);
    drawDDALine(trunkX, trunkY + trunkHeight, trunkX, trunkY);

   
    glBegin(GL_QUADS);
    glVertex2i(trunkX, trunkY);
    glVertex2i(trunkX + trunkWidth, trunkY);
    glVertex2i(trunkX + trunkWidth, trunkY + trunkHeight);
    glVertex2i(trunkX, trunkY + trunkHeight);
    glEnd();

    
    setColor(TREE_GREEN);
    drawSolidCircle(0, trunkHeight + 30, 40);

    
    glPointSize(2.0f);
    drawMidpointCircle(0, trunkHeight + 30, 40);

    glPopMatrix();
}


void drawWindTurbine(float x, float y) {
    glPushMatrix();

    glTranslatef(x, y, 0.0f);

    
    setColor(TURBINE_WHITE);
    glPointSize(3.0f);

    int poleHeight = 200;
    drawDDALine(0, 0, 0, poleHeight);
    drawDDALine(1, 0, 1, poleHeight);
    drawDDALine(2, 0, 2, poleHeight);
    drawDDALine(-1, 0, -1, poleHeight);

    
    glBegin(GL_POLYGON);
    glVertex2f(-10, poleHeight - 5);
    glVertex2f(10, poleHeight - 5);
    glVertex2f(10, poleHeight + 15);
    glVertex2f(-10, poleHeight + 15);
    glEnd();

   
    glPushMatrix();
    glTranslatef(0.0f, poleHeight + 5, 0.0f);
    glRotatef(turbineRotationAngle, 0.0f, 0.0f, 1.0f);

    
    for (int i = 0; i < 3; i++) {
        glPushMatrix();
        glRotatef(i * 120.0f, 0.0f, 0.0f, 1.0f);

        
        glBegin(GL_TRIANGLES);
        glVertex2f(0, 0);
        glVertex2f(-5, 60);
        glVertex2f(5, 60);
        glEnd();

        
        glPointSize(1.5f);
        setColor(Color{ 0.8f, 0.8f, 0.8f });
        drawBresenhamLine(0, 0, -5, 60);
        drawBresenhamLine(-5, 60, 5, 60);
        drawBresenhamLine(5, 60, 0, 0);

        setColor(TURBINE_WHITE);

        glPopMatrix();
    }

    glPopMatrix();

   
    setColor(Color{ 0.7f, 0.7f, 0.7f });
    drawFilledCircle(0, poleHeight + 5, 8);

    glPopMatrix();
}


void drawSolarPanel(float x, float y, float tiltAngle, float shearAmount) {
    glPushMatrix();

    glTranslatef(x, y, 0.0f);
    glRotatef(tiltAngle, 0.0f, 0.0f, 1.0f);

    
    GLfloat shearMatrix[16] = {
        1.0f, shearAmount, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };
    glMultMatrixf(shearMatrix);

    int panelWidth = 60;
    int panelHeight = 40;

  
    setColor(SOLAR_BLUE);
    glPointSize(2.0f);

    
    drawDDALine(0, 0, panelWidth, 0);
    drawDDALine(panelWidth, 0, panelWidth, panelHeight);
    drawDDALine(panelWidth, panelHeight, 0, panelHeight);
    drawDDALine(0, panelHeight, 0, 0);

   
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(panelWidth, 0);
    glVertex2f(panelWidth, panelHeight);
    glVertex2f(0, panelHeight);
    glEnd();

    
    setColor(Color{ 0.1f, 0.2f, 0.3f });
    glPointSize(1.0f);

    for (int i = 1; i < 3; i++) {
        int gridX = (panelWidth / 3) * i;
        drawDDALine(gridX, 0, gridX, panelHeight);
    }

    for (int i = 1; i < 2; i++) {
        int gridY = (panelHeight / 2) * i;
        drawDDALine(0, gridY, panelWidth, gridY);
    }

    glPopMatrix();
}


void drawSolarFarm() {
    glPushMatrix();

    
    float startX = 50;
    float startY = 150;
    float spacing = 80;

    for (int row = 0; row < 2; row++) {
        for (int col = 0; col < 4; col++) {
            float x = startX + col * spacing;
            float y = startY + row * 60;
            drawSolarPanel(x, y, 15.0f, 0.15f); 
        }
    }

    glPopMatrix();
}


void drawHouse() {
    glPushMatrix();

    glTranslatef(800, 100, 0);

    int houseWidth = 150;
    int houseHeight = 100;
    int roofHeight = 60;

   
    setColor(HOUSE_BEIGE);
    glPointSize(2.0f);

    
    drawDDALine(0, 0, houseWidth, 0);
    drawDDALine(houseWidth, 0, houseWidth, houseHeight);
    drawDDALine(houseWidth, houseHeight, 0, houseHeight);
    drawDDALine(0, houseHeight, 0, 0);

    glBegin(GL_QUADS);
    glVertex2i(0, 0);
    glVertex2i(houseWidth, 0);
    glVertex2i(houseWidth, houseHeight);
    glVertex2i(0, houseHeight);
    glEnd();

    
    setColor(ROOF_TERRACOTTA);
    glPointSize(2.0f);

    int roofPeakX = houseWidth / 2;
    int roofPeakY = houseHeight + roofHeight;

    
    drawBresenhamLine(0, houseHeight, roofPeakX, roofPeakY);
    drawBresenhamLine(roofPeakX, roofPeakY, houseWidth, houseHeight);
    drawBresenhamLine(houseWidth, houseHeight, 0, houseHeight);

    
    glBegin(GL_TRIANGLES);
    glVertex2i(0, houseHeight);
    glVertex2i(roofPeakX, roofPeakY);
    glVertex2i(houseWidth, houseHeight);
    glEnd();

    
    setColor(Color{ 0.4f, 0.26f, 0.13f }); 
    glBegin(GL_QUADS);
    glVertex2i(60, 0);
    glVertex2i(90, 0);
    glVertex2i(90, 50);
    glVertex2i(60, 50);
    glEnd();

   
    setColor(Color{ 0.68f, 0.85f, 0.9f }); 
    glBegin(GL_QUADS);
    glVertex2i(20, 60);
    glVertex2i(45, 60);
    glVertex2i(45, 85);
    glVertex2i(20, 85);
    glEnd();

    
    setColor(Color{ 0.3f, 0.3f, 0.3f });
    glPointSize(2.0f);
    drawDDALine(20, 60, 45, 60);
    drawDDALine(45, 60, 45, 85);
    drawDDALine(45, 85, 20, 85);
    drawDDALine(20, 85, 20, 60);
    drawDDALine(32, 60, 32, 85); 
    drawDDALine(20, 72, 45, 72); 

   
    setColor(Color{ 0.6f, 0.3f, 0.2f }); 
    glBegin(GL_QUADS);
    glVertex2i(110, houseHeight + 20);
    glVertex2i(130, houseHeight + 20);
    glVertex2i(130, houseHeight + 50);
    glVertex2i(110, houseHeight + 50);
    glEnd();

    glPopMatrix();
}


void drawGround() {
    setColor(isDayMode ? GRASS_GREEN : NIGHT_GRASS);
    glBegin(GL_QUADS);
    glVertex2i(0, 0);
    glVertex2i(WINDOW_WIDTH, 0);
    glVertex2i(WINDOW_WIDTH, 300);
    glVertex2i(0, 300);
    glEnd();
}


void drawSky() {
    setColor(isDayMode ? SKY_BLUE : NIGHT_SKY);
    glBegin(GL_QUADS);
    glVertex2i(0, 300);
    glVertex2i(WINDOW_WIDTH, 300);
    glVertex2i(WINDOW_WIDTH, WINDOW_HEIGHT);
    glVertex2i(0, WINDOW_HEIGHT);
    glEnd();
}


void drawInstructions() {
    
    if (isDayMode) {
        glColor3f(0.0f, 0.0f, 0.0f); 
    }
    else {
        glColor3f(1.0f, 1.0f, 1.0f); 
    }

    float startX = 20;
    float startY = WINDOW_HEIGHT - 30;
    float lineHeight = 25;

    drawBitmapText("CONTROLS:", startX, startY);
    drawBitmapText("S - Start/Stop Turbines", startX, startY - lineHeight);
    drawBitmapText("D - Day/Night Mode", startX, startY - lineHeight * 2);
    drawBitmapText("C - Wind Speed", startX, startY - lineHeight * 3);
    drawBitmapText("ESC - Exit", startX, startY - lineHeight * 4);
}


void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    
    drawSky();
    drawGround();

    
    drawSun();

    
    drawCloud(200, 600, 1.0f);
    drawCloud(500, 650, 0.8f);
    drawCloud(800, 580, 1.2f);

    
    if (isDayMode) {
        drawBalloon(350, 450, BALLOON_RED);
        drawBalloon(650, 520, BALLOON_BLUE);
        drawBalloon(950, 480, BALLOON_PURPLE);
    }

    
    drawSolarFarm();

    
    drawTree(100, 50, 1.2f);
    drawTree(250, 50, 0.9f);
    drawTree(1050, 50, 1.0f);
    drawTree(1150, 50, 0.85f);

    
    drawWindTurbine(450, 50);
    drawWindTurbine(600, 50);
    drawWindTurbine(750, 50);

   
    drawHouse();

   
    drawInstructions();

    glFlush();
    glutSwapBuffers();
}


void updateAnimation(int value) {
    
    if (turbineActive) {
        turbineRotationAngle += TURBINE_ROTATION_SPEED * cloudSpeedMultiplier;
        if (turbineRotationAngle >= 360.0f) {
            turbineRotationAngle -= 360.0f;
        }
    }

    
    cloudOffsetX += 0.3f * cloudSpeedMultiplier;
    if (cloudOffsetX > WINDOW_WIDTH + 200) {
        cloudOffsetX = -200; 
    }

    
    static float balloonTime = 0.0f;
    balloonTime += 0.05f;
    balloonOffsetY = sin(balloonTime) * 20.0f; 

    
    glutPostRedisplay();

    
    glutTimerFunc(16, updateAnimation, 0);
}


void keyboard(unsigned char key, int x, int y) {
    switch (key) {
    case 's':
    case 'S':
        
        turbineActive = !turbineActive;
        std::cout << "Wind turbines: " << (turbineActive ? "RUNNING" : "STOPPED") << std::endl;
        break;

    case 'd':
    case 'D':
        
        isDayMode = !isDayMode;
        std::cout << "Mode: " << (isDayMode ? "DAY" : "NIGHT") << std::endl;
        break;

    case 'c':
    case 'C':
        
        cloudSpeedMultiplier += 1.0f;
        if (cloudSpeedMultiplier > 3.0f) {
            cloudSpeedMultiplier = 1.0f;
        }
        std::cout << "Speed multiplier: " << cloudSpeedMultiplier << "x" << std::endl;
        break;

    case 27: 
        exit(0);
        break;
    }

    glutPostRedisplay();
}


void init() {
    
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

   
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    
    glEnable(GL_POINT_SMOOTH);
    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);

    
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

    
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}



int main(int argc, char** argv) {
   
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Green Energy City Scene - Computer Graphics Lab");

    
    init();

    
    glutDisplayFunc(display);
    glutTimerFunc(16, updateAnimation, 0);
    glutKeyboardFunc(keyboard); 

    
    std::cout << "==================================" << std::endl;
    std::cout << "Green Energy City Scene" << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << "Features:" << std::endl;
    std::cout << "- Rotating wind turbines" << std::endl;
    std::cout << "- Moving clouds" << std::endl;
    std::cout << "- Solar panel farm" << std::endl;
    std::cout << "- Eco-house with terracotta roof" << std::endl;
    std::cout << "- Hot air balloons" << std::endl;
    std::cout << "- Trees and greenery" << std::endl;
    std::cout << "\nAlgorithms Used:" << std::endl;
    std::cout << "- DDA Line Algorithm" << std::endl;
    std::cout << "- Bresenham Line Algorithm" << std::endl;
    std::cout << "- Midpoint Circle Algorithm" << std::endl;
    std::cout << "\nTransformations Used:" << std::endl;
    std::cout << "- Translation, Rotation, Scaling, Shearing" << std::endl;
    std::cout << "\n=== INTERACTIVE CONTROLS ===" << std::endl;
    std::cout << "Press 'S' - Start/Stop wind turbines" << std::endl;
    std::cout << "Press 'D' - Toggle Day/Night mode" << std::endl;
    std::cout << "Press 'C' - Speed up clouds (1x/2x/3x)" << std::endl;
    std::cout << "Press 'ESC' - Exit program" << std::endl;
    std::cout << "==================================" << std::endl;

   
    glutMainLoop();

    return 0;
}
