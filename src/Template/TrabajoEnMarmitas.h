#pragma once



// CTrabajoEnMarmitas form view

class CTrabajoEnMarmitas : public CFormView
{
	DECLARE_DYNCREATE(CTrabajoEnMarmitas)

protected:
	CTrabajoEnMarmitas();           // protected constructor used by dynamic creation
	virtual ~CTrabajoEnMarmitas();

public:
	enum { IDD = IDD_TRABAJOENMARMITAS };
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


