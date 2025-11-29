#include<GL/glut.h>
#include<stdlib.h>
#include<stdio.h>

// Clipping Window Coordinates
int x_min = 0 , y_min = 0 , x_max = 100 , y_max = 100;

// Polygon Coordinate Storage
int poly_x[10], poly_y[10];
int cpoly_x[20], cpoly_y[20];
int sides, c_sides, i, ch;


void init(){
    glClear(GL_COLOR_BUFFER_BIT);
    glClearColor(0,0,0,1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-250.0, 250.0, -250.0, 250.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void input_coordinates(){
    printf("Enter the number of vertices of polygon: ");
    scanf("%d", &sides);

    printf("Enter the coordinates below (should be values between -250 and 250)\n");
    for (i = 0; i<sides; i++){
        printf("Enter vertice x%d y%d: \n", i+1, i+1);
        scanf("%d %d", &poly_x[i], &poly_y[i]);
    }
}

void draw_clipping_window(){
    glColor3f(1.0,1.0,1.0);
    glPointSize(2.0);
    glBegin(GL_LINE_LOOP);
        glVertex2i(x_min, y_min);
        glVertex2i(x_max, y_min);
        glVertex2i(x_max, y_max);
        glVertex2i(x_min, y_max);
    glEnd();
    glFlush();
}

void draw_polygon(){
    glColor3f(1.0,0.0,0.0);
    glPointSize(1.0);
    glBegin(GL_LINE_LOOP);
    for (i = 0; i < sides; i++){
        glVertex2i(poly_x[i], poly_y[i]);
    }
    glEnd();
    glFlush();
}

void draw_clipped_polygon(){
    glColor3f(0.0,1.0,0.0);
    glPointSize(1.0);
    glBegin(GL_LINE_LOOP);
    for (i = 0; i < c_sides; i++){
        glVertex2i(cpoly_x[i], cpoly_y[i]);
    }
    glEnd();
    glFlush();
}


void perform_clipping(){
    c_sides = 0;
    for (i = 0; i < sides; i++){
        if (poly_x[i] <= x_max && poly_x[i] >= x_min && poly_y[i] <= y_max && poly_y[i] >= y_min){
            cpoly_x[c_sides] = poly_x[i];
            cpoly_y[c_sides] = poly_y[i];
            c_sides++;
        } else if (poly_x[i] <= x_max && poly_x[i] >= x_min && poly_y[i] > y_max) {
            cpoly_x[c_sides] = poly_x[i];
            cpoly_y[c_sides] = y_max;
            c_sides++;
        } else if (poly_x[i] <= x_max && poly_x[i] >= x_min && poly_y[i] < y_min) {
            cpoly_x[c_sides] = poly_x[i];
            cpoly_y[c_sides] = y_min;
            c_sides++;
        } else if (poly_x[i] > x_max && poly_y[i] <= y_max && poly_y[i] >= y_min) {
            cpoly_x[c_sides] = x_max;
            cpoly_y[c_sides] = poly_y[i];
            c_sides++;
        } else if (poly_x[i] < x_min && poly_y[i] <= y_max && poly_y[i] >= y_min) {
            cpoly_x[c_sides] = x_min;
            cpoly_y[c_sides] = poly_y[i];
            c_sides++;
        } else if(poly_x[i] > x_max && poly_y[i] > y_max) {
            cpoly_x[c_sides] = x_max;
            cpoly_y[c_sides] = y_max;
            c_sides++;
        } else {
            cpoly_x[c_sides] = x_min;
            cpoly_y[c_sides] = y_min;
            c_sides++;
        }
    }
}


void display_func(){
    glClear(GL_COLOR_BUFFER_BIT);
    draw_clipping_window();
    draw_polygon();

    while(1){
        printf("White is clipping window and red is the polygon, do you want to clip this polygon to the clipping window?\n");
        printf("1 -> YES!\n");
        printf("2 -> NO! (EXIT PROGRAM)\n");
        printf("Enter your choice: ");
        scanf("%d", &ch);

        switch (ch){
            case 1:
                perform_clipping();
                glClear(GL_COLOR_BUFFER_BIT);
                draw_clipping_window();
                draw_polygon();
                draw_clipped_polygon();
                printf("Clipped Polygon is in green!\n");
                break;
            case 2:
                printf("Understandable... Have a nice day!\n");
                exit(EXIT_SUCCESS);
            default:
                printf("Error Choice! Please try again!");
                break;
        }
    }

}

int main(int argc, char **argv){
    input_coordinates();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowPosition(200,200);
    glutInitWindowSize(500,500);
    glutCreateWindow("Sutherland-Hodgeman Polygon Clipping");
    init();
    glutDisplayFunc(display_func);
    glutMainLoop();

    return 0;
}