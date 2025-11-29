#include<GL/glut.h>

void MyInit(){
    glClearColor(0,0,0,1);
    glColor3f(1,0,0);
}


void Draw(){
  glClear(GL_COLOR_BUFFER_BIT);

  glBegin(GL_POLYGON);

  glVertex2f(-0.5,0.5);
  glVertex2f(0.5,0.5);
  glVertex2f(0.5,-0.5);
  glVertex2f(-0.5,-0.5);

  glEnd();


  glFlush();
}

int main(int argc, char **argv){

    glutInit(&argc, argv);

    glutInitWindowPosition(200,200);

    glutInitWindowSize(500,500);

    glutInitDisplayMode(GLUT_RGB | GLUT_SINGLE);

    glutCreateWindow("Basic OpenGL Program");

    MyInit();

    glutDisplayFunc(Draw);

    glutMainLoop();

    return 0;
}