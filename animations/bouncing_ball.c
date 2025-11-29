#include<GL/glut.h>
#include<stdlib.h>


// Global Position of the Ball
float ballX = -0.8f;
float ballY = 0.5f;
float ballZ = -1.0f;

// Control Flags (For controlling horizontal and vertical motion)

static int h_flag = 1; // Horizongal Flag if 1 then move ball to right othervise to left 
static int v_flag = 1; //Vertical Flag if 1 then move ball to top othervise to down

// Function to draw Ball

void drawBall(void){
    glColor3f(0.0,1.0,0.0);                 // Color of ball
    glTranslatef(ballX, ballY, ballZ);      // Position of ball (Current pos, based on ballX, ballY, ballZ)
    glutSolidSphere(0.1,100,10);            // Ball creating function params: radius: 0.1, slices: 100, stacks: 10 (slice and stack is like no of subdivisions along Z-axis)
}


// Key Bindings

void handle_key_press(int key, int x, int y){
    if (key == GLUT_KEY_UP) ballY += 0.05f;
    if (key == GLUT_KEY_DOWN) ballY -= 0.05f;
    if (key == GLUT_KEY_RIGHT) ballX += 0.05f;
    if (key == GLUT_KEY_LEFT) ballX -= 0.05f;
    glutPostRedisplay();                          //Rerun the display function again
}

void init(){
    glEnable(GL_DEPTH_TEST);     // Enable Z-Buffering
}


// Handling Ball Motion 

float h_speed = 0.005f;

void h_update(int value){
    if (h_flag) {
        ballX += h_speed;
        if (ballX > 0.9f){
            h_speed -= 0.001f;
            h_flag = 0;
        } else {
            ballX -= h_speed;
            if (ballX < -0.9f){
                h_flag = 1;
            }
        }
    }
    glutPostRedisplay();
    glutTimerFunc(300, h_update, 0);
}

float ceiling = 0.5f;

void v_update(int value){
    if (v_flag){
        ballY += 0.01f;
        if (ballY > ceiling){
            v_flag = 0;
        }
    }

    ceiling -= 0.0001f;

    if (!v_flag){
        ballY -= 0.01f;
        if(ballY < -0.5f){
            v_flag = 1;
        }
    }


    glutPostRedisplay();
    glutTimerFunc(300, v_update, 0);
}


void drawScene(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    drawBall();
    glutSwapBuffers();
}

int main(int argc, char **argv){

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(500,500);
    glutInitWindowPosition(200,200);
    glutCreateWindow("Bouncing Ball");

    glutDisplayFunc(drawScene);
    glutSpecialFunc(handle_key_press);
    glutTimerFunc(300, h_update, 0);
    glutTimerFunc(300, v_update, 0);
    glutMainLoop();

    return 0;


}