#include<stdio.h>
#include<GL/glut.h>
#include<math.h>

float x1_, y1_, x2_, y2_;

void drawPixel(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

void dda() {
    int dx = x2_ - x1_;
    int dy = y2_ - y1_;
    float steps = fabs(dx) > fabs(dy) ? fabs(dx) : fabs(dy);
    
    float xIncrement = dx / steps;
    float yIncrement = dy / steps;

    float x = x1_;
    float y = y1_;

    for (int i = 0; i <= steps; i++) {
        drawPixel(round(x), round(y));
        x += xIncrement;
        y += yIncrement;
    }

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
    printf("Initialising DDA Line Drawing Algorithm\n");

    printf("Enter coordinates for starting point (x1, y1): \n");
    scanf("%f %f", &x1_, &y1_);
    printf("Enter coordinates for ending point (x2, y2): \n");
    scanf("%f %f", &x2_, &y2_);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("DDA Line Drawing Algorithm");
    init();
    glutDisplayFunc(dda);
    glutMainLoop();

    return 0;
}
