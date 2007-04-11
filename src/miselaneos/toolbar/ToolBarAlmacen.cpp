#include "StdAfx.h"
#include "ToolBarAlmacen.h"
# include "../miselaneos.h"
# include <ResourceDLL.h>
# include "../resource.h"

CToolBarAlmacen *CToolBarAlmacen::m_pThis= NULL;

CToolBarAlmacen::CToolBarAlmacen(void)
{
	m_pUsuario=NULL;
	m_pAlmacenes= NULL;
	m_pUsuario=NULL;
	m_dwAlmancen=-2;
	m_bVisible=false;
}

CToolBarAlmacen::~CToolBarAlmacen(void)
{
}

BEGIN_MESSAGE_MAP(CToolBarAlmacen, CToolBarXP)
	ON_WM_TIMER()
	ON_WM_DESTROY()
	ON_UPDATE_COMMAND_UI(ID_BIR, OnUpdateIr)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_COMMAND(ID_STRASLADOS, OnTraslados)
	ON_CBN_KILLFOCUS(ID_CBALMACEN, OnCbAlmacenKillFocus)
	ON_NOTIFY_EX_RANGE(TTN_NEEDTEXTW, 0, 0xFFFF, OnToolTipText)
	ON_NOTIFY_EX_RANGE(TTN_NEEDTEXTA, 0, 0xFFFF, OnToolTipText)
END_MESSAGE_MAP()

void CToolBarAlmacen::Clean() {

	if(m_pThis)
		delete m_pThis;
	m_pThis= NULL;
}

bool CToolBarAlmacen::GetControles() {

	// static
	CRect rect;
	GetItemRect(1, &rect);
	rect.right= rect.left+ 50;

	if(!m_SAlmacen.Create("Almacén", WS_VISIBLE | SS_CENTERIMAGE /*| WS_CHILD*/, rect, this, ID_SALMACEN))
		return false;
	SetButtonInfo(1, ID_SALMACEN, TBBS_SEPARATOR, rect.Width());
	m_SAlmacen.SetFont(CFont::FromHandle ((HFONT)::GetStockObject (DEFAULT_GUI_FONT)));

	// combobox
	GetItemRect(2, &rect);
	rect.right= rect.left+ 120;
	if(!m_CBAlmacen.Create(CBS_DROPDOWN|WS_VISIBLE|WS_TABSTOP|WS_VSCROLL,rect, this, ID_CBALMACEN))
		return false;
	m_CBAlmacen.SetWindowText("Cargando...");
	m_CBAlmacen.EnableWindow(false);
	SetButtonInfo(2, ID_CBALMACEN, TBBS_SEPARATOR, rect.Width());

	// resumen
	SetButtonInfo(4, ID_BRESUMEN, TBSTYLE_BUTTON | TBSTYLE_DROPDOWN, 4);
	// ver
	SetButtonInfo(5, ID_BVER, TBSTYLE_BUTTON | TBSTYLE_DROPDOWN, 5);

	// los traslados es un static
	GetItemRect(6, &rect);
	rect.right= rect.left+ 120;
	if(!m_STraslados.Create("50 traslados pendientes", WS_VISIBLE | SS_CENTERIMAGE, rect, this, ID_STRASLADOS))
		return false;
	m_STraslados.SetFont(CFont::FromHandle ((HFONT)::GetStockObject (DEFAULT_GUI_FONT)));
	m_STraslados.SetUnderline(true);
	SetButtonInfo(6, ID_STRASLADOS, TBBS_SEPARATOR, rect.Width());
	m_STraslados.SetWindowText("");
	return true;
}

void CToolBarAlmacen::OnResumen(CWnd *parent) {


	CNewMenu menu;
	menu.CreatePopupMenu();

	int estilo= AfxGetApp()->GetProfileInt("arbol", "stat", 0)==0 ? MF_CHECKED : 0;
	menu.AppendMenu(estilo, 4100, "Ninguno");
	estilo= AfxGetApp()->GetProfileInt("arbol", "stat", 0)==1 ? MF_CHECKED : 0;
	menu.AppendMenu(estilo, 4103, "Cuenta");
	estilo= AfxGetApp()->GetProfileInt("arbol", "stat", 0)==2 ? MF_CHECKED : 0;
	menu.AppendMenu(estilo, 4102, "Suma");
	estilo= AfxGetApp()->GetProfileInt("arbol", "stat", 0)==3 ? MF_CHECKED : 0;
	menu.AppendMenu(estilo, 4101, "Promedio");
	estilo= AfxGetApp()->GetProfileInt("arbol", "stat", 0)==4 ? MF_CHECKED : 0;
	menu.AppendMenu(estilo, 4104, "Máximo");
	estilo= AfxGetApp()->GetProfileInt("arbol", "stat", 0)==5 ? MF_CHECKED : 0;
	menu.AppendMenu(estilo, 4105, "Mínimo");

	CRect rect;
	m_pThis->GetItemRect(4, rect);
	m_pThis->ClientToScreen( rect);

	m_pThis->SetButtonStyle (4, m_pThis->GetButtonStyle (4)|TBBS_INDETERMINATE);
	m_pThis->UpdateWindow();
	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, rect.left, rect.bottom, parent);
	m_pThis->SetButtonStyle (4, m_pThis->GetButtonStyle (4)&~TBBS_INDETERMINATE);
}

void CToolBarAlmacen::OnVer(CWnd *parent) {

	CNewMenu menu;
	menu.CreatePopupMenu();

	int estilo= AfxGetApp()->GetProfileInt("estado", "ver", 0)==0 ? MF_CHECKED : 0;
	menu.AppendMenu(estilo, 5100, "Disponibles");
	estilo= AfxGetApp()->GetProfileInt("estado", "ver", 0)==1 ? MF_CHECKED : 0;
	menu.AppendMenu(estilo, 5101, "Teléfonos");
	estilo= AfxGetApp()->GetProfileInt("estado", "ver", 0)==2 ? MF_CHECKED : 0;
	menu.AppendMenu(estilo, 5102, "Repuestos");
	estilo= AfxGetApp()->GetProfileInt("estado", "ver", 0)==4 ? MF_CHECKED : 0;
	menu.AppendMenu(estilo, 5103, "No Disponibles");
	estilo= AfxGetApp()->GetProfileInt("estado", "ver", 0)==8 ? MF_CHECKED : 0;
	menu.AppendMenu(estilo, 5104, "Todo");

	CRect rect;
	m_pThis->GetItemRect(5, rect);
	m_pThis->ClientToScreen( rect);

	m_pThis->SetButtonStyle (5, m_pThis->GetButtonStyle (5)|TBBS_INDETERMINATE);
	m_pThis->UpdateWindow();

	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, rect.left, rect.bottom, parent);
	m_pThis->SetButtonStyle (5, m_pThis->GetButtonStyle (5)&~TBBS_INDETERMINATE);
}

CToolBarAlmacen *CToolBarAlmacen::GetToolBar(CString viewname) {
	
	if(!m_pThis) {

		m_pThis= new CToolBarAlmacen();
		if(!viewname.IsEmpty())
			m_pThis->m_saVistas.Add(viewname);
		// aqui comienza el toolbar
		CMDIFrameWndXP *main= (CMDIFrameWndXP *)AfxGetMainWnd();
		ASSERT(main);

		CResourceDLL *res= new CResourceDLL();
		if (! m_pThis->CreateEx(main, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
			| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_HIDE_INPLACE | CBRS_SIZE_DYNAMIC, 
			CRect(0,0,0,0), IDR_ALMACEN) ||
			!m_pThis->LoadToolBar(IDR_ALMACEN))
		{
			TRACE0("No se pudo crear la barra de herramientas del almacén\n");
			delete m_pThis;
			m_pThis= NULL;
		} else {
			delete res;
			m_pThis->EnableToolTips(true);
			m_pThis->EnableDocking(CBRS_ALIGN_ANY);
			main->DockControlBar(m_pThis, AFX_IDW_DOCKBAR_TOP);
			CRect rect;
			m_pThis->GetWindowRect(rect);
			rect.OffsetRect(10, 0);
			main->DockControlBar(m_pThis, AFX_IDW_DOCKBAR_TOP,rect);

			VERIFY(m_pThis->GetControles());

			m_pThis->m_pUsuario= (CUsuario *)AfxGetMainWnd()->SendMessage(WM_QUERYUSUARIO);
			m_pThis->m_pConector= (CConector *) AfxGetMainWnd()->SendMessage(WM_QUERYCONECTOR);

			m_pThis->m_pConector->Query("SELECT id,nombre FROM shared WHERE nReservado=3 AND (szReservado IS NULL OR szReservado!=-1)"
				, query_almacen, m_pThis);

			AfxGetApp()->WriteProfileInt("almaceno", "checkt", 1);

			m_pThis->SetTimer(ID_STRASLADOS, 2000, NULL);
		}
	} else {
		if(!viewname.IsEmpty())
			m_pThis->m_saVistas.Add(viewname);
		m_pThis->m_pDockSite->SendMessage(WM_COMMAND, ID_BIR);
	}
	return m_pThis;
}

void CToolBarAlmacen::SetTexto(CString texto/*=""*/) {

	m_pThis->m_STraslados.SetWindowText(texto);
	m_pThis->m_STraslados.EnableWindow(!texto.IsEmpty());
	m_pThis->m_STraslados.SetURL("");
}

bool CToolBarAlmacen::IsViewAlmacen() {

	CWnd *mdi;
	for(mdi= AfxGetMainWnd()->GetTopWindow() ; mdi; mdi= mdi->GetNextWindow()) {
		char wndClass[32];
		::GetClassName(*mdi, wndClass, 32);
		if (strncmp(wndClass, "MDIClient", 32) == 0) 
			break;
	}
	if(mdi==NULL) {
		ASSERT(false);
		return false;
	}

	mdi= mdi->GetTopWindow();
	if( mdi&& mdi->IsKindOf(RUNTIME_CLASS(CMDIChildWnd))) {

		CView *view= ((CMDIChildWnd *) mdi)->GetActiveView();
		if(view) {
			for(int i=0;i<m_saVistas.GetCount(); i++) {
				if(m_saVistas[i].Compare(view->GetRuntimeClass()->m_lpszClassName)==0)
					return true;
			}
		}
	}
	return false;
}

CAlmacenState *CToolBarAlmacen::Show(bool show/*=true*/) {

	if(m_pThis) {
		
		if(!show && m_pThis->IsViewAlmacen())
			show= true;
		m_pThis->m_bVisible= show;
		m_pThis->ShowWindow(show ? SW_NORMAL : SW_HIDE );
		CMDIFrameWndXP *main= (CMDIFrameWndXP *)AfxGetMainWnd();
		ASSERT(main);
		main->RecalcLayout();
	}
	return &m_pThis->m_pAlmacen;
}

void CToolBarAlmacen::OnCbAlmacenKillFocus() {

	m_pDockSite->SendMessage(WM_COMMAND, ID_BIR);
}

void CToolBarAlmacen::OnTimer(UINT_PTR nIDEvent)
{
	if(nIDEvent==ID_STRASLADOS) {

		UpdateAlmacen();
	}
	CToolBarXP::OnTimer(nIDEvent);
}

CString CToolBarAlmacen::GetNombreAlmacen() {
	
	CString texto;
	m_pThis->m_CBAlmacen.GetWindowText(texto);
	return texto;
}

DWORD CToolBarAlmacen::GetAlmacen(bool silent/*=true*/) {

	if(!m_pThis)
		GetToolBar();
	ASSERT(m_pThis);
	int almacen= m_pThis->m_CBAlmacen.GetCurSelEx();
	if(almacen==-1) {
		if(silent) {
			return m_pThis->m_dwAlmancen;
		}
		if(!m_pThis->m_CBAlmacen.SetSelData(m_pThis->m_dwAlmancen))
			return -2;
		m_pThis->MessageBox("Por favor seleccione un almacén de la lista");
		m_pThis->m_CBAlmacen.SetFocus();
		return -2;
	}
	almacen = m_pThis->m_CBAlmacen.GetItemData(almacen);
	if(m_pThis->m_dwAlmancen!=almacen) {

		m_pThis->m_pAlmacen.RemoveAll();
		SetTexto("");
		m_pThis->m_pTraslados.DeleteAll();
		m_pThis->m_dwAlmancen=almacen;
		m_pThis->UpdateAlmacen();
	}
	return m_pThis->m_dwAlmancen;
}

void CToolBarAlmacen::UpdateAlmacen() {

	if((int)m_pThis->m_dwAlmancen<0)
		return;
	m_pThis->KillTimer(ID_STRASLADOS);
	m_pThis->m_pConector->KillQuery(-1, m_pThis);
	m_pThis->m_CBAlmacen.SetRange(0,1);

	CString temp;
	// actualizamos el almacen
	m_pThis->m_pConector->Query(CToolBarAlmacen::GetItems(m_pThis->m_dwAlmancen), query_items, m_pThis);
}

void CToolBarAlmacen::OnDestroy()
{
	KillTimer(ID_STRASLADOS);
	AfxGetApp()->WriteProfileInt("almacent", "last", m_dwAlmancen);
	CToolBarXP::OnDestroy();
	delete this;
}

void CToolBarAlmacen::OnUpdateIr(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_CBAlmacen.IsWindowEnabled());
}

LRESULT CToolBarAlmacen::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	MySQLMessage mensaje(lParam);

	switch(wParam) {
		case QUERY_COUNT2:
			if(mensaje.GetID()==query_items) {
				m_CBAlmacen.SetPos(0);
				m_CBAlmacen.SetRange(0, mensaje.GetCount()+1);
			}
			break;
		case QUERY_TITLE:
			if(mensaje.GetID()==query_items) {
				m_pAlmacen.RemoveAll();
			} else if(mensaje.GetID()==query_almacen) {
				m_CBAlmacen.ResetContent();
			}
			break;
		case QUERY_RESULT:
			if(mensaje.GetID()==query_items) {

				/*query["item"]="item";
				query["cantidad"]="cantidad";
				query["lote"]="lote";*/

				m_pAlmacen.Add(new CItemAlmacen(
					atoi(mensaje["item"]),
					mensaje["lote"],
					atof(mensaje["cantidad"])
				));
				m_CBAlmacen.Step();
			} else if(mensaje.GetID()==query_almacen) {
				m_CBAlmacen.SetItemData(
					m_CBAlmacen.AddString(mensaje["nombre"]),
					atoi(mensaje["id"]));
			}
			break;
		case THREAD_END:
			if(mensaje.GetID()==query_items) {
				m_pDockSite->SendMessage(WM_COMMAND, ID_BIR);
				m_pThis->SetTimer(ID_STRASLADOS, 
#ifdef _DEBUG
					20000
#else
					300000
#endif
					, NULL);
				m_CBAlmacen.SetPos(m_CBAlmacen.GetMaximo());
				m_CBAlmacen.EnableWindow(m_pUsuario->Pertenece(1));
			} else if(mensaje.GetID()) {
				if( m_pUsuario->Pertenece(1)) 
					m_CBAlmacen.AddString(AfxGetApp()->GetProfileString("almaceno", "ajuste", "Ajustes"));
				// almacenes cargados
				if( m_pUsuario->Pertenece(1)) {
					int almacen= AfxGetApp()->GetProfileInt("almacent", "last", -1);
					if(almacen==-1 || !m_CBAlmacen.SetSelData(almacen)) 
						m_CBAlmacen.SetSelData(m_pUsuario->GetData());
					m_CBAlmacen.EnableWindow(true);
				} else {
					m_CBAlmacen.SetSelData(m_pUsuario->GetData());
				}
				GetAlmacen();
			}
			break;
	}
	return 0;
}

void CToolBarAlmacen::OnTraslados() {

}

CString CToolBarAlmacen::GetItems(DWORD almacen) {

	CString temp;
	temp.Format("aestado%d", almacen);

	CQuery query(temp);
	
	query["item"]="item";
	query["cantidad"]="cantidad";
	query["lote"]="lote";

	return query.GetSelect();
}

bool CToolBarAlmacen::SetAlmacen(DWORD almacen) {

	if(m_pThis) {
		if(m_pThis->m_pUsuario->Pertenece(1)) {
			m_pThis->m_CBAlmacen.SelectedData= almacen;
			return true;
		}
		return m_pThis->m_dwAlmancen==almacen;
	}
	return false;
}

CProgressComboBox *CToolBarAlmacen::GetComboBox() {

	return m_pThis ? &m_pThis->m_CBAlmacen : NULL;
}

BOOL CToolBarAlmacen::OnToolTipText(UINT, NMHDR* pNMHDR, LRESULT* pResult)
{
	ASSERT(pNMHDR->code == TTN_NEEDTEXTA || pNMHDR->code == TTN_NEEDTEXTW);
	// if there is a top level routing frame then let it handle the message
	if (GetRoutingFrame() != NULL) return FALSE;
	// to be thorough we will need to handle UNICODE versions of the message also !!
	TOOLTIPTEXTA* pTTTA = (TOOLTIPTEXTA*)pNMHDR;
	TOOLTIPTEXTW* pTTTW = (TOOLTIPTEXTW*)pNMHDR;
	CString strTipText,strStatus;
	UINT nID = pNMHDR->idFrom;

	if (pNMHDR->code == TTN_NEEDTEXTA && (pTTTA->uFlags & TTF_IDISHWND) ||
		pNMHDR->code == TTN_NEEDTEXTW && (pTTTW->uFlags & TTF_IDISHWND))
	{
		// idFrom is actually the HWND of the tool 
		nID = ::GetDlgCtrlID((HWND)nID);
	}

	if (nID != 0) // will be zero on a separator
	{
		switch(nID) {
			case ID_SALMACEN:
				strStatus="Almacén actual";
				strTipText="";
				break;
			case ID_CBALMACEN:
				strStatus="Almacén actual";
				strTipText="Almacén";
				break;
			case ID_BIR:
				strStatus="Selecciona el almacén";
				strTipText="Ir al Almacén";
				break;
			case ID_BATRAS:
				strStatus="Se devuelve a estado del almacén";
				strTipText="Atras";
				break;
			case ID_BVER:
				strStatus="Muestra teléfonos o repuestos";
				strTipText="Ver";
				break;
			case ID_STRASLADOS:
				strStatus="Muestra los traslados pendientes";
				strTipText="Traslados pendientes";
				break;
			case ID_BRESUMEN:
				strStatus="Muestra el resumen del árbol";
				strTipText="Resumen";
				break;
		}
#ifndef _UNICODE
		if (pNMHDR->code == TTN_NEEDTEXTA)
		{
			lstrcpyn(pTTTA->szText, strTipText, sizeof(pTTTA->szText));
		}
		else
		{
			_mbstowcsz(pTTTW->szText, strTipText, sizeof(pTTTW->szText));
		}
#else
		if (pNMHDR->code == TTN_NEEDTEXTA)
		{
			_wcstombsz(pTTTA->szText, strTipText,sizeof(pTTTA->szText));
		}
		else
		{
			lstrcpyn(pTTTW->szText, strTipText, sizeof(pTTTW->szText));
		}
#endif
		*pResult = 0;
		// bring the tooltip window above other popup windows
		::SetWindowPos(pNMHDR->hwndFrom, HWND_TOP, 0, 0, 0, 0,SWP_NOACTIVATE|SWP_NOSIZE|SWP_NOMOVE|SWP_NOOWNERZORDER);
		SetError(NULL, strStatus);
		return TRUE;
	}
	return FALSE;
}
