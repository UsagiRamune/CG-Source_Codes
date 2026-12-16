// Lab3_4c.cpp : ชื่อ ATIKUN แบบ 3 มิติ ด้วย gluLookAt
// ซ้าย/ขวา = เลื่อนกล้อง | ขึ้น/ลง = เดินเข้าใกล้/ถอยออก
#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/glut.h>

// ตำแหน่งกล้อง ค่าที่ 1: มองจากขวาบน
static GLfloat eyeX = 18.0f;
static GLfloat eyeY = 12.0f;
static GLfloat eyeZ = 45.0f;

// ตำแหน่งกล้อง ค่าที่ 2: มองจากซ้ายล่าง (เปิด 3 บรรทัดนี้ แล้วปิดค่าที่ 1)
//static GLfloat eyeX = -22.0f;
//static GLfloat eyeY = -10.0f;
//static GLfloat eyeZ = 42.0f;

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
	gluPerspective(45.0, (GLfloat)w / (GLfloat)h, 1.0, 300.0);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

void RenderScene(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	// ข้อ c: gluLookAt(eyeX, eyeY, eyeZ, centerX, centerY, centerZ, upX, upY, upZ)
	// ค่าที่ 1 = gluLookAt(18.0, 12.0, 45.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0)
	// ค่าที่ 2 = gluLookAt(-22.0, -10.0, 42.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0)
	gluLookAt(eyeX, eyeY, eyeZ,    // ตำแหน่งกล้อง (ค่าเริ่มต้นอยู่ด้านบนไฟล์)
		0.0, 0.0, 0.0,       // มองไปที่กลางชื่อ
		0.0, 1.0, 0.0);      // ด้านบนของกล้องชี้ขึ้นแกน y

	GLfloat light_position[] = { -1.0f, 2.0f, 2.0f, 0.0f };   // แสงส่องจากซ้ายบนด้านหน้า
	glLightfv(GL_LIGHT0, GL_POSITION, light_position);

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
	if (key == GLUT_KEY_LEFT)
		eyeX -= 2.0f;   // เลื่อนกล้องไปทางซ้าย
	if (key == GLUT_KEY_RIGHT)
		eyeX += 2.0f;   // เลื่อนกล้องไปทางขวา
	if (key == GLUT_KEY_UP)
		eyeZ -= 2.0f;   // เดินเข้าใกล้
	if (key == GLUT_KEY_DOWN)
		eyeZ += 2.0f;   // ถอยออก
	glutPostRedisplay();
}

int main(int argc, char** argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowPosition(100, 100);
	glutInitWindowSize(700, 700);
	glutCreateWindow("Lab3_4c - gluLookAt");
	SetupRC();
	glutDisplayFunc(RenderScene);
	glutReshapeFunc(ChangeSize);
	glutSpecialFunc(SpecialKeys);
	glutMainLoop();
	return 0;
}