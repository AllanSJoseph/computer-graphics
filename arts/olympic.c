#include<GL/glut.h>
#include<stdio.h>
#include<stdlib.h>


void plotPoints(int xc, int yc, int x, int y){
    glBegin(GL_POINTS);
    glVertex2i(xc + x, yc + y);
    glVertex2i(xc - x, yc + y);
    glVertex2i(xc + x, yc - y);
    glVertex2i(xc - x, yc - y);

    glVertex2i(xc + y, yc + x);
    glVertex2i(xc - y, yc + x);
    glVertex2i(xc + y, yc - x);
    glVertex2i(xc - y, yc - x);
    glEnd();
}


void drawCircle(int xcenter, int ycenter, int radius){
    // Midpoint Circle Algorithm

    int x = 0;
    int y = radius;
    int p = 1 - radius;

    // glColor3f(0.0,0.0,0.0);

    plotPoints(xcenter, ycenter, x, y);

    while (x < y) {
        x++;
        if (p < 0) {
            p += (2 * x) + 1;
        } else {
            y--;
            p += 2 * (x - y) + 1;
        }
        plotPoints(xcenter, ycenter, x,y);
    }

}

void Olympic(){
    glClear(GL_COLOR_BUFFER_BIT);

    //Top-left Circle
    glColor3f(0.0,1.0,1.0);
    drawCircle(140,250,50);

    //Bottom-left Circle
    glColor3f(1.0,1.0,0.0);
    drawCircle(195,200,50);

    //Top-middle Circle
    glColor3f(0.0,0.0,0.0);
    drawCircle(250, 250, 50);
    
    //Bottom-right circle
    glColor3f(0.0,1.0,0.0);
    drawCircle(305,200,50);

    //Top-right circle
    glColor3f(1.0,0.0,0.0);
    drawCircle(360,250,50);
    

    glFlush();
}

void init(){
    glClearColor(0.8f,0.8f,0.8f,1.0f);
    glPointSize(3.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,500,0,500);
}

int main(int argc, char ** argv) {
    printf("Olympics");

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100,100);
    glutCreateWindow("Olympics Logo");
    init();
    glutDisplayFunc(Olympic);
    glutMainLoop();

    return 0;
}
