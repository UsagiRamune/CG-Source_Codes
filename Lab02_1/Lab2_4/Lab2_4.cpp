#include <windows.h>
#include <GL/glut.h>

void init(void);
void RenderScene(void);

void init(void)
{
	glClearColor(0.0, 0.0, 1.0, 0.0);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-100.0, 100.0, -100.0, 100.0, -100.0, 100.0);
}

void RenderScene(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	// มุมกล้อง: เอียงให้เห็นเป็น 3D และซูมเข้า
	glRotatef(20.0f, 1.0f, 0.0f, 0.0f);
	glRotatef(-30.0f, 0.0f, 1.0f, 0.0f);
	glScalef(3.0f, 3.0f, 3.0f);

	// Scaling: ขยายแกน x และ z เป็น 2 เท่า แกน y เท่าเดิม
	glColor3ub(255, 255, 0);
	glScalef(2.0f, 1.0f, 2.0f);
	glutWireCube(10.0f);

	glutSwapBuffers();
}

void main(int argc, char** argv) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
	glutInitWindowPosition(100, 100);
	glutInitWindowSize(320, 320);
	glutCreateWindow("GLUT Tutorial");
	init();
	glutDisplayFunc(RenderScene);
	glutMainLoop();
}