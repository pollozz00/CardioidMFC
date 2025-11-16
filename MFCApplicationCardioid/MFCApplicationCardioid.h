
// MFCApplicationCardioid.h: основной файл заголовка для приложения MFCApplicationCardioid
//
#pragma once

#ifndef __AFXWIN_H__
	#error "включить pch.h до включения этого файла в PCH"
#endif

#include "resource.h"       // основные символы


// CMFCApplicationCardioidApp:
// Сведения о реализации этого класса: MFCApplicationCardioid.cpp
//

class CMFCApplicationCardioidApp : public CWinAppEx
{
public:
	CMFCApplicationCardioidApp() noexcept;


// Переопределение
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

// Реализация
	UINT  m_nAppLook;
	BOOL  m_bHiColorIcons;

	virtual void PreLoadState();
	virtual void LoadCustomState();
	virtual void SaveCustomState();

	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern CMFCApplicationCardioidApp theApp;
