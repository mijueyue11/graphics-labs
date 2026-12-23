#include <GL/freeglut.h>
#include <GL/glu.h>
#include <math.h>

void setViewAndProj(int x, int y, int w, int h) {
    glViewport(x, y, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-0.1, 1.1, -0.1, 1.1, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void display(void) {
    int w = glutGet(GLUT_WINDOW_WIDTH);
    int h = glutGet(GLUT_WINDOW_HEIGHT);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    setViewAndProj(0, 0, w / 2, h / 2);
    glColor3f(1.0f, 0.0f, 0.0f);
    glRectf(0.0f, 0.0f, 1.0f, 1.0f);

    setViewAndProj(w / 2, 0, w / 2, h / 2);
    glColor3f(0.0f, 1.0f, 0.0f);
    glPushMatrix();
    glTranslatef(0.5f, 0.5f, 0.0f);
    glutSolidTeapot(0.4);
    glPopMatrix();

    setViewAndProj(w / 4, h / 2, w / 2, h / 2);
    glColor3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_TRIANGLES);
        glVertex2f(0.0f, 0.0f);
        glVertex2f(1.0f, 0.0f);
        glVertex2f(0.5f, (float)(sqrt(3.0) / 2.0));
    glEnd();

    glutSwapBuffers();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(200, 200);
    glutCreateWindow("多视口演示");
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
