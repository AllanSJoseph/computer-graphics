// Tree Climbing Program each individual coconut falls down
#include<GL/glut.h>
#include<stdlib.h>

float manX=-0.24f, manY=-0.9f, manZ=-1.0f;
float coco1X = 0.2, coco1Y = 0.3;
float coco2X = 0.06, coco2Y = 0.05;
float coco3X = 0.08, coco3Y = 0.0;

// int climb_flag = 1; // Climb Up: 1 Climb Down: 0
// int coco_flag = 0; // If all coconuts down, then it will be 2

typedef enum {
    CLIMB_UP,
    DROP_1,
    DROP_2,
    DROP_3,
    CLIMB_DOWN,
    DONE
} State;

State state = CLIMB_UP;

float max_climb_height = 0.48;
float ground = -0.8f;

void drawTree(){
    glColor3f(1.0,0.0,0.0);
    glBegin(GL_POLYGON);
        glVertex2f(0.1,-0.9);
        glVertex2f(0.4,-0.9);
        glVertex2f(0.28,0.3);
        glVertex2f(0.23,0.3);
    glEnd();
    glFlush();

    glColor3f(0.0,1.0,0.0);
    glBegin(GL_POLYGON);
        glVertex2f(0.2,0.3);
        glVertex2f(0.0,0.1);
        glVertex2f(-0.3,0.2);
        glVertex2f(-0.4,-0.1);
    glEnd();
    glFlush();

    glBegin(GL_POLYGON);
        glVertex2f(0.18,0.65);
        glVertex2f(0.23,0.3);
        glVertex2f(-0.15,0.8);
        glVertex2f(-0.25,0.6);
    glEnd();
    glFlush();

    glBegin(GL_POLYGON);
        glVertex2f(0.28,0.3);
        glVertex2f(0.48,0.1);
        glVertex2f(0.78,0.2);
        glVertex2f(0.88,-0.1);
    glEnd();
    glFlush();

    glBegin(GL_POLYGON);
        glVertex2f(0.3,0.65);
        glVertex2f(0.25,0.3);
        glVertex2f(0.63,0.8);
        glVertex2f(0.73,0.6);
    glEnd();
    glFlush();

    glColor3f(1.0,1.0,0.0);

    glTranslatef(coco1X,coco1Y,0);
    glutSolidSphere(0.04,100,10);

    glTranslatef(coco2X,coco2Y,0);
    glutSolidSphere(0.04,100,10);
    
    glTranslatef(coco3X,coco3Y,0);
    glutSolidSphere(0.04,100,10);
}

void drawMan(){
    glColor3f(0.0,1.0,1.0);
    glTranslatef(manX,manY-0.2,manZ);
    glutSolidSphere(0.03,100,10);
    glBegin(GL_LINES);
        glVertex2f(0.0,-0.0);
        glVertex2f(-0.03,-0.15);
    glEnd();
    glFlush();

    glBegin(GL_LINES);
        glVertex2f(-0.03,-0.15);
        glVertex2f(0.15,-0.15);
    glEnd();
    glFlush();

    glBegin(GL_LINES);
        glVertex2f(-0.015,-0.075);
        glVertex2f(0.1,-0.075);
    glEnd();
    glFlush();
}

void drawScene(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    drawTree();
    drawMan();
    glutSwapBuffers();
}


// void update(int value){
//     if (climb_flag == 1){  // Climb Up
//         manY += 0.01f;
//         if (manY > max_climb_height){
//             climb_flag = 0;
//             glutPostRedisplay();
//             glutTimerFunc(16, update, 0);
//             return;
//         }
//     } else if (climb_flag == 2) {
//         manY -= 0.01f;
//         if (manY < -1.2){
//             climb_flag = 4;      // Arbitrary value to stop climbing animation
//         }
//     }  // Climb Down
    
   

//     if (climb_flag == 0){
//         if (coco_flag == 0){
//             coco1Y -= 0.01f;
//             if (coco1Y < -0.8) { coco1Y = -0.8f; coco_flag += 1;}
//         }else if(coco_flag == 1){
//             coco2Y -= 0.01f;
//             if (coco2Y < -0.8) { coco2Y = -0.8f; coco_flag += 1;}
//         }else if(coco_flag == 2){
//             coco3Y -= 0.01f;
//             if (coco3Y < -0.8) { coco3Y = -0.8f; coco_flag += 1;}
//         }else {
//             climb_flag = 2;
//         }
//     }

//     glutPostRedisplay();
//     glutTimerFunc(16, update, 0);
// }

void update(int) {
    switch (state) {
        case CLIMB_UP:
            manY += 0.01f;
            if (manY >= max_climb_height) {
                manY = max_climb_height;
                state = DROP_1;         // advance ONE step only
            }
            break;

        case DROP_1:
            coco1Y -= 0.01f;
            if (coco1Y <= ground) {
                coco1Y = ground;
                state = DROP_2;
            }
            break;

        case DROP_2:
            coco2Y -= 0.01f;
            if (coco2Y <= ground) {
                coco2Y = ground;
                state = DROP_3;
            }
            break;

        case DROP_3:
            coco3Y -= 0.01f;
            if (coco3Y <= ground) {
                coco3Y = ground;
                state = CLIMB_DOWN;
            }
            break;

        case CLIMB_DOWN:
            manY -= 0.01f;
            if (manY <= -1.2f) {
                manY = -1.2f;
                state = DONE;           // stop
            }
            break;

        case DONE:
            // idle or loop back to CLIMB_UP if you want to repeat
            break;
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);  // ~60 FPS
}


void init(){
    glEnable(GL_DEPTH_TEST);
}

int main(int argc, char **argv){

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DEPTH | GLUT_DOUBLE);
    glutInitWindowSize(500,500);
    glutInitWindowPosition(200,200);
    glutCreateWindow("Man Climbing Tree");
    init();
    glutDisplayFunc(drawScene);
    glutTimerFunc(16,update,0);

    glutMainLoop();

    return 0;
}