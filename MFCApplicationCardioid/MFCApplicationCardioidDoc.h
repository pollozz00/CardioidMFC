
// MFCApplicationCardioidDoc.h: интерфейс класса CMFCApplicationCardioidDoc 
//


#pragma once


class CMFCApplicationCardioidDoc : public CDocument
{
protected: // создать только из сериализации
	CMFCApplicationCardioidDoc() noexcept;
	DECLARE_DYNCREATE(CMFCApplicationCardioidDoc)

// Атрибуты
public:

// Операции
public:
	float rotation = 0.0f;
	float scale = 2.5f;
	float lineWidth = 1.0f;
	bool lineFlag = false;
// Переопределение
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
#ifdef SHARED_HANDLERS
	virtual void InitializeSearchContent();
	virtual void OnDrawThumbnail(CDC& dc, LPRECT lprcBounds);
#endif // SHARED_HANDLERS

// Реализация
public:
	virtual ~CMFCApplicationCardioidDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Созданные функции схемы сообщений
protected:
	DECLARE_MESSAGE_MAP()

#ifdef SHARED_HANDLERS
	// Вспомогательная функция, задающая содержимое поиска для обработчика поиска
	void SetSearchContent(const CString& value);
#endif // SHARED_HANDLERS
};
