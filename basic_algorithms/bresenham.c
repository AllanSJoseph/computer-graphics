#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int x1_, y1_, x2_, y2_;

void drawPixel(int x, int y) {
    glVertex2i(x, y);
}

void bresenhamLine() {
    int dx = abs(x2_ - x1_);
    int dy = abs(y2_ - y1_);
    int sx = (x2_ >= x1_) ? 1 : -1;  // step direction in x
    int sy = (y2_ >= y1_) ? 1 : -1;  // step direction in y

    int x = x1_;
    int y = y1_;

    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1.0, 1.0, 1.0);
    glBegin(GL_POINTS);

    if (dy <= dx) {
        int p = 2 * dy - dx;
        for (int i = 0; i <= dx; i++) {
            drawPixel(x, y);
            x += sx;
            if (p < 0) {
                p += 2 * dy;
            } else {
                y += sy;
                p += 2 * (dy - dx);
            }
        }
    } else {
        int p = 2 * dx - dy;
        for (int i = 0; i <= dy; i++) {
            drawPixel(x, y);
            y += sy;
            if (p < 0) {
                p += 2 * dx;
            } else {
                x += sx;
                p += 2 * (dx - dy);
            }
        }
    }

    glEnd();
    glFlush();
}

void init() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glColor3f(1.0, 1.0, 1.0);
    glPointSize(2.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);
}

int main(int argc, char** argv) {
    printf("Enter x1 y1: ");
    scanf("%d %d", &x1_, &y1_);
    printf("Enter x2 y2: ");
    scanf("%d %d", &x2_, &y2_);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Bresenham's Line Drawing Algorithm");
    init();
    glutDisplayFunc(bresenhamLine);
    glutMainLoop();

    return 0;
}
