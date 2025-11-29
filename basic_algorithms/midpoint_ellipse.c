#include<GL/glut.h>
#include<math.h>
#include<stdio.h>

int xc, yc; //Center of Ellipse
int a, b; //Radius in x direction and y direction

void init(){
    glClearColor(0,0,0,1);
    glColor3f(1.0,0.0,0.0);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,500,0,500);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


void drawPixel(int x, int y){
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

void drawEllipseCoordinates(int x, int y){
    drawPixel(xc + x, yc + y);
    drawPixel(xc + x, yc - y);
    drawPixel(xc - x, yc + y);
    drawPixel(xc - x,yc - y);
}

void draw_ellipse(){
    int a2 = a * a;
    int b2 = b * b;

    // Region 1 Calculation
    int p1 = b2 - (a2 * b) + ((1/4)*a2);

    int x = 0;
    int y = b;

    do {
        if (p1<0){
            x += 1;
            p1 = p1 + (2 * b2 * x) + b2;
        } else{
            x += 1; y--;
            p1 = p1 + (2 * b2 * x) - (2 * a2 * y) + b2;
        }
        drawEllipseCoordinates(x, y);
    }while (b2*x < a2*y);

    glFlush();

    //Region 2 Calculation

    int p2 = (b2 * ((x + (1 / 2)) * (x + (1 / 2)))) + (a2 * ((y - 1) * (y - 1))) - (a2 * b2);

    do {
        if (p2 > 0){
            y--;
            p2 = p2 - (2 * a2 * y) + a2;
        }else {
            x += 1;
            y -= 1;
            p2 = p2 + (2 * b2 * x) - (2 * a2 * y) + a2;
        }
        drawEllipseCoordinates(x,y);
    }while(y>=0);

    glFlush();

}


int main(int argc, char **argv){

    printf("Enter the center coodinates: ");
    scanf("%d %d",&xc, &yc);

    printf("Enter the radiuses a and b: ");
    scanf("%d %d", &a, &b);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowPosition(200,200);
    glutInitWindowSize(500,500);
    glutCreateWindow("Midpoint Ellipse Algorithm");
    init();
    glutDisplayFunc(draw_ellipse);
    glutMainLoop();

    return 0;
}