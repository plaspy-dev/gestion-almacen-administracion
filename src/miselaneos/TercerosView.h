#pragma once
#include<Conector/Conector.h>
#include"miselaneos.h"
#include "afxwin.h"
# include "resource.h"


// CTercerosView form view

class CTercerosView : public CFormView
{
	DECLARE_DYNCREATE(CTercerosView)
	enum {
		query_loadlist=1,
		query_inserttercero
	};
	CConector	*m_pConector;
	int m_nExiste;

public:
	virtual void OnInitialUpdate();

protected:
	CTercerosView();           // protected constructor used by dynamic creation
	virtual ~CTercerosView();
	LRESULT OnMysqlMessage(WPARAM wParam, LPARAM lParam);
	void OnLoadAll();

public:
	enum { IDD = IDD_TERCEROSVIEW };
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
	CEditXP m_Enombre;
public:
	CEditXP m_Ecodigo;
public:
	CEditXP m_Edireccion;
public:
	CEditXP m_Etelefono;
public:
	CEditXP m_Econtacto;
public:
	CComboBoxXP m_CBtipo;
public:
	CButtonXP m_Baceptar;
public:
	CButtonXP m_Bcancelar;
public:
	CMyListCtrl m_CLterceros;
public:
	afx_msg void OnBnClickedBaceptar();
public:
	afx_msg void OnBnClickedBcancelar();
public:
	afx_msg void OnNMDblclkLterceros(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnEditar();
	afx_msg void OnEliminar();
public:
	afx_msg void OnNMRclickLterceros(NMHDR *pNMHDR, LRESULT *pResult);
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);

public:
	afx_msg void OnEnKillfocusEcodigo();
};


