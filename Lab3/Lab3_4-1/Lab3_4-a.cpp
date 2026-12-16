// Lab3_4a.cpp : ชื่อ ATIKUN แบบ 3 มิติ ด้วย glOrtho (ปุ่มลูกศร = หมุน)
#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/glut.h>

static GLfloat xRot = 0.0f;
static GLfloat yRot = 0.0f;

void SetupRC(void)
{
	glClearColor(0.1f, 0.1f, 0.2f, 1.0f);
	glEnable(GL_DEPTH_TEST);

	// เปิดแสง ให้แต่ละด้านของตัวอักษรสว่างไม่เท่ากัน จะได้ดูเป็น 3 มิติ
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_COLOR_MATERIAL);   // ให้ glColor3f ยังใช้กำหนดสีได้ตอนเปิดแสง
	glEnable(GL_NORMALIZE);        // แก้แสงเพี้ยนเวลาใช้ glScalef
}

void ChangeSize(int w, int h)
{
	if (h == 0)
		h = 1;
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	// ข้อ a: glOrtho(left, right, bottom, top, near, far)
	// ค่าที่ 1: กรอบแคบ ชื่อเต็มจอ
	glOrtho(-22.0, 22.0, -22.0, 22.0, -60.0, 60.0);
	// ค่าที่ 2: กรอบกว้างขึ้น ชื่อดูเล็กลง (เปิดอันนี้ แล้วปิดค่าที่ 1)
	//glOrtho(-40.0, 40.0, -40.0, 40.0, -100.0, 100.0);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

void RenderScene(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	GLfloat light_position[] = { -1.0f, 2.0f, 2.0f, 0.0f };   // แสงส่องจากซ้ายบนด้านหน้า
	glLightfv(GL_LIGHT0, GL_POSITION, light_position);

	// เอียงชื่อ ให้เห็นด้านข้าง (ortho มองตรงๆ จะเห็นแบน)
	glRotatef(20.0f + xRot, 1.0f, 0.0f, 0.0f);
	glRotatef(-30.0f + yRot, 0.0f, 1.0f, 0.0f);

	// ===== ชื่อ ATIKUN: ตัวอักษรทำจากแท่ง cube มาต่อกัน (กว้าง 5 สูง 7 หนา 2) =====
	glColor3f(1.0f, 0.4f, 0.2f);   // สีชื่อ: เปลี่ยนเลข (แดง, เขียว, น้ำเงิน) ได้ตามใจ
	glPushMatrix();
	glTranslatef(-17.5f, -3.5f, 0.0f);   // เลื่อนให้ชื่ออยู่กลางจอ (กว้างรวม 35 สูง 7)

	// ----- ตัว A -----
	glPushMatrix();   // A เส้นซ้าย
	glTranslatef(0.5f, 3.5f, 0.0f);
	glScalef(1.0f, 7.0f, 2.0f);
	glutSolidCube(1.0f);
	glPopMatrix();
	glPushMatrix();   // A เส้นขวา
	glTranslatef(4.5f, 3.5f, 0.0f);
	glScalef(1.0f, 7.0f, 2.0f);
	glutSolidCube(1.0f);
	glPopMatrix();
	glPushMatrix();   // A เส้นบน
	glTranslatef(2.5f, 6.5f, 0.0f);
	glScalef(5.0f, 1.0f, 2.0f);
	glutSolidCube(1.0f);
	glPopMatrix();
	glPushMatrix();   // A เส้นกลาง
	glTranslatef(2.5f, 3.5f, 0.0f);
	glScalef(5.0f, 1.0f, 2.0f);
	glutSolidCube(1.0f);
	glPopMatrix();

	glTranslatef(6.0f, 0.0f, 0.0f);   // ขยับไปตัวถัดไป
	// ----- ตัว T -----
	glPushMatrix();   // T เส้นบน
	glTranslatef(2.5f, 6.5f, 0.0f);
	glScalef(5.0f, 1.0f, 2.0f);
	glutSolidCube(1.0f);
	glPopMatrix();
	glPushMatrix();   // T เส้นตั้ง
	glTranslatef(2.5f, 3.0f, 0.0f);
	glScalef(1.0f, 6.0f, 2.0f);
	glutSolidCube(1.0f);
	glPopMatrix();

	glTranslatef(6.0f, 0.0f, 0.0f);   // ขยับไปตัวถัดไป
	// ----- ตัว I -----
	glPushMatrix();   // I เส้นตั้ง
	glTranslatef(2.5f, 3.5f, 0.0f);
	glScalef(1.0f, 7.0f, 2.0f);
	glutSolidCube(1.0f);
	glPopMatrix();
	glPushMatrix();   // I เส้นบน
	glTranslatef(2.5f, 6.5f, 0.0f);
	glScalef(3.0f, 1.0f, 2.0f);
	glutSolidCube(1.0f);
	glPopMatrix();
	glPushMatrix();   // I เส้นล่าง
	glTranslatef(2.5f, 0.5f, 0.0f);
	glScalef(3.0f, 1.0f, 2.0f);
	glutSolidCube(1.0f);
	glPopMatrix();

	glTranslatef(6.0f, 0.0f, 0.0f);   // ขยับไปตัวถัดไป
	// ----- ตัว K -----
	glPushMatrix();   // K เส้นตั้ง
	glTranslatef(0.5f, 3.5f, 0.0f);
	glScalef(1.0f, 7.0f, 2.0f);
	glutSolidCube(1.0f);
	glPopMatrix();
	glPushMatrix();   // K แขนบน (เอียง)
	glTranslatef(2.75f, 5.25f, 0.0f);
	glRotatef(-45.0f, 0.0f, 0.0f, 1.0f);
	glScalef(1.0f, 5.0f, 2.0f);
	glutSolidCube(1.0f);
	glPopMatrix();
	glPushMatrix();   // K แขนล่าง (เอียง)
	glTranslatef(2.75f, 1.75f, 0.0f);
	glRotatef(45.0f, 0.0f, 0.0f, 1.0f);
	glScalef(1.0f, 5.0f, 2.0f);
	glutSolidCube(1.0f);
	glPopMatrix();

	glTranslatef(6.0f, 0.0f, 0.0f);   // ขยับไปตัวถัดไป
	// ----- ตัว U -----
	glPushMatrix();   // U เส้นซ้าย
	glTranslatef(0.5f, 4.0f, 0.0f);
	glScalef(1.0f, 6.0f, 2.0f);
	glutSolidCube(1.0f);
	glPopMatrix();
	glPushMatrix();   // U เส้นขวา
	glTranslatef(4.5f, 4.0f, 0.0f);
	glScalef(1.0f, 6.0f, 2.0f);
	glutSolidCube(1.0f);
	glPopMatrix();
	glPushMatrix();   // U เส้นล่าง
	glTranslatef(2.5f, 0.5f, 0.0f);
	glScalef(5.0f, 1.0f, 2.0f);
	glutSolidCube(1.0f);
	glPopMatrix();

	glTranslatef(6.0f, 0.0f, 0.0f);   // ขยับไปตัวถัดไป
	// ----- ตัว N -----
	glPushMatrix();   // N เส้นซ้าย
	glTranslatef(0.5f, 3.5f, 0.0f);
	glScalef(1.0f, 7.0f, 2.0f);
	glutSolidCube(1.0f);
	glPopMatrix();
	glPushMatrix();   // N เส้นขวา
	glTranslatef(4.5f, 3.5f, 0.0f);
	glScalef(1.0f, 7.0f, 2.0f);
	glutSolidCube(1.0f);
	glPopMatrix();
	glPushMatrix();   // N เส้นทแยง (เอียง)
	glTranslatef(2.5f, 3.5f, 0.0f);
	glRotatef(23.0f, 0.0f, 0.0f, 1.0f);
	glScalef(1.0f, 7.6f, 2.0f);
	glutSolidCube(1.0f);
	glPopMatrix();
	glPopMatrix();

	glutSwapBuffers();
}

void SpecialKeys(int key, int x, int y)
{
	if (key == GLUT_KEY_UP)
		xRot -= 5.0f;
	if (key == GLUT_KEY_DOWN)
		xRot += 5.0f;
	if (key == GLUT_KEY_LEFT)
		yRot -= 5.0f;
	if (key == GLUT_KEY_RIGHT)
		yRot += 5.0f;
	glutPostRedisplay();
}

int main(int argc, char** argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowPosition(100, 100);
	glutInitWindowSize(700, 700);
	glutCreateWindow("Lab3_4a - glOrtho");
	SetupRC();
	glutDisplayFunc(RenderScene);
	glutReshapeFunc(ChangeSize);
	glutSpecialFunc(SpecialKeys);
	glutMainLoop();
	return 0;
}