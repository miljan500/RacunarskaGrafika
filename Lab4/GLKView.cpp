
// GLKView.cpp : implementation of the CGLKView class
//

#include "stdafx.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "GLK.h"
#endif

#include "GLKDoc.h"
#include "GLKView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CGLKView

IMPLEMENT_DYNCREATE(CIND_19745View, CView)

BEGIN_MESSAGE_MAP(CIND_19745View, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_DESTROY()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// CGLKView construction/destruction

CIND_19745View::CIND_19745View()
{
	activeRotation = false;
	angle = 5.0;
}

CIND_19745View::~CIND_19745View()
{
}

BOOL CIND_19745View::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CGLKView drawing

void CIND_19745View::OnDraw(CDC* pDC)
{
	CGLKDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	m_glRenderer.DrawScene(pDC);
}


// CGLKView printing

BOOL CIND_19745View::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CIND_19745View::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CIND_19745View::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CGLKView diagnostics

#ifdef _DEBUG
void CIND_19745View::AssertValid() const
{
	CView::AssertValid();
}

void CIND_19745View::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CGLKDoc* CIND_19745View::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CGLKDoc)));
	return (CGLKDoc*)m_pDocument;
}
#endif //_DEBUG


// CGLKView message handlers


int CIND_19745View::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	CDC* pDC = GetDC();
	m_glRenderer.CreateGLContext(pDC);
	ReleaseDC(pDC);

	return 0;
}


void CIND_19745View::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	CDC* pDC = GetDC();
	m_glRenderer.Reshape(pDC, cx, cy);
	ReleaseDC(pDC);
}


void CIND_19745View::OnDestroy()
{
	CView::OnDestroy();

	CDC* pDC = GetDC();
	m_glRenderer.DestroyScene(pDC);
	ReleaseDC(pDC);	
}


BOOL CIND_19745View::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}


void CIND_19745View::OnInitialUpdate()
{
	CView::OnInitialUpdate();

	CDC* pDC = GetDC();
	m_glRenderer.PrepareScene(pDC);
	ReleaseDC(pDC);
}

void CIND_19745View::OnLButtonDown(UINT nFlags, CPoint point)
{
	activeRotation = true;
	lastCursorPosition = point;

	CView::OnLButtonDown(nFlags, point);
}

void CIND_19745View::OnLButtonUp(UINT nFlags, CPoint point)
{
	activeRotation = false;

	CView::OnLButtonUp(nFlags, point);
}

void CIND_19745View::OnMouseMove(UINT nFlags, CPoint point)
{
	if (activeRotation)
	{
		double sensitivity = 0.5;

		int dx = point.x - lastCursorPosition.x;
		int dy = point.y - lastCursorPosition.y;

		m_glRenderer.RotateView(dx * sensitivity, dy * sensitivity);

		lastCursorPosition = point;
		Invalidate();
	}

	CView::OnMouseMove(nFlags, point);
}

BOOL CIND_19745View::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	double zoomSensitivity = 1.0;

	if (zDelta > 0)
		m_glRenderer.ZoomView(-zoomSensitivity); 
	else
		m_glRenderer.ZoomView(zoomSensitivity);
	Invalidate();

	return CView::OnMouseWheel(nFlags, zDelta, pt);
}

void CIND_19745View::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	switch (nChar) {
	case '1': 
			m_glRenderer.RotateYellowPart(angle); 
		break;
	case '2':
			m_glRenderer.RotateYellowPart(-angle); 
		break;
	}
	Invalidate();
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}
