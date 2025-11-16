
// MFCApplicationCardioidView.cpp: реализация класса CMFCApplicationCardioidView
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS можно определить в обработчиках фильтров просмотра реализации проекта ATL, эскизов
// и поиска; позволяет совместно использовать код документа в данным проекте.
#ifndef SHARED_HANDLERS
#include "MFCApplicationCardioid.h"
#endif

#include "MFCApplicationCardioidDoc.h"
#include "MFCApplicationCardioidView.h"

#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#define M_PI 3.14159265358979323846

// CMFCApplicationCardioidView

IMPLEMENT_DYNCREATE(CMFCApplicationCardioidView, CView)

BEGIN_MESSAGE_MAP(CMFCApplicationCardioidView, CView)
	// Стандартные команды печати
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CMFCApplicationCardioidView::OnFilePrintPreview)
	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
	ON_WM_CREATE()
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// Создание или уничтожение CMFCApplicationCardioidView

CMFCApplicationCardioidView::CMFCApplicationCardioidView() noexcept
{
	// TODO: добавьте код создания

}

CMFCApplicationCardioidView::~CMFCApplicationCardioidView()
{
}

BOOL CMFCApplicationCardioidView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: изменить класс Window или стили посредством изменения
	//  CREATESTRUCT cs	
	//AfxMessageBox(L"'+' - збiльшення ширини, '-' - зменшення ширини");

	return CView::PreCreateWindow(cs);
}

bool CMFCApplicationCardioidView::Init_3d()
{
	HGLRC		hrc;  // дескриптор OPENGL
	int pixelformat;

	CMainFrame* pp = (CMainFrame*)this->GetParentFrame();

	if ((pixelformat = ChoosePixelFormat(GetDC()->GetSafeHdc(), &(pp->pfd))) == 0 ||
		SetPixelFormat(GetDC()->GetSafeHdc(), pixelformat, &pp->pfd) == FALSE)
		return false;

	hrc = wglCreateContext(GetDC()->GetSafeHdc());// создание контекста
	wglMakeCurrent(GetDC()->GetSafeHdc(), hrc);   // установка контекста

	glEnable(GL_DEPTH_TEST); // активизация буфера глубины
	return true;
}

// Рисование CMFCApplicationCardioidView

//14. Кардіоїда. Зобразити кардіоїду за формулою. Змінювати масштаб і колір залежно від кута t.

// Математична формула кардіоїди (полярна):
// r(t) = a * (1 - cos(t))
// 
// Перетворення в декартові координати:
// x(t) = r(t) * cos(t) = a * (1 - cos(t)) * cos(t)
// y(t) = r(t) * sin(t) = a * (1 - cos(t)) * sin(t)

void CMFCApplicationCardioidView::OnDraw(CDC* /*pDC*/)
{
	CMFCApplicationCardioidDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;	

	float a = 1.0f;

	glClearColor(0, 0, 0, 0); //фон

	CRect rect;
	this->GetClientRect(&rect);

	glEnable(GL_DEPTH_TEST);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	gluPerspective(60.0, (float)rect.Width() / rect.Height(), 0.1, 100.0);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	gluLookAt(
		0.0, 0.0, 5.0,   // позиція камери
		0.0, 0.0, 0.0,   // на що дивимось
		0.0, 1.0, 0.0    // вгору
	);

	glRotatef(pDoc->rotation, 0, 0, 1);   // обертання
	
	glViewport(0, 0, rect.Width(), rect.Height());
	glLineWidth(pDoc->lineWidth);

	int points = 100;

	if (pDoc->lineFlag) {
		glEnable(GL_LINE_STIPPLE);
		glLineStipple(1, 0xF00F);
	}
	else glDisable(GL_LINE_STIPPLE);
	
	glBegin(GL_LINE_STRIP);
	for (int i = 0; i < points; i++)
	{
		float t = (float)i / points * (float)M_PI * 2.0f;  
		float radius = a*(1.0f - cos(t));				  

		float x = radius * cos(t);
		float y = radius * sin(t);

		float r = (cos(t) + 1.0f) * 0.5f;
		float g = (sin(t) + 1.0f) * 0.5f;
		float b = (sin(2.0f * t) + 1.0f) * 0.5f;

		glColor3f(r, g, b);
		glVertex2f(x / pDoc->scale,y / pDoc->scale);		
	}
	glEnd();
	
	SwapBuffers(wglGetCurrentDC()); // виведення з буферу 
}


// Печать CMFCApplicationCardioidView


void CMFCApplicationCardioidView::OnFilePrintPreview()
{
#ifndef SHARED_HANDLERS
	AFXPrintPreview(this);
#endif
}

BOOL CMFCApplicationCardioidView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// подготовка по умолчанию
	return DoPreparePrinting(pInfo);
}

void CMFCApplicationCardioidView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: добавьте дополнительную инициализацию перед печатью
}

void CMFCApplicationCardioidView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: добавьте очистку после печати
}

void CMFCApplicationCardioidView::OnRButtonUp(UINT /* nFlags */, CPoint point)
{
	ClientToScreen(&point);
	OnContextMenu(this, point);
}

void CMFCApplicationCardioidView::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
#ifndef SHARED_HANDLERS
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}


// Диагностика CMFCApplicationCardioidView

#ifdef _DEBUG
void CMFCApplicationCardioidView::AssertValid() const
{
	CView::AssertValid();
}

void CMFCApplicationCardioidView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CMFCApplicationCardioidDoc* CMFCApplicationCardioidView::GetDocument() const // встроена неотлаженная версия
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CMFCApplicationCardioidDoc)));
	return (CMFCApplicationCardioidDoc*)m_pDocument;
}
#endif //_DEBUG


// Обработчики сообщений CMFCApplicationCardioidView

BOOL CMFCApplicationCardioidView::Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext)
{
	// TODO: добавьте специализированный код или вызов базового класса

	return CView::Create(lpszClassName, lpszWindowName, dwStyle, rect, pParentWnd, nID, pContext);
}

int CMFCApplicationCardioidView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	if (!Init_3d())
	{
		MessageBox(L"Помилка ініціалізації графіки!!!",
			L"Увага", MB_ICONINFORMATION);
		return -1;
	}

	return 0;
}

void CMFCApplicationCardioidView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	CMFCApplicationCardioidDoc* pDoc = GetDocument();

	float rStep = 5.0f;
	float scaleStep = 0.1f;

	switch (nChar) {			
		case VK_LEFT:					//поворот ліворуч
			pDoc->rotation += rStep;
			break;			
		case VK_RIGHT:					//поворот праворуч
			pDoc->rotation -= rStep;
			break;		
		case VK_UP:						//збільшення скейлу
			pDoc->scale += scaleStep;
			break;
		case VK_DOWN:					//зменшення скейлу
			if (pDoc->scale < 0.01f) pDoc->scale = 0.01f;
			pDoc->scale -= scaleStep;
			break;
		case 'R':						// скидування до початкових значень
			pDoc->scale = 2.5f;
			pDoc->rotation = 0.0f;
			pDoc->lineWidth = 1.0f;
			pDoc->lineFlag = false;
			break;			
		case VK_OEM_PLUS:               //збільшення ширини лінії 
			pDoc->lineWidth += 0.5f;
			break;
		case VK_OEM_MINUS:				//зменшення ширини лінії
			pDoc->lineWidth -= 0.5f;
			break;		
		case 'F':
			pDoc->lineFlag = !pDoc->lineFlag;
	}
	
	if (pDoc->lineWidth < 1.0f) pDoc->lineWidth = 1.0f;
	if (pDoc->lineWidth > 5.0f) pDoc->lineWidth = 5.0f;

	Invalidate();

	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}
