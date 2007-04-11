// ProductosView.cpp : implementation file
//

#include "stdafx.h"
#include "miselaneos.h"
#include "ProductosView.h"


// CProductosView

IMPLEMENT_DYNCREATE(CProductosView, CFormView)

CProductosView::CProductosView()
	: CFormView(CProductosView::IDD)
{
	m_nExiste=0;
	m_pListPrint=NULL;
}

CProductosView::~CProductosView()
{
}

void CProductosView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EPRODUCTO, m_Eproducto);
	DDX_Control(pDX, IDC_EUNIDAD, m_Eunidad);
	DDX_Control(pDX, IDC_EDESCRIPCION, m_Edescripcion);
	DDX_Control(pDX, IDC_BACEPTAR, m_BAceptar);
	DDX_Control(pDX, IDC_BCANCELAR, m_BCancelar);
	DDX_Control(pDX, IDC_LPRODUCTOS, m_LCproductos);
}

BEGIN_MESSAGE_MAP(CProductosView, CFormView)
	ON_MESSAGE(WM_MYSQL, OnMysqlMessage)
	ON_BN_CLICKED(IDC_BACEPTAR, &CProductosView::OnBnClickedBaceptar)
	ON_BN_CLICKED(IDC_BCANCELAR, &CProductosView::OnBnClickedBcancelar)
	ON_NOTIFY(NM_DBLCLK, IDC_LPRODUCTOS, &CProductosView::OnNMDblclkLproductos)
	ON_NOTIFY(NM_RCLICK, IDC_LPRODUCTOS, &CProductosView::OnNMRclickLproductos)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LPRODUCTOS, &CProductosView::OnLvnKeydownLproductos)
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnEliminar)
	ON_WM_SIZE()
	// Print
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_PREVIEW, OnUpdatePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_DIRECT, OnUpdatePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdatePrint)
	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, OnFilePrintPreview)
	//End print
	// guardar
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE, OnUpdatePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS, OnUpdatePrint)
	ON_COMMAND(ID_FILE_SAVE, OnGuardar)
	ON_COMMAND(ID_FILE_SAVE_AS, OnGuardar)
END_MESSAGE_MAP()


// CProductosView diagnostics

#ifdef _DEBUG
void CProductosView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CProductosView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG

void CProductosView::OnInitialUpdate(){
	CFormView::OnInitialUpdate();

	GetDocument()->SetTitle("Poductos");
	m_pConector = (CConector *)AfxGetMainWnd()->SendMessage( WM_QUERYCONECTOR);

	m_LCproductos.InsertColumn(0, "Producto", 0,100);
	m_LCproductos.InsertColumn(1, "Unidad", 0,100);
	m_LCproductos.InsertColumn(2, "Descripción", 0,100);
	m_LCproductos.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	m_LCproductos.SetMessageLista("No hay productos");
	m_LCproductos.SetOrdenable();	

	OnLoadAll();
}

LRESULT CProductosView::OnMysqlMessage(WPARAM wParam, LPARAM lParam){
	CMySQLMessage mess(lParam);
	int idmess=mess.GetID();

	switch( wParam) {
		case QUERY_RESULT:
			if(idmess==query_loadlist){
				//int pos= m_LCproductos.GetItemCount();
				int pos= m_LCproductos.AddItem(mess["nombre"]);
				//m_LCproductos.InsertItem(pos, mess["nombre"]);
				m_LCproductos.Text[pos][1]=mess["unidad"];
				m_LCproductos.Text[pos][2]=mess["descripcion"];
				m_LCproductos.SetItemData(pos, atoi(mess["id"]));
			}else if(idmess==query_insertproducto){
				for(int i=0; i<m_LCproductos.GetItemCount();i++){
					if(m_LCproductos.GetItemData(i)==0){
						m_LCproductos.SetItemData(i,atoi(mess[0]));
						break;
					}
				}
			}
			break;
		case THREAD_END:
			if(idmess==query_loadlist) {
				m_LCproductos.AutoSizeColumns();
			}
			break;
	}

	return 0;
}
// CProductosView message handlers

void CProductosView::OnBnClickedBaceptar()
{
	if(m_Eproducto.Text.IsEmpty()){
			SetErrorEx(&m_Eproducto, "Introduzca un producto", 2);
		return;	
	}
	//CString condicion;
	//condicion.Format("nReservado=%d", 0)
	CString query;
	CQuery queryProductos("productos");

	queryProductos["nombre"]=m_Eproducto.Text;
	queryProductos["unidad"]=m_Eunidad.Text;
	queryProductos["descripcion"]=m_Edescripcion.Text;

	if(m_nExiste) {
		CString condicion;
		condicion.Format("id=%d",m_nExiste);
		query = queryProductos.GetUpdate(condicion);
		
		int ntemp;
		for(int i=0; i<m_LCproductos.GetItemCount();i++){
			ntemp=m_LCproductos.GetItemData(i);
			if(ntemp==m_nExiste){
				m_LCproductos.Text[i][0]=m_Eproducto.Text;
				m_LCproductos.Text[i][1]=m_Eunidad.Text;
				m_LCproductos.Text[i][2]=m_Edescripcion.Text;
				break;
			}
		}

	} else {
		query = queryProductos.GetInsert();

		int pos = m_LCproductos.GetItemCount();
		m_LCproductos.InsertItem(pos, m_Eproducto.Text);
		m_LCproductos.Text[pos][1]=m_Eunidad.Text;
		m_LCproductos.Text[pos][2]=m_Edescripcion.Text;
	}
	m_pConector->Query(query,query_insertproducto,this);
	m_LCproductos.AutoSizeColumns();

	OnBnClickedBcancelar();
}

void CProductosView::OnLoadAll(){
	CString query;

	CQuery queryAllProductos("productos");
	queryAllProductos["id"]="id";
	queryAllProductos["nombre"]="nombre";
	queryAllProductos["unidad"]="unidad";
	queryAllProductos["descripcion"]="descripcion";

	query=queryAllProductos.GetSelect("nReservado IS NULL OR nReservado!=-1");

	m_pConector->Query(query,query_loadlist,this);
}

void CProductosView::OnBnClickedBcancelar()
{
	// TODO: Add your control notification handler code here
	m_Eproducto.Text="";
	m_Eunidad.Text="";
	m_Edescripcion.Text="";

	m_nExiste = 0;
}

void CProductosView::OnNMDblclkLproductos(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	if( pNMListView->iItem == -1 || pNMListView->iSubItem == -1) 
		return;
	OnEditar();
	*pResult = 0;
}

void CProductosView::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);
	if(::IsWindow(m_LCproductos)) {
		CRect rect;
		m_LCproductos.GetWindowRect(rect);
		ScreenToClient(rect);
		rect.right= cx-5;
		rect.bottom= cy-5;
		m_LCproductos.MoveWindow(rect);
	}
}

void CProductosView::OnNMRclickLproductos(NMHDR *pNMHDR, LRESULT *pResult)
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
	m_LCproductos.GetMenuContextual(&menu);

	POINT point;
	GetCursorPos(&point);
	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());

	*pResult = 0;
}

void CProductosView::OnLvnKeydownLproductos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey==VK_DELETE) {
		OnEliminar();
	}
	*pResult = 0;
}

void CProductosView::OnEliminar() {

	int index= m_LCproductos.GetNextItem(-1, LVIS_SELECTED);
	if(index==-1)
		return;
	if(MessageBox("Esta seguro de eliminar los elementos", NULL, MB_YESNO)==IDNO)
		return;
	CQuery query("productos");
	query["nReservado"]="-1";
	CString temp;

	while((index= m_LCproductos.GetNextItem(-1, LVIS_SELECTED))!=-1) {

		temp.Format("id=%d", m_LCproductos.GetItemData(index));
		m_pConector->Query(query.GetUpdate(temp), 0, this);
		m_LCproductos.DeleteItem(index);
	}
}

void CProductosView::OnEditar() {

	int index= m_LCproductos.GetNextItem(-1, LVIS_SELECTED);
	if(index==-1)
		return;
	m_Eproducto.Text=m_LCproductos.Text[index][0];
	m_Eunidad.Text=m_LCproductos.Text[index][1];
	m_Edescripcion.Text=m_LCproductos.Text[index][2];
	m_nExiste = m_LCproductos.GetItemData(index);
}

//////////////////////////////////////////////////////////////////////
//Print Section

BOOL CProductosView::OnPreparePrinting(CPrintInfo* pInfo)
{

	// TODO:  call DoPreparePrinting to invoke the Print dialog box

	//return CFormView::OnPreparePrinting(pInfo);
	if( m_pListPrint)
		delete m_pListPrint;
	m_pListPrint= new CListDemoViewPrint();


	m_pListPrint->SetListCtrl(&m_LCproductos);
	m_pListPrint->SetAppName(CApplicacion::GetAppName());
	m_pListPrint->SetDocTitle(GetDocument()->GetTitle());
	// m_pListPrint->SetFooterIzq(m_pUsuario->GetNombre());

	CMyTime mytime(*((CTime *)AfxGetMainWnd()->SendMessage(WM_QUERYTIME)));

	m_pListPrint->SetFooter(mytime.GetFechaHora());

	m_pListPrint->SetFinal("Prueba muy larga");
	m_pListPrint->OnPreparePrinting(pInfo);

	m_pListPrint->SetMarginBottomPix(AfxGetApp()->GetProfileInt("printer", "cy", 20));
	m_pListPrint->SetMarginLeftPix(AfxGetApp()->GetProfileInt("printer", "x", 20));
	m_pListPrint->SetMarginRightPix(AfxGetApp()->GetProfileInt("printer", "cx", 20));
	m_pListPrint->SetMarginTopPix(AfxGetApp()->GetProfileInt("printer", "y", 20));

	return DoPreparePrinting(pInfo);
}

//////////////////////////////////////////////////////////////////////////
///End print section
void CProductosView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	// TODO: Add your specialized code here and/or call the base class

	m_pListPrint->OnBeginPrinting(pDC, pInfo);
}

void CProductosView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	// TODO: Add your specialized code here and/or call the base class

		m_pListPrint->OnPrint(pDC, pInfo);
}

void CProductosView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	// TODO: Add your specialized code here and/or call the base class

	m_pListPrint->OnEndPrinting(pDC, pInfo);
	if( m_pListPrint)
		delete m_pListPrint;
	m_pListPrint= NULL;

}

void CProductosView::OnUpdatePrint(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_LCproductos.GetItemCount());
}

void CProductosView::OnGuardar() {
	
	Exportar(&m_LCproductos, GetDocument()->GetTitle(), true);

}
