#pragma once
#include "afxcmn.h"



// CEstadoView form view

class CEstadoView : public CFormView
{
	DECLARE_DYNCREATE(CEstadoView)
	CConector *m_pConector;
	DWORD		m_dwAlmacen;
	CAlmacenState *m_pAlmacen;
	enum {
		query_productos=1,
	};
	CPtrArray	m_pProductos;

protected:
	CEstadoView();           // protected constructor used by dynamic creation
	virtual ~CEstadoView();

public:
	enum { IDD = IDD_ESTADOVIEW };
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
	CMyListCtrl m_LCElementos;
public:
	virtual void OnInitialUpdate();
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	void OnAlmacen();
protected:
	virtual void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);
};


