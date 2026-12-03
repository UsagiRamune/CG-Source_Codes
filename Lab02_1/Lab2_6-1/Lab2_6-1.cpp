#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <math.h>

static GLfloat xRot = 0.0f;
static GLfloat yRot = 0.0f;

void RenderScene(void)
{
	static float fElect1 = 0.0f;
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glTranslatef(0.0f, 0.0f, -100.0f);

	// a) cube ตรงกลาง วงกลมอยู่ด้านบน (ย้ายขึ้นตามแกน y)
	glColor3ub(255, 0, 0);
	glutSolidCube(30.0f);
	glColor3ub(255, 255, 0);
	glPushMatrix();
	glRotatef(0.0f, 1.0f, 0.0f, 0.0f);
	glTranslatef(0.0f, -45.0f, 0.0f);      // y ติดลบ = ขึ้นบน (แกน y กลับหัว)
	glutSolidSphere(12.0f, 15, 15);
	glPopMatrix();

	//// b) cube ตรงกลาง หมุนวงกลมไปอยู่ด้านซ้าย
	//glColor3ub(255, 0, 0);
	//glutSolidCube(30.0f);
	//glColor3ub(255, 255, 0);
	//glPushMatrix();
	//glRotatef(0.0f, 0.0f, 1.0f, 0.0f);
	//glRotatef(-90.0f, 0.0f, 0.0f, 1.0f);   // หมุน 90 องศารอบแกน z
	//glTranslatef(0.0f, -45.0f, 0.0f);      // แล้วค่อยเลื่อน → ไปโผล่ด้านซ้าย
	//glutSolidSphere(12.0f, 15, 15);
	//glPopMatrix();

	//// c) วงกลมตรงกลาง หมุน cube ไปมุมขวาบนแบบเอียง 45 องศา
	//glColor3ub(255, 255, 0);
	//glutSolidSphere(12.0f, 15, 15);
	//glColor3ub(255, 0, 0);
	//glPushMatrix();
	//glRotatef(0.0f, 1.0f, 1.0f, 0.5f);
	//glRotatef(45.0f, 0.0f, 0.0f, 1.0f);    // หมุน 45 องศารอบแกน z
	//glTranslatef(0.0f, -60.0f, 0.0f);      // แล้วค่อยเลื่อน → ไปขวาบน และตัวเอียงเป็นข้าวหลามตัด
	//glutSolidCube(30.0f);
	//glPopMatrix();

	fElect1 += 1.0f;
	if (fElect1 > 360.0f)
		fElect1 = 0.0f;
	glutSwapBuffers();
}

void SetupRC()
{
	glEnable(GL_DEPTH_TEST);
	glFrontFace(GL_CCW);
	glEnable(GL_CULL_FACE);

	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
}

void SpecialKeys(int key, int x, int y)
{
	if (key == GLUT_KEY_UP)
		xRot -= 5.0f;
	if (key == GLUT_KEY_DOWN)
		xRot += 5.0f;
	if (key == GLUT_KEY_LEFT)
		yRot -= 5.0;
	if (key == GLUT_KEY_RIGHT)
		yRot += 5.0f;
	if (key > 356.0f)
		xRot = 0.0f;
	if (key < -1.0f)
		xRot = 355.0f;
	if (key > 356.0f)
		yRot = 0.0f;
	if (key < -1.0f)
		yRot = 355.0f;

	glutPostRedisplay();
}

void TimerFunc(int value)
{
	glutPostRedisplay();
	glutTimerFunc(100, TimerFunc, 1);
}

void ChangeSize(int w, int h)
{
	GLfloat nRange = 100.0f;
	if (h == 0)
		h = 1;
	glViewport(0, 0, w, h);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	if (w <= h)
		glOrtho(-nRange, nRange, nRange * h / w, -nRange * h / w, -nRange * 2.0f, nRange * 2.0f);
	else
		glOrtho(-nRange * w / h, nRange * w / h, nRange, -nRange, -nRange * 2.0f, nRange * 2.0f);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

int main(int argc, char* argv[])
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutCreateWindow("OpenGL Atom");
	glutReshapeFunc(ChangeSize);
	glutSpecialFunc(SpecialKeys);
	glutDisplayFunc(RenderScene);
	glutTimerFunc(500, TimerFunc, 1);
	SetupRC();
	glutMainLoop();
	return 0;
}