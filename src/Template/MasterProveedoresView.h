#pragma once
#include "afxwin.h"
#include "afxdtctl.h"
#include "afxcmn.h"

#include "../miselaneos/miselaneos.h"

// CMasterProveedoresView form view

class CMasterProveedoresView : public CFormView
{
	DECLARE_DYNCREATE(CMasterProveedoresView)
	CConector *m_pConector;
	DWORD	m_dwAlmacen;
	enum {
		query_productos=1,
		query_proveedores,

	};

protected:
	CMasterProveedoresView();
	virtual ~CMasterProveedoresView();

public:
	enum { IDD = IDD_MASTERPROVEEDORESVIEW };
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);

	DECLARE_MESSAGE_MAP()
public:
	virtual void OnInitialUpdate();
public:
	CEditXP m_ENumero;
public:
	CDateTimeCtrl m_DTFecha;
public:
	CComboBoxXP m_CBProducto;
public:
	CButtonXP m_BAgregar;
public:
	CMyListCtrl m_LCProductos;
public:
	CButtonXP m_BAceptar;
public:
	CButtonXP m_BCancelar;
	LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
public:
	afx_msg void OnDestroy();
public:
	afx_msg void OnBnClickedBagregar();
public:
	afx_msg void OnBnClickedBaceptar();
public:
	afx_msg void OnBnClickedBcancelar();
	virtual void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);
	afx_msg void OnAlmacen();
public:
	CComboBoxXP m_CBProveedor;
public:
	afx_msg void OnEnKillfocusEnumero();
};


