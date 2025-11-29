#include<GL/glut.h>

float carX = 0.8;
float carY = -0.7;
float carZ = -1.0;

static int left_flag = 1;
static int right_flag = 1;

void drawCar(){
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.0,0.0,1.0);
    glTranslatef(carX, carY, carZ);
    
    glBegin(GL_POLYGON);
        glVertex2f(-0.2, 0.0);
        glVertex2f(0.2, 0.0);
        glVertex2f(0.1, 0.2);
        glVertex2f(-0.05, 0.2);
        glVertex2f(-0.1, 0.1);
        glVertex2f(-0.2, 0.1);
    glEnd();
    glFlush();

    glColor3f(1.0,0.0,0.0);
    glTranslatef(-0.1, 0.0, 0.0);
    glutSolidSphere(0.05, 100, 10);
    
    glColor3f(1.0,1.0,0.0);
    glTranslatef(0.2,0.0,0.0);
    glutSolidSphere(0.05,100,10);


}

void handle_key_press(int key, int x, int y){
    if (key == GLUT_KEY_LEFT) carX -= 0.01;
    if (key == GLUT_KEY_RIGHT) carX += 0.01;

    glutPostRedisplay();
}

void drawScene(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    drawCar();
    glutSwapBuffers();
}

void init(){
    glEnable(GL_DEPTH_TEST);
}


int main(int argc, char **argv){
    
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DEPTH | GLUT_RGB | GLUT_DOUBLE);
    glutInitWindowPosition(200,200);
    glutInitWindowSize(500,500);
    glutCreateWindow("Car");
    init();
    glutDisplayFunc(drawScene);
    glutSpecialFunc(handle_key_press);
    glutMainLoop();
    
    return 0;
}