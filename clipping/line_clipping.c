#include <GL/glut.h>
#include <stdio.h>

float x1_, y1_, x2_, y2_;        // line endpoints
float xmin = 50, ymin = 50;
float xmax = 150, ymax = 150;    // clipping window

// Region codes
#define INSIDE 0
#define LEFT   1    // LEFT Code: 0001
#define RIGHT  2    // RIGHT Code: 0010
#define BOTTOM 4    // BOTTOM Code: 0100
#define TOP    8    // TOP Code: 1000

int computeCode(float x, float y) {
    int code = INSIDE;

    if (x < xmin)       code |= LEFT;        // If less then x_min then code is left
    else if (x > xmax)  code |= RIGHT;       // If greater than x_max then code is right
    if (y < ymin)       code |= BOTTOM;      // If less than y_min then code is bottom
    else if (y > ymax)  code |= TOP;         // If greater than y_max then code is top

    return code;
}

void cohenSutherland() {
    float x1 = x1_, y1 = y1_, x2 = x2_, y2 = y2_;
    int code1 = computeCode(x1, y1);            // Find code for both the points
    int code2 = computeCode(x2, y2);
    int accept = 0;

    while (1) {
        if (code1 == 0 && code2 == 0) {         // If both points are inside then accept the line
            accept = 1;    // trivial accept
            break;
        }
        else if (code1 & code2) {               // If both points are outside then reject the line
            break;         // trivial reject
        }
        else {
            // Decide which endpoint is outside
            int outcode = code1 ? code1 : code2;        // If code 1 is not zero then ouside point is code 1 otherwise code 2
            float x, y;

            float m = (y2 - y1) / (x2 - x1);           // Find slope of line

            if (outcode & TOP) {                // BIT WISE AND OPERATION don't use == it is if outside point is at top
                x = x1 + (1/m) * (ymax - y1);          // Using the slope formula u can find the intersection points by substituting
                y = ymax;
            }
            else if (outcode & BOTTOM) {            // so on for other situations
                x = x1 + (1/m) * (ymin - y1);
                y = ymin;
            }
            else if (outcode & RIGHT) {
                y = y1 + m * (xmax - x1);
                x = xmax;
            }
            else if (outcode & LEFT) {
                y = y1 + m * (xmin - x1);
                x = xmin;
            }

            // Replace the clipped endpoint
            if (outcode == code1) {
                x1 = x; y1 = y;
                code1 = computeCode(x1, y1);
            } else {
                x2 = x; y2 = y;
                code2 = computeCode(x2, y2);
            }
        }
    }

    glClear(GL_COLOR_BUFFER_BIT);

    // Draw clipping window
    glColor3f(0, 1, 0);
    glBegin(GL_LINE_LOOP);
    glVertex2f(xmin, ymin);
    glVertex2f(xmin, ymax);
    glVertex2f(xmax, ymax);
    glVertex2f(xmax, ymin);
    glEnd();

    // Original line (yellow)
    glColor3f(1, 1, 0);
    glBegin(GL_LINES);
    glVertex2f(x1_, y1_);
    glVertex2f(x2_, y2_);
    glEnd();

    // Draw clipped line (magenta)
    if (accept) {
        glColor3f(1, 0, 1);
        glBegin(GL_LINES);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
        glEnd();
    }

    glFlush();
}

void init() {
    glClearColor(0, 0, 0, 1);
    gluOrtho2D(0, 300, 0, 300);
}

int main(int argc, char** argv) {
    printf("Enter x1 y1 x2 y2: ");
    scanf("%f %f %f %f", &x1_, &y1_, &x2_, &y2_);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Cohen-Sutherland Line Clipping");

    init();
    glutDisplayFunc(cohenSutherland);
    glutMainLoop();
    return 0;
}
