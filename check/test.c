#include<stdio.h>
#include<GL/glut.h>
#include<math.h>

void drawPixel(int x, int y) {
  glBegin(GL_POINTS);
  glVertex2i(x,y);
  glEnd();
}

void test(){
  glClear(GL_COLOR_BUFFER_BIT);
  glColor3f(1.0, 1.0, 1.0);

  drawPixel(50,50);
  drawPixel(60,60);
}


void init(){
  glClearColor(0.0,0.0,0.0,1.0);
  glColor3f(1.0,1.0,1.0);
  glPointSize(5.0);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluOrtho2D(0,500,0,500);
}

int main(int argc, char** argv){
  printf("Initialising Testing OpenGL");
  
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
  glutInitWindowSize(500,500);
  glutInitWindowPosition(100,100);
  glutCreateWindow("Test File");
  init();
  glutDisplayFunc(test);
  glutMainLoop();

  return 0;
}
