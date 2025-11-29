#include<stdio.h>
#include<GL/glut.h>
#include<math.h>

int x_1, y_1, x_2, y_2, x_3, y_3, x_4, y_4;

void init(){
    glClearColor(0,0,0,1);
    glColor3f(1,0,0);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0,500.0,0.0,600.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    

}

void drawPixel(int x, int y){
    glBegin(GL_POINTS);
    glVertex2i(x,y);
    glEnd();
}


void draw_dda_line(int x1, int y1, int x2, int y2){
    int dx, dy;
    float x_inc, y_inc;
    int steps;
    dx = x2 - x1;
    dy = y2 - y1;

    if (fabs(dx) > fabs(dy)){
        steps = fabs(dx);
    }else {
        steps = fabs(dy);
    }

    x_inc = dx / steps;
    y_inc = dy / steps;

    float x = x1;
    float y = y1;

    for (int i = 0; i<steps; i++){
        drawPixel(round(x), round(y));
        x = x + x_inc;
        y = y + y_inc;
    }
    glFlush();
}

void draw_square(){
    glClear(GL_COLOR_BUFFER_BIT);
    draw_dda_line(x_1,y_1,x_2,y_2);
    draw_dda_line(x_2,y_2,x_3,y_3);
    draw_dda_line(x_3,y_3,x_4,y_4);
    draw_dda_line(x_4,y_4,x_1,y_1);
    glFlush();
}


int main(int argc, char** argv){
    int ch;
    
    
    printf("Drawing Square using DDA algorithm");
    printf("Enter 0 to enter custom coordinates or enter 1 to use default coordinates: ");
    
    scanf("%d", &ch);

    if (ch == 0){
        printf("Enter the coordinates of the square below:\n");
        printf("Enter Point 1 x1 and y1: \n");
        scanf("%d %d", &x_1, &y_1);

        printf("Enter Point 2 x2 and y2: \n");
        scanf("%d %d", &x_2, &y_2);

        printf("Enter Point 3 x3 and y3: \n");
        scanf("%d %d", &x_3, &y_3);

        printf("Enter Point 4 x4 and y4: \n");
        scanf("%d %d", &x_4, &y_4);
    } else {
        x_1 = 50, y_1 = 50;
        x_2 = 50, y_2 = 100;
        x_3 = 100, y_3 = 100;
        x_4 = 100, y_4 = 50;
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_SINGLE);
    glutInitWindowSize(500, 600);
    glutInitWindowPosition(200,200);
    glutCreateWindow("DDA Square");
    init();
    glutDisplayFunc(draw_square);
    glutMainLoop();
    
    return 0;
}