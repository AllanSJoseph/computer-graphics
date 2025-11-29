#include<GL/glut.h>
#include<stdlib.h>

float boatX = 0.7;
float boatY = -0.1;
float boatZ = -1.0;

void drawWater(){
    float x1 = -0.9;
    float x2 = -0.85;
    float y = -0.1;

    int i, j;

    glColor3f(0.0,0.0,1.0);
    glBegin(GL_LINES);
    for (i=0; i<50; i++){
        for (j=0; j< 20; j++){
            glVertex2f(x1, y);
            glVertex2f(x2, y);
            x1 += 0.09;
            x2 += 0.09;
        }
        y -= 0.02;
        x1 = -0.9;
        x2 = -0.85;
    }

    glEnd();
    glFlush();
}

void drawBoat(){
    glColor3f(1.0,0.0,0.0);
    glTranslatef(boatX, boatY, boatZ);
    glBegin(GL_POLYGON);
        glVertex2f(0.0,0.0);
        glVertex2f(0.1,0.0);
        glVertex2f(0.2,0.1);
        glVertex2f(-0.1,0.1);
    glEnd();

    glTranslatef(0.1,0.2,0.0);

    glutSolidSphere(0.03,100,10);

    glTranslatef(-0.04,-0.14,0.0);

    //Man Triangle
    glBegin(GL_POLYGON);
        glVertex2f(0.0,0.0);
        glVertex2f(0.05,0.0);
        glVertex2f(0.05,0.17);
    glEnd();

    glFlush();


}


void handle_key_press(int key, int x, int y){
    if (key == GLUT_KEY_LEFT) boatX -= 0.01;
    if (key == GLUT_KEY_RIGHT) boatX += 0.01;

    glutPostRedisplay();
}


void drawScene(){
    glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    drawWater();
    drawBoat();
    glutSwapBuffers();
}

void init(){
    glEnable(GL_DEPTH_TEST);
}


int main(int argc, char **argv){
    
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DEPTH | GLUT_DOUBLE);
    glutInitWindowSize(500,500);
    glutInitWindowPosition(200,200);
    glutCreateWindow("Boat");
    init();
    glutDisplayFunc(drawScene);
    glutSpecialFunc(handle_key_press);

    glutMainLoop();
    
    return 0;
}