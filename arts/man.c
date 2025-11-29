// Drawing a man using dda and midpoint circle!!
#include<GL/glut.h>
#include<stdio.h>
#include<math.h>

int cx, cy;
int head_radius;

void init(){
    glClearColor(0,0,0,1);
    glColor3f(1.0,0.0,0.0);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0,500.0,0.0,500.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


void drawPixel(int x, int y){
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

void drawCirclePoints(int x, int y){
    
    drawPixel(cx + x, cy + y);
    drawPixel(cx + x, cy - y);
    drawPixel(cx - x, cy + y);
    drawPixel(cx - x, cy - y);

    drawPixel(cx + y, cy + x);
    drawPixel(cx + y, cy - x);
    drawPixel(cx - y, cy + x);
    drawPixel(cx - y, cy - x);
}

void drawMidpointCircle(int r){
    int p = 1 - r;     //Initial Decision Parameter
    
    int x = 0;
    int y = r;

    drawCirclePoints(x, y);

    while(x < y){
        x++;
        if (p < 0){
            p = p + (2 * x) + 1;
        } else {
            y--;
            p = p + (2 * x) + 1 - (2 * y);
        }
        drawCirclePoints(x, y);
    }

    glFlush();
}

void drawDDALine(int x1, int y1, int x2, int y2){
    int dx = x2 - x1;
    int dy = y2 - y1;
    float steps;
    float x_inc, y_inc;

    if (fabs(dx) > fabs(dy)){
        steps = fabs(dx);
    }else{
        steps = fabs(dy);
    }

    x_inc = dx / steps;
    y_inc = dy / steps;

    float x = x1;
    float y = y1;

    for (int i = 0; i <= steps; i++){
        drawPixel(round(x), round(y));
        x += x_inc;
        y += y_inc;
    }

    glFlush();
}

void drawMan(){
    cx = 250;
    cy = 300;
    head_radius = 50;

    // Draw Head
    drawMidpointCircle(head_radius);

    // Draw Torso
    drawDDALine(250,250,250,150);

    // Draw Hands
    drawDDALine(250, 230, 200, 200);
    drawDDALine(250, 230, 300, 200);

    // Draw Legs
    drawDDALine(250, 150, 200, 100);
    drawDDALine(250, 150, 300, 100);

    glFlush();

}

int main(int argc, char **argv){
    printf("Drawing the Manliest Man you have ever seen!");

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_SINGLE);
    glutInitWindowPosition(200,200);
    glutInitWindowSize(500,500);
    glutCreateWindow("MAN");
    init();
    glutDisplayFunc(drawMan);
    glutMainLoop();
}