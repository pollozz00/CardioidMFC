
// MFCApplicationCardioidView.h: интерфейс класса CMFCApplicationCardioidView
//

#pragma once


class CMFCApplicationCardioidView : public CView
{
protected: // создать только из сериализации
	CMFCApplicationCardioidView() noexcept;
	DECLARE_DYNCREATE(CMFCApplicationCardioidView)

// Атрибуты
public:
	CMFCApplicationCardioidDoc* GetDocument() const;

// Операции
public:
	bool Init_3d();

// Переопределение
public:
	virtual void OnDraw(CDC* pDC);  // переопределено для отрисовки этого представления
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Реализация
public:
	virtual ~CMFCApplicationCardioidView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Созданные функции схемы сообщений
protected:
	afx_msg void OnFilePrintPreview();
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext = NULL);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
};

#ifndef _DEBUG  // версия отладки в MFCApplicationCardioidView.cpp
inline CMFCApplicationCardioidDoc* CMFCApplicationCardioidView::GetDocument() const
   { return reinterpret_cast<CMFCApplicationCardioidDoc*>(m_pDocument); }
#endif

