#pragma once



// COrdenProduccion form view

class COrdenProduccion : public CFormView
{
	DECLARE_DYNCREATE(COrdenProduccion)

protected:
	COrdenProduccion();           // protected constructor used by dynamic creation
	virtual ~COrdenProduccion();

public:
	enum { IDD = IDD_ORDENPRODUCCION };
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual void OnInitialUpdate();
};


