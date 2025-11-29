#include<GL/glut.h>
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

// Demonstrate 2d Transformations like Translation, Rotation and Scaling (CG Lab Exam Question)

float x_1, y_1, x_2, y_2, x_3, y_3;
float Tx, Ty;
float a;
float Sx, Sy;

int ch;

void init(){
    glClearColor(0,0,0,1);
    glColor3f(1.0,0.0,0.0);
    
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0,600.0,0.0,600.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void reset_coordinates(){
    x_1 = 200, y_1 = 50;
    x_2 = 300, y_2 = 50;
    x_3 = 200, y_3 = 90;
}

void plotPoints(){
    glClear(GL_COLOR_BUFFER_BIT);
    glClearColor(0,0,0,1);
    glColor3f(1.0,0.0,0.0);

    glBegin(GL_POLYGON);
        glVertex2f(x_1, y_1);
        glVertex2f(x_2, y_2);
        glVertex2f(x_3, y_3);
    glEnd();

    glFlush();
}

void translate(){
    x_1 += Tx;
    y_1 += Ty;

    x_2 += Tx;
    y_2 += Ty;

    x_3 += Tx;
    y_3 += Ty;
}

void rotate(){
    float sinA = sin(a);
    float cosA = cos(a);
    
    x_1 = (x_1 * cosA) - (y_1 * sinA);
    y_1 = (x_1 * sinA) + (y_1 * cosA);

    x_2 = (x_2 * cosA) - (y_2 * sinA);
    y_2 = (x_2 * sinA) + (y_2 * cosA);

    x_3 = (x_3 * cosA) - (y_3 * sinA);
    y_3 = (x_3 * sinA) + (y_3 * cosA);
}

void scale(){
    x_1 = x_1 * Sx;
    y_1 = y_1 * Sy;

    x_2 = x_2 * Sx;
    y_2 = y_2 * Sy;

    x_3 = x_3 * Sx;
    y_3 = y_3 * Sy;
}

void menu(){

    while (1){
        printf("Menu:\n");
        printf("1 -> Translation.\n");
        printf("2 -> Rotation.\n");
        printf("3 -> Scaling.\n");
        printf("4 -> Show Triangle.\n");
        printf("5 -> Reset Triangle Coordinates.\n");
        printf("6 -> Exit.\n");
        printf("Enter your choice: ");
        scanf("%d", &ch);

        switch(ch){
            case 1:
                printf("Enter the Translation Factors Tx and Ty: \n");
                scanf("%f %f",&Tx, &Ty);
                printf("Applying Translation on the Triangle...\n");
                translate();
                plotPoints();
                break;

            case 2:
                printf("Enter the angle to rotate:\n");
                scanf("%f",&a);
                printf("Applying Rotation on the Triangle...\n");
                rotate();
                plotPoints();
                break;

            case 3:
                printf("Enter the Scaling Factors Sx and Sy: \n");
                scanf("%f %f", &Sx, &Sy);
                printf("Applying Scaling on the Triangle...\n");
                scale();
                plotPoints();
                break;

            case 4:
                printf("Displaying the Triangle...\n");
                plotPoints();
                break;

            case 5:
                printf("Resetting the points...\n");
                reset_coordinates();
                plotPoints();
                break;
            
            case 6:
                printf("Have a Nice Day!!\n");
                exit(EXIT_SUCCESS);

            default:
                printf("Wrong Choice, please enter a valid choice...\n");
                break;
        }
    }
}

void display_func(){
    reset_coordinates();
    plotPoints();
    menu();
}


int main(int argc, char **argv){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_SINGLE);
    glutInitWindowSize(600,600);
    glutInitWindowPosition(200,200);
    glutCreateWindow("2D Transformations...");
    init();
    glutDisplayFunc(display_func);
    glutMainLoop();

    return 0;
}