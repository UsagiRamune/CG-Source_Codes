#include <Windows.h>
#include <gl/glut.h>

void SetupRC(void);
void RenderScene(void);

void main(int argc, char** argv) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGBA);
	glutInitWindowPosition(100, 100);
	glutInitWindowSize(320, 320);
	glutCreateWindow("GLUT Tutorial");
	SetupRC();
	glutDisplayFunc(RenderScene);
	glutMainLoop();
}

void RenderScene(void) {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// ปรับพิกัด: ให้วาดในช่วง -100..100 ทั้ง X,Y ได้ (ชดเชย glOrtho Y = -1000..100)
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glColor3f(1.0f, 1.0f, 0.0f);
	glLineWidth(2.0f);

	// เครื่องหมายบวก (+)
	
	glBegin(GL_LINE_LOOP);
	glVertex2f(-20.0f, 60.0f);
	glVertex2f(20.0f, 60.0f);
	glVertex2f(20.0f, 20.0f);
	glVertex2f(60.0f, 20.0f);
	glVertex2f(60.0f, -20.0f);
	glVertex2f(20.0f, -20.0f);
	glVertex2f(20.0f, -60.0f);
	glVertex2f(-20.0f, -60.0f);
	glVertex2f(-20.0f, -20.0f);
	glVertex2f(-60.0f, -20.0f);
	glVertex2f(-60.0f, 20.0f);
	glVertex2f(-20.0f, 20.0f);
	glEnd();

	// กล่องสี่เหลี่ยม (ลูกบาศก์)
	
	//glBegin(GL_LINE_LOOP);          // หน้าด้านหน้า
	//glVertex2f(-60.0f, -60.0f);
	//glVertex2f(30.0f, -60.0f);
	//glVertex2f(30.0f, 30.0f);
	//glVertex2f(-60.0f, 30.0f);
	//glEnd();
	//glBegin(GL_LINES);              // ด้านบน + ด้านขวา
	//glVertex2f(-60.0f, 30.0f);  glVertex2f(-30.0f, 60.0f);
	//glVertex2f(-30.0f, 60.0f);  glVertex2f(60.0f, 60.0f);
	//glVertex2f(60.0f, 60.0f);   glVertex2f(30.0f, 30.0f);
	//glVertex2f(60.0f, 60.0f);   glVertex2f(60.0f, -30.0f);
	//glVertex2f(60.0f, -30.0f);  glVertex2f(30.0f, -60.0f);
	//glEnd();

	// ดาว
	
	//glBegin(GL_LINE_LOOP);
	//glVertex2f(0.0f, 80.0f);
	//glVertex2f(-18.2f, 25.1f);
	//glVertex2f(-76.1f, 24.7f);
	//glVertex2f(-29.5f, -9.6f);
	//glVertex2f(-47.0f, -64.7f);
	//glVertex2f(0.0f, -31.0f);
	//glVertex2f(47.0f, -64.7f);
	//glVertex2f(29.5f, -9.6f);
	//glVertex2f(76.1f, 24.7f);
	//glVertex2f(18.2f, 25.1f);
	//glEnd();

	// สายฟ้า
	
	//glBegin(GL_LINE_LOOP);
	//glVertex2f(-70.0f, 60.0f);    // มุมซ้ายบน
	//glVertex2f(-10.0f, 80.0f);    // ยอดบน
	//glVertex2f(10.0f, 55.0f);
	//glVertex2f(-5.0f, 50.0f);     // หยักขวา 1
	//glVertex2f(38.0f, 14.0f);     // ขวา: มุมยื่น 2   (เดิม 50, 0)
	//glVertex2f(23.0f, 9.0f);      // หยักขวา 2      (เดิม 35, 0)
	//glVertex2f(60.0f, -65.0f);    // ปลายแหลม       (เดิม 90, -92)
	//glVertex2f(-4.0f, -29.0f);    // ซ้าย: มุมยื่น 2  (เดิม 14, -30)
	//glVertex2f(10.0f, -21.0f);    // หยักซ้าย        (เดิม 28, -22)
	//glVertex2f(-30.0f, 7.0f);
	//glVertex2f(-18.0f, 20.0f);
	//glEnd();

	glFlush();
}

void SetupRC()
{
	glClearColor(0.0, 0.0, 1.0, 0.0);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-100.0, 100.0, -100.0, 100.0, -100.0, 100.0);
}