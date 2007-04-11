#pragma once

#include<Conector/Conector.h>
#include "afxwin.h"
# include "resource.h"
// CAlmacenesView form view

class CAlmacenesView : public CFormView
{
	DECLARE_DYNCREATE(CAlmacenesView)
	enum {
		query_loadlist=1,
		query_insertalmacenes
	};
	CConector	*m_pConector;
	int m_nExiste;

protected:
	CAlmacenesView();           // protected constructor used by dynamic creation
	virtual ~CAlmacenesView();

public:
	enum { IDD = IDD_ALMACENESVIEW };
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
	void BuildAlmacen(int id);

	DECLARE_MESSAGE_MAP()
public:
	CEditXP m_Ealmacen;
public:
	CEditXP m_Edescripcion;
public:
	CButtonXP m_Baceptar;
public:
	CButtonXP m_Bcancelar;
public:
	CMyListCtrl m_CLalmacen;
public:
	afx_msg void OnBnClickedBaceptar();
public:
	afx_msg void OnBnClickedBcancelar();
public:
	afx_msg void OnNMDblclkLcalmacen(NMHDR *pNMHDR, LRESULT *pResult);
public:
	afx_msg void OnNMRclickLcalmacen(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnEditar();
	afx_msg void OnEliminar();
	afx_msg void OnCrearTablas();
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


