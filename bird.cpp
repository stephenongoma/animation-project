#include <GL/glut.h>
#include <cmath>

// Animation frame counter
float frame = 0;

// Window dimensions
const int WIDTH = 800;
const int HEIGHT = 600;

// Function to draw a filled circle
void drawCircle(float cx, float cy, float r, int segments = 50) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segments; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(segments);
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}

// Function to draw a circle outline
void drawCircleOutline(float cx, float cy, float r, int segments = 50) {
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < segments; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(segments);
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}

// Function to draw an ellipse
void drawEllipse(float cx, float cy, float rx, float ry, int segments = 50) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segments; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(segments);
        float x = rx * cosf(theta);
        float y = ry * sinf(theta);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}

void drawBird() {
    // Wing flapping angle
    float wingAngle = 45.0f * sin(frame * 0.1f);
    float wingRad = wingAngle * 3.1415926f / 180.0f;
    
    // Center position
    float cx = 0.0f;
    float cy = 0.0f;
    
    // Scale factor to make bird smaller
    float scale = 0.4f;
    
    // Body (ellipse) - Sky blue
    glColor3f(0.53f, 0.81f, 0.92f);
    drawEllipse(cx, cy, 0.8f * scale, 0.5f * scale);
    
    // Body outline - Navy
    glColor3f(0.0f, 0.0f, 0.5f);
    glLineWidth(2.0f);
    drawCircleOutline(cx, cy, 0.8f * scale);
    
    // Head (circle) - Light blue
    glColor3f(0.68f, 0.85f, 0.90f);
    drawCircle(cx + 0.9f * scale, cy + 0.3f * scale, 0.4f * scale);
    
    // Head outline
    glColor3f(0.0f, 0.0f, 0.5f);
    glLineWidth(2.0f);
    drawCircleOutline(cx + 0.9f * scale, cy + 0.3f * scale, 0.4f * scale);
    
    // Eye
    glColor3f(0.0f, 0.0f, 0.0f);
    drawCircle(cx + 1.1f * scale, cy + 0.4f * scale, 0.06f * scale);
    
    // Beak (triangle) - Orange
    glColor3f(1.0f, 0.65f, 0.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(cx + 1.3f * scale, cy + 0.3f * scale);
    glVertex2f(cx + 1.8f * scale, cy + 0.3f * scale);
    glVertex2f(cx + 1.3f * scale, cy + 0.15f * scale);
    glEnd();
    
    // Left wing
    float leftWingTipX = cx - 2.5f * scale * cos(wingRad);
    float leftWingTipY = cy + 1.5f * scale * sin(wingRad);
    
    glColor3f(0.0f, 0.75f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2f(cx - 0.8f * scale, cy);
    glVertex2f(cx - 1.0f * scale, cy + 0.5f * scale * sin(wingRad));
    glVertex2f(leftWingTipX, leftWingTipY);
    glVertex2f(cx - 0.8f * scale, cy + 0.2f * scale);
    glEnd();
    
    // Left wing outline
    glColor3f(0.0f, 0.0f, 0.5f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(cx - 0.8f * scale, cy);
    glVertex2f(cx - 1.0f * scale, cy + 0.5f * scale * sin(wingRad));
    glVertex2f(leftWingTipX, leftWingTipY);
    glVertex2f(cx - 0.8f * scale, cy + 0.2f * scale);
    glEnd();
    
    // Right wing
    float rightWingTipX = cx + 2.5f * scale * cos(wingRad);
    float rightWingTipY = cy + 1.5f * scale * sin(wingRad);
    
    glColor3f(0.0f, 0.75f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2f(cx + 0.8f * scale, cy);
    glVertex2f(cx + 1.0f * scale, cy + 0.5f * scale * sin(wingRad));
    glVertex2f(rightWingTipX, rightWingTipY);
    glVertex2f(cx + 0.8f * scale, cy + 0.2f * scale);
    glEnd();
    
    // Right wing outline
    glColor3f(0.0f, 0.0f, 0.5f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(cx + 0.8f * scale, cy);
    glVertex2f(cx + 1.0f * scale, cy + 0.5f * scale * sin(wingRad));
    glVertex2f(rightWingTipX, rightWingTipY);
    glVertex2f(cx + 0.8f * scale, cy + 0.2f * scale);
    glEnd();
    
    // Tail
    glColor3f(0.27f, 0.51f, 0.71f);
    glBegin(GL_TRIANGLES);
    glVertex2f(cx - 0.8f * scale, cy);
    glVertex2f(cx - 1.4f * scale, cy - 0.3f * scale);
    glVertex2f(cx - 1.4f * scale, cy + 0.3f * scale);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    
    drawBird();
    
    glutSwapBuffers();
}

void timer(int value) {
    frame += 1.0f;
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); // ~60 FPS
}

void init() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // White background
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-6.0, 6.0, -4.0, 4.0); // Set coordinate system - wider view
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("Flapping Bird - OpenGL");
    
    init();
    
    glutDisplayFunc(display);
    glutTimerFunc(0, timer, 0);
    
    glutMainLoop();
    return 0;
}