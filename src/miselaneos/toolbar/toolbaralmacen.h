#pragma once
#include <Componentes\Componentes.h>
# include <Conector/Conector.h>
# include "ProgressComboBox.h"
# include "HyperLinkToolBar.h"
# include "../AlmacenState.h"
# include "StaticToolBar.h"

# define ID_BIR	12783

class __declspec(dllexport) CToolBarAlmacen : public CToolBarXP
{
protected:
	enum {
		query_almacen=1,
		query_items
	};
	bool			IsViewAlmacen();
	bool			m_bVisible;
	static			CToolBarAlmacen *m_pThis;
	bool			GetControles();
	CStaticToolBar	m_SAlmacen;
	CProgressComboBox		m_CBAlmacen;
	CHyperLinkToolBar		m_STraslados;
	CMiscelaneosEx	*m_pAlmacenes;
	CUsuario		*m_pUsuario;
	CConector		*m_pConector;
	DWORD			m_dwAlmancen;
	CMiscelaneosEx  m_pTraslados;
	CAlmacenState	m_pAlmacen;
	CStringArray	m_saVistas;
public:
	CToolBarAlmacen(void);
public:
	~CToolBarAlmacen(void);
	static void Clean();
	static CToolBarAlmacen *GetToolBar(CString viewname="");
	static CAlmacenState *Show(bool show=true);
	static void OnResumen(CWnd *parent);
	static void OnVer(CWnd *parent);
	static DWORD GetAlmacen(bool silent=true);
	static void SetTexto(CString texto="");
	static CString GetNombreAlmacen();
	static CString GetItems(DWORD almacen);
	static bool	SetAlmacen(DWORD almacen);
	static CProgressComboBox *GetComboBox();
public:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg LRESULT OnMySQLMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnDestroy();
	afx_msg void OnUpdateIr(CCmdUI *pCmdUI);
	afx_msg void OnTraslados();
	static void UpdateAlmacen();
	void OnCbAlmacenKillFocus();
	afx_msg BOOL OnToolTipText(UINT nID, NMHDR* pNMHDR, LRESULT* pResult);
};
