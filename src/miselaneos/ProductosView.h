#pragma once

#include<Conector/Conector.h>
#include"miselaneos.h"
#include <JPrint/JPrint.h>
#include "afxwin.h"
#include "afxcmn.h"
# include "resource.h"
// CProductosView form view

class CProductosView : public CFormView
{
	DECLARE_DYNCREATE(CProductosView)
	enum {
		query_loadlist=1,
		query_insertproducto
	};
	CConector	*m_pConector;
	CListDemoViewPrint *m_pListPrint; 	
	int m_nExiste;

protected:
	CProductosView();           // protected constructor used by dynamic creation
	virtual ~CProductosView();

public:
	enum { IDD = IDD_PRODUCTOSVIEW };
		
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

public:
	virtual void OnInitialUpdate();

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	LRESULT OnMysqlMessage(WPARAM wParam, LPARAM lParam);
	void OnLoadAll();
	void OnUpdatePrint(CCmdUI *pCmdUI);

	DECLARE_MESSAGE_MAP()
public:
	CEditXP m_Eproducto;
public:
	CEditXP m_Eunidad;
public:
	CEditXP m_Edescripcion;
public:
	CButtonXP m_BAceptar;
public:
	CButtonXP m_BCancelar;
public:
	afx_msg void OnBnClickedBaceptar();
public:
	afx_msg void OnBnClickedBcancelar();
public:
	CMyListCtrl m_LCproductos;
public:
	afx_msg void OnNMDblclkLproductos(NMHDR *pNMHDR, LRESULT *pResult);
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
public:
	afx_msg void OnNMRclickLproductos(NMHDR *pNMHDR, LRESULT *pResult);
public:
	afx_msg void OnLvnKeydownLproductos(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnEliminar();
	afx_msg void OnEditar();
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	// guardar
	afx_msg void OnGuardar();
};


