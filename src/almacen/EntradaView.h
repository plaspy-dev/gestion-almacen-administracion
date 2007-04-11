#pragma once
#include "afxwin.h"
#include "afxcmn.h"

#include <Conector/Conector.h>
#include <JPrint/JPrint.h>
#include "afxdtctl.h"

// CEntradaView form view

class CEntradaView : public CFormView
{	
	DECLARE_DYNCREATE(CEntradaView)
	enum {
		query_loadlist=1,
		query_entrada,
		query_proveedores,
		query_productos
	};
	CConector	*m_pConector;
	CListDemoViewPrint *m_pListPrint;
	int m_nExisteEntrada;
	int m_nExisteEntradaItem;
	DWORD	m_dwAlmacen;

protected:
	CEntradaView();           // protected constructor used by dynamic creation
	virtual ~CEntradaView();

public:
	enum { IDD = IDD_ENTRADAVIEW };
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	LRESULT OnMysqlMessage(WPARAM wParam, LPARAM lParam);
	void loadProveedor();
	void loadProducto();

	DECLARE_MESSAGE_MAP()
public:
	CEditXP m_Enumero;
public:
	CComboBoxXP m_CBproveedor;
public:
	CComboBoxXP m_CBproductos;
public:
	CEditFloat m_Ecantidad;
public:
	CEditXP m_Elote;
public:
	CListCtrlSize m_CLproductos;
public:
	CButtonXP m_Bagregar;
public:
	CButtonXP m_Baceptar;
public:
	CButtonXP m_Bcancelar;
public:
	CStatic m_SProductos;
public:
	CDateTimeCtrl m_DEfecha;
public:
	CMiscelaneosEx m_pProductos;
public:
	CStatic m_Sunidad;
public:
	afx_msg void OnBnClickedBagregar();
public:
	virtual void OnInitialUpdate();
public:
	afx_msg void OnCbnSelchangeCproductos();
public:
	afx_msg void OnEnKillfocusEnumero();
public:
	afx_msg void OnBnClickedBcancelar();
public:
	afx_msg void OnBnClickedBaceptar1();
public:
	afx_msg void OnNMDblclkLproductos(NMHDR *pNMHDR, LRESULT *pResult);
public:
	afx_msg void OnNMRclickLproductos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnEliminar();
	afx_msg void OnEditar();
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
protected:
	//Print
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnUpdatePrint(CCmdUI *pCmdUI);
	// guardar
	afx_msg void OnGuardar();
	// toolBar
	virtual void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);
	afx_msg void OnAlmacen();
	CAlmacenState	*m_pAlmacen;
};


