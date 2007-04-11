// TercerosView.cpp : implementation file
//

#include "stdafx.h"
#include "miselaneos.h"
#include "TercerosView.h"

// CTercerosView

IMPLEMENT_DYNCREATE(CTercerosView, CFormView)

CTercerosView::CTercerosView()
	: CFormView(CTercerosView::IDD)
{
	m_nExiste=0;
}

CTercerosView::~CTercerosView()
{
}

void CTercerosView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENOMBRE, m_Enombre);
	DDX_Control(pDX, IDC_ECODIGO, m_Ecodigo);
	DDX_Control(pDX, IDC_EDIRECCION, m_Edireccion);
	DDX_Control(pDX, IDC_ETELEFONO, m_Etelefono);
	DDX_Control(pDX, IDC_ECONTACTO, m_Econtacto);
	DDX_Control(pDX, IDC_BACEPTAR, m_Baceptar);
	DDX_Control(pDX, IDC_BCANCELAR, m_Bcancelar);
	DDX_Control(pDX, IDC_LTERCEROS, m_CLterceros);
	DDX_Control(pDX, IDC_CTIPO, m_CBtipo);
}

BEGIN_MESSAGE_MAP(CTercerosView, CFormView)
	ON_MESSAGE(WM_MYSQL, OnMysqlMessage)
	ON_BN_CLICKED(IDC_BACEPTAR, &CTercerosView::OnBnClickedBaceptar)
	ON_BN_CLICKED(IDC_BCANCELAR, &CTercerosView::OnBnClickedBcancelar)
	ON_NOTIFY(NM_DBLCLK, IDC_LTERCEROS, &CTercerosView::OnNMDblclkLterceros)
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnEliminar)
	ON_NOTIFY(NM_RCLICK, IDC_LTERCEROS, &CTercerosView::OnNMRclickLterceros)
	ON_WM_SIZE()
	ON_EN_KILLFOCUS(IDC_ECODIGO, &CTercerosView::OnEnKillfocusEcodigo)
END_MESSAGE_MAP()


// CTercerosView diagnostics

#ifdef _DEBUG
void CTercerosView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CTercerosView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG

void CTercerosView::OnInitialUpdate(){
	CFormView::OnInitialUpdate();

	GetDocument()->SetTitle("Contactos");
	m_pConector = (CConector *)AfxGetMainWnd()->SendMessage( WM_QUERYCONECTOR);

	m_CBtipo.AddString("Cliente");
	m_CBtipo.AddString("Proveedor");
	m_CBtipo.SetItemData(0, 1);
	m_CBtipo.SetItemData(1, 2);

	m_CLterceros.InsertColumn(0, "Nombre", 0,100);
	m_CLterceros.InsertColumn(1, "Codigo", 0,100);
	m_CLterceros.InsertColumn(2, "Telefono", 0,100);
	m_CLterceros.InsertColumn(3, "Contacto", 0,100);
	m_CLterceros.InsertColumn(4, "Dirección", 0,100);
	m_CLterceros.InsertColumn(5, "Tipo", 0,100);
	m_CLterceros.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	m_CLterceros.SetMessageLista("No hay contactos");
	m_CLterceros.SetOrdenable();	

	OnLoadAll();
}

// CTercerosView message handlers

void CTercerosView::OnLoadAll(){
	CString query;
	CQuery queryTerceros("terceros");

	queryTerceros["id"]="id";
	queryTerceros["nombre"]="nombre";
	queryTerceros["codigo"]="codigo";
	queryTerceros["direccion"]="direccion";
	queryTerceros["telefono"]="telefono";
	queryTerceros["contacto"]="contacto";
	queryTerceros["tipo"]="tipo";

	query=queryTerceros.GetSelect("nReservado IS NULL OR nReservado!=-1");

	m_pConector->Query(query,query_loadlist,this);
}

LRESULT CTercerosView::OnMysqlMessage(WPARAM wParam, LPARAM lParam){
	CMySQLMessage mess(lParam);
	int idmess=mess.GetID();

	switch( wParam) {
		case QUERY_RESULT:
			if(idmess==query_loadlist){
				int pos=m_CLterceros.AddItem(mess["nombre"]);
				m_CLterceros.Text[pos][1]=mess["codigo"];
				m_CLterceros.Text[pos][2]=mess["telefono"];
				m_CLterceros.Text[pos][3]=mess["contacto"];
				m_CLterceros.Text[pos][4]=mess["direccion"];
				if(atoi(mess["tipo"])==1)
					m_CLterceros.Text[pos][5]="Cliente";
				else
					m_CLterceros.Text[pos][5]="Proveedor";
				m_CLterceros.SetItemData(pos, atoi(mess["id"]));
			} else if(idmess==query_inserttercero){
				for(int i=0; i<m_CLterceros.GetItemCount();i++){
					if(m_CLterceros.GetItemData(i)==0){
						m_CLterceros.SetItemData(i,atoi(mess[0]));
						break;
					}
				}
			}
			break;
		case THREAD_END:
			if(idmess==query_loadlist) {
				m_CLterceros.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CTercerosView::OnBnClickedBaceptar()
{
	if(m_Enombre.Text.IsEmpty()){
		SetErrorEx(&m_Enombre, "Introduzca un Nombre", 2);
		return;	
	}

	if(m_Ecodigo.Text.IsEmpty()){
		SetErrorEx(&m_Ecodigo, "Introduzca un numero de identificacion valido", 2);
		return;
	}

	CString query;
	CQuery queryTerceros("terceros");

	queryTerceros["nombre"]=m_Enombre.Text;
	queryTerceros["codigo"]=m_Ecodigo.Text;
	queryTerceros["direccion"]=m_Edireccion.Text;
	queryTerceros["telefono"]=m_Etelefono.Text;
	queryTerceros["contacto"]=m_Econtacto.Text;
	
	CString tipo;
	tipo.Format("%d",m_CBtipo.GetItemData(m_CBtipo.GetCurSelEx()));
	queryTerceros["tipo"]=tipo;

	if(m_nExiste) {
		CString condicion;
		condicion.Format("id=%d",m_nExiste);
		query=queryTerceros.GetUpdate(condicion);

		int ntemp;
		for(int i=0; i<m_CLterceros.GetItemCount();i++){
			ntemp=m_CLterceros.GetItemData(i);
			if(ntemp==m_nExiste){
				m_CLterceros.Text[i][0]=m_Enombre.Text;
				m_CLterceros.Text[i][1]=m_Ecodigo.Text;
				m_CLterceros.Text[i][2]=m_Edireccion.Text;
				m_CLterceros.Text[i][3]=m_Etelefono.Text;
				m_CLterceros.Text[i][4]=m_Econtacto.Text;
				m_CLterceros.Text[i][5]=m_CBtipo.Text;
				break;
			}
		}
	} else {
		query = queryTerceros.GetInsert();

		int pos = m_CLterceros.GetItemCount();
		m_CLterceros.InsertItem(pos, m_Enombre.Text);
		m_CLterceros.Text[pos][1]=m_Ecodigo.Text;
		m_CLterceros.Text[pos][2]=m_Etelefono.Text;
		m_CLterceros.Text[pos][3]=m_Econtacto.Text;
		m_CLterceros.Text[pos][4]=m_Edireccion.Text;
		m_CLterceros.Text[pos][5]=m_CBtipo.Text;
	}
	m_pConector->Query(query,query_inserttercero,this);
	m_CLterceros.AutoSizeColumns();

	OnBnClickedBcancelar();
}

void CTercerosView::OnBnClickedBcancelar()
{
	m_Enombre.Text="";
	m_Ecodigo.Text="";
	m_Etelefono.Text="";
	m_Econtacto.Text="";
	m_Edireccion.Text="";
	m_CBtipo.Text="";
	
	m_nExiste = 0;
}

void CTercerosView::OnNMDblclkLterceros(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	if( pNMListView->iItem == -1 || pNMListView->iSubItem == -1) 
		return;
	OnEditar();
	*pResult = 0;
}

void CTercerosView::OnEliminar(){
	int index= m_CLterceros.GetNextItem(-1, LVIS_SELECTED);
	if(index==-1)
		return;

	if(MessageBox("Esta seguro de eliminar los elementos", NULL, MB_YESNO)==IDNO)
		return;
	CQuery query("terceros");
	query["nReservado"]="-1";
	CString temp;

	while((index= m_CLterceros.GetNextItem(-1, LVIS_SELECTED))!=-1) {

		temp.Format("id=%d", m_CLterceros.GetItemData(index));
		m_pConector->Query(query.GetUpdate(temp), 0, this);
		m_CLterceros.DeleteItem(index);
	}
}

void CTercerosView::OnEditar(){
	int index= m_CLterceros.GetNextItem(-1, LVIS_SELECTED);
	if(index==-1)
		return;
	m_Enombre.Text=m_CLterceros.Text[index][0];
	m_Ecodigo.Text=m_CLterceros.Text[index][1];
	m_Etelefono.Text=m_CLterceros.Text[index][2];
	m_Econtacto.Text=m_CLterceros.Text[index][3];
	m_Edireccion.Text=m_CLterceros.Text[index][4];
	m_CBtipo.Text=m_CLterceros.Text[index][5];

	m_nExiste=m_CLterceros.GetItemData(index);
}
void CTercerosView::OnNMRclickLterceros(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	if( pNMListView->iItem == -1 || pNMListView->iSubItem == -1) 
		return;
	int index= pNMListView->iItem;

	CNewMenu menu;
	menu.CreatePopupMenu();

	menu.AppendMenu(MF_STRING, 2000, "&Editar");
	menu.AppendMenu(MF_STRING, 2001, "Eliminar");
	menu.SetDefaultItem(2000);
	menu.AppendMenu(MF_SEPARATOR);
	m_CLterceros.GetMenuContextual(&menu);

	POINT point;
	GetCursorPos(&point);
	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());

	*pResult = 0;
}

void CTercerosView::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);
	if(::IsWindow(m_CLterceros)) {
		CRect rect;
		m_CLterceros.GetWindowRect(rect);
		ScreenToClient(rect);
		rect.right= cx-5;
		rect.bottom= cy-5;
		m_CLterceros.MoveWindow(rect);
	}
}
void CTercerosView::OnEnKillfocusEcodigo()
{
	if(m_Ecodigo.Text.IsEmpty()){
		return;
	}
	CString codigo=m_Ecodigo.Text;
	for(int i=0; i<m_CLterceros.GetItemCount();i++){
		if(!codigo.Compare(m_CLterceros.Text[i][1])){
			m_Enombre.Text=m_CLterceros.Text[i][0];
			m_Etelefono.Text=m_CLterceros.Text[i][2];
			m_Econtacto.Text=m_CLterceros.Text[i][3];
			m_Edireccion.Text=m_CLterceros.Text[i][4];
			m_CBtipo.Text=m_CLterceros.Text[i][5];

			m_nExiste=m_CLterceros.GetItemData(i);
			return;
		}
	}
	m_Enombre.Text="";
	m_Etelefono.Text="";
	m_Econtacto.Text="";
	m_Edireccion.Text="";
	m_CBtipo.Text="";

}
