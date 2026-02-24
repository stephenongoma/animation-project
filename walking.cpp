#include <GL/glut.h>
#include <cmath>

// Animation frame counter
float frame = 0;

// Window dimensions
const int WIDTH = 1000;
const int HEIGHT = 600;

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

void drawStickFigure() {
    // Scale factor to make figure smaller
    float scale = 0.5f;
    
    // Walking parameters - nice moderate speed
    float x_pos = fmod(frame * 0.02f, 10.0f) - 5.0f;  // Moderate speed
    float walk_cycle = frame * 0.03f;  // Moderate walking animation
    
    // Limb angles
    float left_leg_angle = 30.0f * sin(walk_cycle);
    float right_leg_angle = 30.0f * sin(walk_cycle + 3.1415926f);
    float left_arm_angle = 25.0f * sin(walk_cycle + 3.1415926f);
    float right_arm_angle = 25.0f * sin(walk_cycle);
    
    // Body bounce
    float body_bounce = 0.1f * scale * fabs(sin(walk_cycle * 2.0f));
    
    // Body positions - visible with ground line showing
    float base_y = -1.0f;  // Ground level (ground line visible)
    float body_height = base_y + 1.5f * scale + body_bounce;
    float head_y = body_height + 0.3f * scale;
    float shoulder_y = body_height - 0.2f * scale;
    float hip_y = body_height - 0.8f * scale;
    
    // Head (circle) - Peach color
    glColor3f(1.0f, 0.85f, 0.73f);
    drawCircle(x_pos, head_y, 0.25f * scale);
    
    // Head outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    drawCircleOutline(x_pos, head_y, 0.25f * scale);
    
    // Eyes
    glColor3f(0.0f, 0.0f, 0.0f);
    drawCircle(x_pos - 0.08f * scale, head_y + 0.08f * scale, 0.04f * scale);
    drawCircle(x_pos + 0.08f * scale, head_y + 0.08f * scale, 0.04f * scale);
    
    // Smile (arc approximation)
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 10; i++) {
        float t = (float)i / 10.0f;
        float smile_x = x_pos + (t - 0.5f) * 0.2f * scale;
        float smile_y = head_y - 0.08f * scale - 0.05f * scale * (1.0f - 4.0f * (t - 0.5f) * (t - 0.5f));
        glVertex2f(smile_x, smile_y);
    }
    glEnd();
    
    // Body (torso)
    glColor3f(0.0f, 0.0f, 1.0f);
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    glVertex2f(x_pos, head_y - 0.25f * scale);
    glVertex2f(x_pos, hip_y);
    glEnd();
    
    // Left arm
    float left_arm_rad = left_arm_angle * 3.1415926f / 180.0f;
    float left_shoulder_x = x_pos - 0.1f * scale;
    float left_hand_x = left_shoulder_x + 0.6f * scale * sin(left_arm_rad);
    float left_hand_y = shoulder_y - 0.6f * scale * cos(left_arm_rad);
    
    glColor3f(0.0f, 0.0f, 1.0f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(left_shoulder_x, shoulder_y);
    glVertex2f(left_hand_x, left_hand_y);
    glEnd();
    
    // Right arm
    float right_arm_rad = right_arm_angle * 3.1415926f / 180.0f;
    float right_shoulder_x = x_pos + 0.1f * scale;
    float right_hand_x = right_shoulder_x + 0.6f * scale * sin(right_arm_rad);
    float right_hand_y = shoulder_y - 0.6f * scale * cos(right_arm_rad);
    
    glBegin(GL_LINES);
    glVertex2f(right_shoulder_x, shoulder_y);
    glVertex2f(right_hand_x, right_hand_y);
    glEnd();
    
    // Left leg
    float left_leg_rad = left_leg_angle * 3.1415926f / 180.0f;
    float left_hip_x = x_pos - 0.05f * scale;
    float left_knee_x = left_hip_x + 0.4f * scale * sin(left_leg_rad);
    float left_knee_y = hip_y - 0.5f * scale;
    float left_foot_x = left_knee_x + 0.2f * scale * sin(left_leg_rad * 0.5f);
    float left_foot_y = base_y;
    
    glBegin(GL_LINES);
    glVertex2f(left_hip_x, hip_y);
    glVertex2f(left_knee_x, left_knee_y);
    glEnd();
    
    glBegin(GL_LINES);
    glVertex2f(left_knee_x, left_knee_y);
    glVertex2f(left_foot_x, left_foot_y);
    glEnd();
    
    // Right leg
    float right_leg_rad = right_leg_angle * 3.1415926f / 180.0f;
    float right_hip_x = x_pos + 0.05f * scale;
    float right_knee_x = right_hip_x + 0.4f * scale * sin(right_leg_rad);
    float right_knee_y = hip_y - 0.5f * scale;
    float right_foot_x = right_knee_x + 0.2f * scale * sin(right_leg_rad * 0.5f);
    float right_foot_y = base_y;
    
    glBegin(GL_LINES);
    glVertex2f(right_hip_x, hip_y);
    glVertex2f(right_knee_x, right_knee_y);
    glEnd();
    
    glBegin(GL_LINES);
    glVertex2f(right_knee_x, right_knee_y);
    glVertex2f(right_foot_x, right_foot_y);
    glEnd();
    
    // Feet (circles)
    glColor3f(1.0f, 0.0f, 0.0f);
    drawCircle(left_foot_x, left_foot_y, 0.08f * scale);
    drawCircle(right_foot_x, right_foot_y, 0.08f * scale);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    
    // Draw ground line
    glColor3f(0.55f, 0.27f, 0.07f);  // Brown
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(-10.0f, -1.0f);
    glVertex2f(10.0f, -1.0f);
    glEnd();
    
    drawStickFigure();
    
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
    gluOrtho2D(-8.0, 8.0, -4.0, 4.0); // Wider view to see the walking figure
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("Walking Stick Figure - OpenGL");
    
    init();
    
    glutDisplayFunc(display);
    glutTimerFunc(0, timer, 0);
    
    glutMainLoop();
    return 0;
}