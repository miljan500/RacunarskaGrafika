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

protected:
	HGLRC	 m_hrc; //OpenGL Rendering Context 

};
