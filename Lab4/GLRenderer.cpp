#include "StdAfx.h"
#include "GLRenderer.h"
#include "GL\gl.h"
#include "GL\glu.h"
#include "GL\glaux.h"
#include "GL\glut.h"

#define ToRad(x) x*3.14/180;

#define COLOR_BG		0.5, 0.75,  1.0
#define COLOR_GRID		1.00, 1.00, 1.00

#define COLOR_AXIS_X	1.00, 0.00, 0.00
#define COLOR_AXIS_Y	0.00, 1.00, 0.00
#define COLOR_AXIS_Z	0.00, 0.00, 1.00

enum BallColor
{
	COLOR_RED = 1,
	COLOR_CYAN = 2,
	COLOR_WHITE = 3,
	COLOR_PINK = 4,
	COLOR_BLUE = 6
};

struct BallPaletteEntry
{
	int id;
	float r, g, b;
};

#define nColors 5

BallPaletteEntry BALL_PALETTE[nColors] =
{
	{ COLOR_RED,   0.90f, 0.20f, 0.20f },
	{ COLOR_CYAN,  0.10f, 0.80f, 0.80f },
	{ COLOR_WHITE, 0.95f, 0.95f, 0.95f },
	{ COLOR_PINK,  1.00f, 0.50f, 0.75f },
	{ COLOR_BLUE,  0.20f, 0.40f, 0.95f }
};

#define COLOR_POT		0.00, 0.80, 0.00  
#define COLOR_CACTUS	1.00, 0.60, 0.00  
#define COLOR_JOINT		1.00, 1.00, 1.00
#define COLOR_YELLOW	1.00, 1.00, 0.00  

#define SINGLE 0
#define CONE 1

CIND_19745Renderer::CIND_19745Renderer(void)
{
	m_cameraR = 15.0;
	m_cameraAngleXY = 0.0;
	m_cameraAngleXZ = 20.0;

	m_yellowPartAngle = 0.0;

	UpdateCameraPosition();
}

CIND_19745Renderer::~CIND_19745Renderer(void)
{
}

bool CIND_19745Renderer::CreateGLContext(CDC* pDC)
{
	PIXELFORMATDESCRIPTOR pfd ;
   	memset(&pfd, 0, sizeof(PIXELFORMATDESCRIPTOR));
   	pfd.nSize  = sizeof(PIXELFORMATDESCRIPTOR);
   	pfd.nVersion   = 1; 
   	pfd.dwFlags    = PFD_DOUBLEBUFFER | PFD_SUPPORT_OPENGL | PFD_DRAW_TO_WINDOW;   
   	pfd.iPixelType = PFD_TYPE_RGBA; 
   	pfd.cColorBits = 32;
   	pfd.cDepthBits = 24; 
   	pfd.iLayerType = PFD_MAIN_PLANE;
	
	int nPixelFormat = ChoosePixelFormat(pDC->m_hDC, &pfd);
	
	if (nPixelFormat == 0) return false; 

	BOOL bResult = SetPixelFormat (pDC->m_hDC, nPixelFormat, &pfd);
  	
	if (!bResult) return false; 

   	m_hrc = wglCreateContext(pDC->m_hDC); 

	if (!m_hrc) return false; 

	return true;	
}

void CIND_19745Renderer::PrepareScene(CDC *pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	
	glClearColor(COLOR_BG, 0.0);
	glEnable(GL_DEPTH_TEST);

	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CIND_19745Renderer::DrawScene(CDC *pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glLoadIdentity();

	gluLookAt(
		m_eyex, m_eyey, m_eyez,
		0.0, 3.5, 0.0,
		0.0, 1.0, 0.0			
	);

	DrawAxis(10.0);
	DrawGrid(10, 10, 10, 10);

	DrawFigure(m_yellowPartAngle);

	glFlush();

	SwapBuffers(pDC->m_hDC);

	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CIND_19745Renderer::Reshape(CDC *pDC, int w, int h)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	
	glViewport(0, 0, (GLsizei)w, (GLsizei)h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(50, (double)w / (double)h, 1, 100);
	glMatrixMode(GL_MODELVIEW);

	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CIND_19745Renderer::DestroyScene(CDC *pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);

	wglMakeCurrent(NULL,NULL); 
	if(m_hrc) 
	{
		wglDeleteContext(m_hrc);
		m_hrc = NULL;
	}
}

void CIND_19745Renderer::DrawSphere(double r, int nSegAlpha, int nSegBeta)
{
	double alphaStep = 180.0 / nSegAlpha;
	double betaStep = 360.0 / nSegBeta;

	for (double beta = 0; beta < 360; beta += betaStep)
	{
		glBegin(GL_TRIANGLE_STRIP);
		for (double alpha = -90; alpha <= 90 + alphaStep; alpha += alphaStep)
		{
			double radAlpha = ToRad(alpha);
			double radBeta = ToRad(beta);

			double x = r * cos(radAlpha) * cos(radBeta);
			double y = r * sin(radAlpha);
			double z = r * cos(radAlpha) * sin(radBeta);

			glNormal3d(x / r, y / r, z / r);
			glVertex3d(x, y, z);

			radBeta = ToRad(beta + betaStep);

			x = r * cos(radAlpha) * cos(radBeta);
			y = r * sin(radAlpha);
			z = r * cos(radAlpha) * sin(radBeta);

			glNormal3d(x / r, y / r, z / r);
			glVertex3d(x, y, z);
		}
		glEnd();
	}
}

void CIND_19745Renderer::DrawCylinder(double h, double r1, double r2, int nSeg)
{
	double angleStep = 360.0 / nSeg;

	glBegin(GL_TRIANGLE_FAN);
	{
		glVertex3d(0, 0, 0);
		for (double angle = 0; angle <= 360; angle += angleStep)
		{
			double rad = ToRad(angle);
			glVertex3d(r1 * cos(rad), 0, r1 * sin(rad));
		}
	}
	glEnd();

	glBegin(GL_TRIANGLE_FAN);
	{
		glVertex3d(0, h, 0);
		for (double angle = 0; angle <= 360; angle += angleStep)
		{
			double rad = ToRad(angle);
			glVertex3d(r2 * cos(rad), h, r2 * sin(rad));
		}
	}
	glEnd();

	glBegin(GL_TRIANGLE_STRIP);
	{
		for (double angle = 0; angle <= 360; angle += angleStep)
		{
			double rad = ToRad(angle);

			glVertex3d(r2 * cos(rad), h, r2 * sin(rad));
			glVertex3d(r1 * cos(rad), 0, r1 * sin(rad));
		}
	}
	glEnd();
}

void CIND_19745Renderer::DrawCone(double h, double r, int nSeg)
{
	double angleStep = 360.0 / nSeg;

	glBegin(GL_TRIANGLE_FAN);
	{
		glVertex3d(0, 0, 0);
		for (double angle = 0; angle <= 360; angle += angleStep)
		{
			double rad = ToRad(angle);
			glVertex3d(r * cos(rad), 0, r * sin(rad));
		}
	}
	glEnd();

	glBegin(GL_TRIANGLE_FAN);
	{
		glVertex3d(0, h, 0);
		for (double angle = 0; angle <= 360; angle += angleStep)
		{
			double rad = ToRad(angle);
			glNormal3d(cos(rad), 0, sin(rad));
			glVertex3d(r * cos(rad), 0, r * sin(rad));
		}
	}
	glEnd();
}

void CIND_19745Renderer::DrawAxis(double width)
{
	glLineWidth(2.0);
	glBegin(GL_LINES);
	{
		glColor3f(COLOR_AXIS_X);
		glVertex3d(0, 0.002, 0);
		glVertex3d(width, 0.002, 0);
		
		glColor3f(COLOR_AXIS_Y);
		glVertex3d(0, 0, 0);
		glVertex3d(0, width, 0);

		glColor3f(COLOR_AXIS_Z);
		glVertex3d(0, 0.002, 0);
		glVertex3d(0, 0.002, width);
	}
	glEnd();
	glLineWidth(1.0);
}

void CIND_19745Renderer::DrawGrid(double width, double height, int nSegW, int nSegH)
{
	double stepW = width / nSegW;
	double stepH = height / nSegH;

	double startW = -width / 2.;
	double startH = -height / 2.;

	glColor3f(COLOR_GRID);
	glBegin(GL_LINES);
	{
		for (int i = 0; i <= nSegW; i++)
		{
			glVertex3d(startW + i * stepW, 0, startH);
			glVertex3d(startW + i * stepW, 0, startH + height);
		}

		for (int i = 0; i <= nSegH; i++)
		{
			glVertex3d(startW, 0, startH + i * stepH);
			glVertex3d(startW + width, 0, startH + i * stepH);
		}
	}
	glEnd();
}

void CIND_19745Renderer::DrawBall(double r, int color)
{
	float cr, cg, cb;
	cr = cg = cb = 1;

	for (int i = 0; i < nColors; i++)
	{
		if (BALL_PALETTE[i].id == color)
		{
			cr = BALL_PALETTE[i].r;
			cg = BALL_PALETTE[i].g;
			cb = BALL_PALETTE[i].b;
			break;
		}
	}

	glColor3f(cr, cg, cb);
	DrawSphere(r, 50, 50);
}

void CIND_19745Renderer::DrawBond(double len, int type, bool yellow)
{
	if (yellow)
		glColor3f(1.0, 0.88, 0.0);
	else
		glColor3f(0.55, 0.55, 0.6);

	switch (type)
	{
	case SINGLE:
		DrawCylinder(len, 0.08, 0.08, 30);
		break;

	case CONE:
		DrawCone(len, 0.18, 30);
		break;
	}
}

void CIND_19745Renderer::DrawFigure(double angle)
{
	// K1 (0, 3.5, 0)
	glPushMatrix();
	glTranslated(0.0, 3.5, 0.0);
	DrawBall(0.5, COLOR_RED); // K1

	// --- K1 -> K2 -> K3 ---
	glPushMatrix();
	glRotated(90.0, 0.0, 1.0, 0.0);  
	glRotated(60.0, 0.0, 0.0, 1.0);
	DrawBond(1.5, SINGLE, false);
	glTranslated(0.0, 1.5, 0.0);
	DrawBall(0.3, COLOR_CYAN); // K2

	// K2 -> K3
	glPushMatrix();
	glRotated(0.0, 0.0, 1.0, 0.0);
	glRotated(60.0, 0.0, 0.0, 1.0);
	DrawBond(1.0, CONE, false);
	glTranslated(0.0, 1.0, 0.0);
	DrawBall(0.25, COLOR_WHITE); // K3
	glPopMatrix();

	glPopMatrix();

	// --- K1 -> K4 ---
	glPushMatrix();
	glRotated(180.0, 0.0, 1.0, 0.0);
	glRotated(105.0, 0.0, 0.0, 1.0);
	glRotated(angle, 0.0, 1.0, 0.0);
	DrawBond(1.75, SINGLE, true);
	glTranslated(0.0, 1.75, 0.0);
	DrawBall(0.25, COLOR_PINK); // K4

	// K4 -> K5 -> K6
	glPushMatrix();
	glRotated(60.0, 0.0, 1.0, 0.0);
	glRotated(50.0, 0.0, 0.0, 1.0);
	DrawBond(1.25, SINGLE, false);
	glTranslated(0.0, 1.25, 0.0);
	DrawBall(0.2, COLOR_CYAN); // K5

	// K5 -> K6
	glPushMatrix();
	glRotated(90.0, 0.0, 1.0, 0.0);
	glRotated(30.0, 0.0, 0.0, 1.0);
	DrawBond(1.25, SINGLE, false);
	glTranslated(0.0, 1.25, 0.0);
	DrawBall(0.3, COLOR_BLUE); // K6
	glPopMatrix();

	glPopMatrix();

	// K4 -> K7
	glPushMatrix();
	glRotated(300.0, 0.0, 1.0, 0.0);
	glRotated(80.0, 0.0, 0.0, 1.0);
	DrawBond(1.25, SINGLE, false);
	glTranslated(0.0, 1.25, 0.0);
	DrawBall(0.3, COLOR_RED); // K7
	glPopMatrix();

	// K4 -> K8
	glPushMatrix();
	glRotated(180.0, 0.0, 1.0, 0.0);
	glRotated(80.0, 0.0, 0.0, 1.0);
	DrawBond(1.5, SINGLE, false);
	glTranslated(0.0, 1.5, 0.0);
	DrawBall(0.2, COLOR_WHITE); // K8
	glPopMatrix();

	glPopMatrix();

	glPopMatrix();
}

void CIND_19745Renderer::RotateView(double dXY, double dXZ)
{
	m_cameraAngleXY += dXY;
	m_cameraAngleXZ += dXZ;

	if (m_cameraAngleXZ > 90) 
		m_cameraAngleXZ = 90;

	if (m_cameraAngleXZ < -90) 
		m_cameraAngleXZ = -90;

	UpdateCameraPosition();
}

void CIND_19745Renderer::ZoomView(double dR)
{
	m_cameraR += dR;
	if (m_cameraR < 2.0) 
		m_cameraR = 2.0;

	if (m_cameraR > 50.0) 
		m_cameraR = 50.0;

	UpdateCameraPosition();
}

void CIND_19745Renderer::UpdateCameraPosition()
{
	double radXY = ToRad(m_cameraAngleXY);
	double radXZ = ToRad(m_cameraAngleXZ);

	m_eyex = m_cameraR * cos(radXZ) * cos(radXY);
	m_eyey = m_cameraR * sin(radXZ);
	m_eyez = m_cameraR * cos(radXZ) * sin(radXY);
}

void CIND_19745Renderer::RotateYellowPart(double dAngle)
{
	m_yellowPartAngle += dAngle;
}