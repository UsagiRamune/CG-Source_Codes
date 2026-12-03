#include <windows.h>
#include <gl/glut.h>
#include <math.h>
void init(void);
void RenderScene(void);
const float DEG2RAD = 3.14159 / 180;

void drawCircle(float radius) {
	glBegin(GL_LINE_LOOP);
	for (int i = 0; i < 360; i++) {
		float degInRag = i * DEG2RAD;
		glVertex2f(cos(degInRag) * radius, sin(degInRag) * radius);
	}
	glEnd();
}

void RenderScene(void) {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glColor3f(1.0f, 0.0f, 0.0f);
	drawCircle(5.0);
	glFlush();
}

void main(int argc, char **argv) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGBA);
	glutInitWindowPosition(100, 100);
	glutInitWindowSize(320, 320);
	glutCreateWindow("GLUT Tutorial");
	init();
	glutDisplayFunc(RenderScene);
	glutMainLoop();
}

void init(void) {
	glClearColor(1.0, 1.0, 1.0, 1.0);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-10.0, 10.0, -10.0, 10.0, -10.0, 10.0);
}