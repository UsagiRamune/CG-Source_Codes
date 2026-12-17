// Lab5_3.cpp : กาน้ำร้อน 3 มิติ (glutSolidTeapot) ปรับวัสดุตามตารางค่าสี (Roy Hall, 1989)
// ดัดแปลงจากโปรแกรม Lab5-2 (Jet)
// ปุ่ม N / Spacebar = วัสดุถัดไป | ปุ่ม B = วัสดุก่อนหน้า | ปุ่มลูกศร = หมุน | ESC = ออก
// ชื่อวัสดุที่กำลังแสดงอยู่ จะขึ้นที่แถบชื่อหน้าต่าง
#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>

static GLfloat xRot = 0.0f;
static GLfloat yRot = 0.0f;
static int material = 0;   // วัสดุที่เลือก 0 - 18 (เรียงตามตาราง)

void init(void)
{
	glClearColor(0.0, 0.0, 0.0, 0.5);
	glShadeModel(GL_SMOOTH);
	glEnable(GL_DEPTH_TEST);

	// แสงสีขาว จะได้เห็นสีของวัสดุตามตารางจริงๆ (ถ้าใช้แสงสีทองแบบเดิม ทุกวัสดุจะออกโทนทอง)
	GLfloat ambient[] = { 1.0, 1.0, 1.0, 1.0 };
	GLfloat diffuse[] = { 1.0, 1.0, 1.0, 1.0 };
	GLfloat specular[] = { 1.0, 1.0, 1.0, 1.0 };
	GLfloat position0[] = { 150.0, 150.0, 150.0, 0.0 };
	GLfloat global_ambient[] = { 0.0, 0.0, 0.0, 1.0 };
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, global_ambient);
	glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
	glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
	glLightfv(GL_LIGHT0, GL_POSITION, position0);
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);

	// ไม่เปิด GL_COLOR_MATERIAL เพราะจะกำหนดสีด้วย glMaterialfv ตามตารางแทน glColor
	glEnable(GL_NORMALIZE);
}

void RenderScene(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// ===== กำหนดค่าวัสดุตามตาราง (ambient, diffuse, specular, shininess) =====
	if (material == 0) {   // Brass
		GLfloat mat_ambient[] = { 0.329412f, 0.223529f, 0.027451f, 1.0f };
		GLfloat mat_diffuse[] = { 0.780392f, 0.568627f, 0.113725f, 1.0f };
		GLfloat mat_specular[] = { 0.992157f, 0.941176f, 0.807843f, 1.0f };
		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialf(GL_FRONT, GL_SHININESS, 27.8974f);
		glutSetWindowTitle("Lab5-3 : Brass");
	}
	else if (material == 1) {   // Bronze
		GLfloat mat_ambient[] = { 0.2125f, 0.1275f, 0.054f, 1.0f };
		GLfloat mat_diffuse[] = { 0.714f, 0.4284f, 0.18144f, 1.0f };
		GLfloat mat_specular[] = { 0.393548f, 0.271906f, 0.166721f, 1.0f };
		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialf(GL_FRONT, GL_SHININESS, 25.6f);
		glutSetWindowTitle("Lab5-3 : Bronze");
	}
	else if (material == 2) {   // Polished Bronze
		GLfloat mat_ambient[] = { 0.25f, 0.148f, 0.06475f, 1.0f };
		GLfloat mat_diffuse[] = { 0.4f, 0.2368f, 0.1036f, 1.0f };
		GLfloat mat_specular[] = { 0.774597f, 0.458561f, 0.200621f, 1.0f };
		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialf(GL_FRONT, GL_SHININESS, 76.8f);
		glutSetWindowTitle("Lab5-3 : Polished Bronze");
	}
	else if (material == 3) {   // Chrome
		GLfloat mat_ambient[] = { 0.25f, 0.25f, 0.25f, 1.0f };
		GLfloat mat_diffuse[] = { 0.4f, 0.4f, 0.4f, 1.0f };
		GLfloat mat_specular[] = { 0.774597f, 0.774597f, 0.774597f, 1.0f };
		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialf(GL_FRONT, GL_SHININESS, 76.8f);
		glutSetWindowTitle("Lab5-3 : Chrome");
	}
	else if (material == 4) {   // Copper
		GLfloat mat_ambient[] = { 0.19125f, 0.0735f, 0.0225f, 1.0f };
		GLfloat mat_diffuse[] = { 0.7038f, 0.27048f, 0.0828f, 1.0f };
		GLfloat mat_specular[] = { 0.256777f, 0.137622f, 0.086014f, 1.0f };
		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialf(GL_FRONT, GL_SHININESS, 12.8f);
		glutSetWindowTitle("Lab5-3 : Copper");
	}
	else if (material == 5) {   // Polished Copper
		GLfloat mat_ambient[] = { 0.2295f, 0.08825f, 0.0275f, 1.0f };
		GLfloat mat_diffuse[] = { 0.5508f, 0.2118f, 0.066f, 1.0f };
		GLfloat mat_specular[] = { 0.580594f, 0.223257f, 0.0695701f, 1.0f };
		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialf(GL_FRONT, GL_SHININESS, 51.2f);
		glutSetWindowTitle("Lab5-3 : Polished Copper");
	}
	else if (material == 6) {   // Gold
		GLfloat mat_ambient[] = { 0.24725f, 0.1995f, 0.0745f, 1.0f };
		GLfloat mat_diffuse[] = { 0.75164f, 0.60648f, 0.22648f, 1.0f };
		GLfloat mat_specular[] = { 0.628281f, 0.555802f, 0.366065f, 1.0f };
		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialf(GL_FRONT, GL_SHININESS, 51.2f);
		glutSetWindowTitle("Lab5-3 : Gold");
	}
	else if (material == 7) {   // Polished Gold
		GLfloat mat_ambient[] = { 0.24725f, 0.2245f, 0.0645f, 1.0f };
		GLfloat mat_diffuse[] = { 0.34615f, 0.3143f, 0.0903f, 1.0f };
		GLfloat mat_specular[] = { 0.797357f, 0.723991f, 0.208006f, 1.0f };
		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialf(GL_FRONT, GL_SHININESS, 83.2f);
		glutSetWindowTitle("Lab5-3 : Polished Gold");
	}
	else if (material == 8) {   // Pewter
		GLfloat mat_ambient[] = { 0.105882f, 0.058824f, 0.113725f, 1.0f };
		GLfloat mat_diffuse[] = { 0.427451f, 0.470588f, 0.541176f, 1.0f };
		GLfloat mat_specular[] = { 0.333333f, 0.333333f, 0.521569f, 1.0f };
		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialf(GL_FRONT, GL_SHININESS, 9.84615f);
		glutSetWindowTitle("Lab5-3 : Pewter");
	}
	else if (material == 9) {   // Silver
		GLfloat mat_ambient[] = { 0.19225f, 0.19225f, 0.19225f, 1.0f };
		GLfloat mat_diffuse[] = { 0.50754f, 0.50754f, 0.50754f, 1.0f };
		GLfloat mat_specular[] = { 0.508273f, 0.508273f, 0.508273f, 1.0f };
		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialf(GL_FRONT, GL_SHININESS, 51.2f);
		glutSetWindowTitle("Lab5-3 : Silver");
	}
	else if (material == 10) {   // Polished Silver
		GLfloat mat_ambient[] = { 0.23125f, 0.23125f, 0.23125f, 1.0f };
		GLfloat mat_diffuse[] = { 0.2775f, 0.2775f, 0.2775f, 1.0f };
		GLfloat mat_specular[] = { 0.773911f, 0.773911f, 0.773911f, 1.0f };
		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialf(GL_FRONT, GL_SHININESS, 89.6f);
		glutSetWindowTitle("Lab5-3 : Polished Silver");
	}
	else if (material == 11) {   // Emerald
		GLfloat mat_ambient[] = { 0.0215f, 0.1745f, 0.0215f, 0.55f };
		GLfloat mat_diffuse[] = { 0.07568f, 0.61424f, 0.07568f, 0.55f };
		GLfloat mat_specular[] = { 0.633f, 0.727811f, 0.633f, 0.55f };
		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialf(GL_FRONT, GL_SHININESS, 76.8f);
		glutSetWindowTitle("Lab5-3 : Emerald");
	}
	else if (material == 12) {   // Jade
		GLfloat mat_ambient[] = { 0.135f, 0.2225f, 0.1575f, 0.95f };
		GLfloat mat_diffuse[] = { 0.54f, 0.89f, 0.63f, 0.95f };
		GLfloat mat_specular[] = { 0.316228f, 0.316228f, 0.316228f, 0.95f };
		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialf(GL_FRONT, GL_SHININESS, 12.8f);
		glutSetWindowTitle("Lab5-3 : Jade");
	}
	else if (material == 13) {   // Obsidian
		GLfloat mat_ambient[] = { 0.05375f, 0.05f, 0.06625f, 0.82f };
		GLfloat mat_diffuse[] = { 0.18275f, 0.17f, 0.22525f, 0.82f };
		GLfloat mat_specular[] = { 0.332741f, 0.328634f, 0.346435f, 0.82f };
		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialf(GL_FRONT, GL_SHININESS, 38.4f);
		glutSetWindowTitle("Lab5-3 : Obsidian");
	}
	else if (material == 14) {   // Pearl
		GLfloat mat_ambient[] = { 0.25f, 0.20725f, 0.20725f, 0.922f };
		GLfloat mat_diffuse[] = { 1.0f, 0.829f, 0.829f, 0.922f };
		GLfloat mat_specular[] = { 0.296648f, 0.296648f, 0.296648f, 0.922f };
		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialf(GL_FRONT, GL_SHININESS, 11.264f);
		glutSetWindowTitle("Lab5-3 : Pearl");
	}
	else if (material == 15) {   // Ruby
		GLfloat mat_ambient[] = { 0.1745f, 0.01175f, 0.01175f, 0.55f };
		GLfloat mat_diffuse[] = { 0.61424f, 0.04136f, 0.04136f, 0.55f };
		GLfloat mat_specular[] = { 0.727811f, 0.626959f, 0.626959f, 0.55f };
		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialf(GL_FRONT, GL_SHININESS, 76.8f);
		glutSetWindowTitle("Lab5-3 : Ruby");
	}
	else if (material == 16) {   // Turquoise
		GLfloat mat_ambient[] = { 0.1f, 0.18725f, 0.1745f, 0.8f };
		GLfloat mat_diffuse[] = { 0.396f, 0.74151f, 0.69102f, 0.8f };
		GLfloat mat_specular[] = { 0.297254f, 0.30829f, 0.306678f, 0.8f };
		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialf(GL_FRONT, GL_SHININESS, 12.8f);
		glutSetWindowTitle("Lab5-3 : Turquoise");
	}
	else if (material == 17) {   // Black Plastic
		GLfloat mat_ambient[] = { 0.0f, 0.0f, 0.0f, 1.0f };
		GLfloat mat_diffuse[] = { 0.01f, 0.01f, 0.01f, 1.0f };
		GLfloat mat_specular[] = { 0.5f, 0.5f, 0.5f, 1.0f };
		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialf(GL_FRONT, GL_SHININESS, 32.0f);
		glutSetWindowTitle("Lab5-3 : Black Plastic");
	}
	else if (material == 18) {   // Black Rubber
		GLfloat mat_ambient[] = { 0.02f, 0.02f, 0.02f, 1.0f };
		GLfloat mat_diffuse[] = { 0.01f, 0.01f, 0.01f, 1.0f };
		GLfloat mat_specular[] = { 0.4f, 0.4f, 0.4f, 1.0f };
		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialf(GL_FRONT, GL_SHININESS, 10.0f);
		glutSetWindowTitle("Lab5-3 : Black Rubber");
	}

	glPushMatrix();
	glRotatef(20.0f + xRot, 1.0f, 0.0f, 0.0f);   // เอียงลงนิดหน่อย ให้เห็นฝากา
	glRotatef(yRot, 0.0f, 1.0f, 0.0f);

	glFrontFace(GL_CW);           // กาน้ำของ GLUT วนจุดตามเข็ม ต้องสลับก่อน ไม่งั้นโดน cull face ตัดด้านหน้าทิ้ง
	glutSolidTeapot(35.0);
	glFrontFace(GL_CCW);

	glPopMatrix();
	glutSwapBuffers();
}

void SetupRC()
{
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);
	glFrontFace(GL_CCW);
	glClearColor(0.0f, 0.0f, 0.5f, 1.0f);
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

void MouseClick(int button, int state, int x, int y)
{
	if (state == GLUT_DOWN)   // ทำงานตอนกดลง (ไม่ใช่ตอนปล่อย) จะได้ไม่เปลี่ยน 2 ครั้ง
	{
		if (button == GLUT_LEFT_BUTTON)
			material = material + 1;   // คลิกซ้าย = วัสดุถัดไป
		if (button == GLUT_RIGHT_BUTTON)
			material = material - 1;   // คลิกขวา = วัสดุก่อนหน้า
		if (material > 18)
			material = 0;
		if (material < 0)
			material = 18;
		glutPostRedisplay();
	}
}

void NormalKeys(unsigned char key, int x, int y)
{
	if (key == 'n' || key == 'N' || key == ' ')
		material = material + 1;
	if (key == 'b' || key == 'B')
		material = material - 1;
	if (material > 18)
		material = 0;
	if (material < 0)
		material = 18;
	if (key == 27)
		exit(0);
	glutPostRedisplay();
}

void ChangeSize(int w, int h)
{
	GLfloat nRange = 80.0f;
	if (h == 0)
		h = 1;
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	if (w <= h)
		glOrtho(-nRange, nRange, -nRange * h / w, nRange * h / w, -nRange, nRange);
	else
		glOrtho(-nRange * w / h, nRange * w / h, -nRange, nRange, -nRange, nRange);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

int main(int argc, char* argv[])
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize(800, 600);
	glutCreateWindow("Lab5-3");
	init();
	glutReshapeFunc(ChangeSize);
	glutSpecialFunc(SpecialKeys);
	glutKeyboardFunc(NormalKeys);
	glutDisplayFunc(RenderScene);
	glutMouseFunc(MouseClick);
	SetupRC();
	glutMainLoop();
	return 0;
}