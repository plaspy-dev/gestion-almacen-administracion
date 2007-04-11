#pragma once



// CAlmacenView form view

class CAlmacenView : public CFormView
{
	DECLARE_DYNCREATE(CAlmacenView)

protected:
	CAlmacenView();           // protected constructor used by dynamic creation
	virtual ~CAlmacenView();

public:
	enum { IDD = IDD_ALMACENVIEW };
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
};


