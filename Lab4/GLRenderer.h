#pragma once

class CIND_19745Renderer
{
public:
	CIND_19745Renderer(void);
	virtual ~CIND_19745Renderer(void);
		
	bool CreateGLContext(CDC* pDC);
	void PrepareScene(CDC* pDC);
	void Reshape(CDC* pDC, int w, int h);
	void DrawScene(CDC* pDC);
	void DestroyScene(CDC* pDC);

	void DrawSphere(double r, int nSegAlpha, int nSegBeta);
	void DrawCylinder(double h, double r1, double r2, int nSeg);
	void DrawCone(double h, double r, int nSeg);
	void DrawAxis(double width);
	void DrawGrid(double width, double height, int nSegW, int nSegH);
	void DrawBall(double r, int color);
	void DrawBond(double len, int type, bool yellow);

	void DrawFigure(double angle);
	
	void RotateView(double dXY, double dXZ);
	void ZoomView(double dR);
	void UpdateCameraPosition();

	void RotateYellowPart(double dAngle);

protected:
	HGLRC	 m_hrc; 

	double m_cameraR;
	double m_cameraAngleXY;
	double m_cameraAngleXZ;

	double m_eyex, m_eyey, m_eyez;

	double m_yellowPartAngle;
};
