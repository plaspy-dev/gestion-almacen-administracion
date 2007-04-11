// SalidaView.cpp : implementation file
//

#include "stdafx.h"
#include "almacen.h"
#include "SalidaView.h"


// CSalidaView

IMPLEMENT_DYNCREATE(CSalidaView, CFormView)

CSalidaView::CSalidaView()
	: CFormView(CSalidaView::IDD)
{
	m_nExisteSalida=0;
	m_nExisteSalidaItem=0;
	m_dwAlmacen=0;
}

CSalidaView::~CSalidaView()
{
	CItemAlmacen *item;
	for(int i=0; i<m_pProductos.GetCount(); i++) {
		item= (CItemAlmacen *)m_pProductos[i];
		delete item;
	}
}

void CSalidaView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_Enumero);
	DDX_Control(pDX, IDC_CBDESTINO, m_CBdestino);//destino
	DDX_Control(pDX, IDC_CPRODUCTOS, m_CBproductos);
	DDX_Control(pDX, IDC_ECANTIDAD, m_Ecantidad);
	DDX_Control(pDX, IDC_LPRODUCTOS, m_CLproductos);
	DDX_Control(pDX, IDC_BAGREGAR, m_Bagregar);
	DDX_Control(pDX, IDC_BACEPTAR1, m_Baceptar);
	DDX_Control(pDX, IDC_BCANCELAR, m_Bcancelar);
	DDX_Control(pDX, IDC_SLPRODUCTOS, m_SProductos);
	DDX_Control(pDX, IDC_DATETIMEPICKER1, m_DEfecha);
}

BEGIN_MESSAGE_MAP(CSalidaView, CFormView)
	ON_MESSAGE(WM_MYSQL, OnMysqlMessage)
	ON_BN_CLICKED(IDC_BAGREGAR, &CSalidaView::OnBnClickedBagregar)
	ON_CBN_SELCHANGE(IDC_CPRODUCTOS, &CSalidaView::OnCbnSelchangeCproductos)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CSalidaView::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDC_BCANCELAR, &CSalidaView::OnBnClickedBcancelar)
	ON_BN_CLICKED(IDC_BACEPTAR1, &CSalidaView::OnBnClickedBaceptar1)
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnEliminar)
	ON_NOTIFY(NM_DBLCLK, IDC_LPRODUCTOS, &CSalidaView::OnNMDblclkLproductos)
	ON_NOTIFY(NM_RCLICK, IDC_LPRODUCTOS, &CSalidaView::OnNMRclickLproductos)
	ON_WM_SIZE()
	// Print
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_PREVIEW, OnUpdatePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_DIRECT, OnUpdatePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdatePrint)
	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, OnFilePrintPreview)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE, OnUpdatePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS, OnUpdatePrint)
	//File
	ON_COMMAND(ID_FILE_SAVE, OnGuardar)
	ON_COMMAND(ID_FILE_SAVE_AS, OnGuardar)
	//Toolbar
	ON_COMMAND(ID_BIR, OnAlmacen)
END_MESSAGE_MAP()

// CSalidaView diagnostics

#ifdef _DEBUG
void CSalidaView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CSalidaView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG

void CSalidaView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();

	GetDocument()->SetTitle("Salida");
	m_pConector = (CConector *)AfxGetMainWnd()->SendMessage( WM_QUERYCONECTOR);
	m_Ecantidad.Mensaje="Cantidad";

	m_CLproductos.InsertColumn(0,"Producto",0,100);
	m_CLproductos.InsertColumn(1,"Cantidad",0,100);
	m_CLproductos.InsertColumn(2,"Lote",0,100);
	m_CLproductos.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	m_CLproductos.SetMessageLista("No hay productos");
	m_CLproductos.SetOrdenable();	
	m_CBproductos.Mensaje="productos";
	CRect rect;
	m_CLproductos.GetWindowRect(rect);
	m_CLproductos.SetMinSize(CSize(rect.Width(), rect.Height()));
	m_CLproductos.SetMaxSize(CSize(-1,-1));
	m_CLproductos.SetLabel(&m_SProductos);
	loadProveedor();	//ComboBox proveedor 
	
	CString query;
	CQuery queryProductos("productos");
	queryProductos["id"]="id";
	queryProductos["nombre"]="nombre";
	queryProductos["descripcion"]="descripcion";
	queryProductos["unidad"]="unidad";
	query=queryProductos.GetSelect();
	m_pConector->Query(query,query_productos,this);

	CToolBarAlmacen::GetToolBar(GetRuntimeClass()->m_lpszClassName);
}

// CSalidaView message handlers
void CSalidaView::loadProveedor()
{
	CString query;
	CQuery queryProveedores("terceros");
	queryProveedores["id"]="id";
	queryProveedores["nombre"]="nombre";
	query=queryProveedores.GetSelect("tipo=2");
	m_pConector->Query(query,query_proveedores,this);
}

CItemAlmacen *CSalidaView::FindProducto(DWORD id) {

	CItemAlmacen *item;
	for(int i=0; i<m_pProductos.GetCount(); i++) {
		item= (CItemAlmacen *)m_pProductos[i];
		if(item->GetID()==id)
			return item;
	}
	return NULL;
}

void CSalidaView::loadProducto()
{
	if(m_pAlmacen) {

		CWaitCursor wait;
		
		CString texto= m_CBproductos.Text;
		m_CBproductos.ResetContent();
		CItemAlmacen *item,*prod;
		for(int i=0; i<m_pAlmacen->GetCount(); i++) {
			item= (*m_pAlmacen)[i];
			prod= FindProducto(item->GetID());
			m_CBproductos.SetItemData(
				m_CBproductos.AddString((prod ? prod->GetNombre() : "") + " " + item->GetLote()),
				(DWORD)item);
		}
		m_CBproductos.Text=texto;
	}
}

void CSalidaView::OnBnClickedBcancelar()
{
	m_Enumero.Text="";
	m_CBdestino.Text="";
	m_CBproductos.Text="";
	m_Ecantidad.Text="";
	m_CLproductos.DeleteAllItems();

	m_CLproductos.UpdateSize();
	::RecalculateScroll(&m_Baceptar,this);
	::RecalculateScroll(&m_Baceptar,this);
}

void CSalidaView::OnCbnSelchangeCproductos() {

	if(m_CBproductos.SelectedIndex==-1) {
		m_Ecantidad.Mensaje="Cantidad";
		m_SProductos.SetWindowText("Productos");
	} else {
		// m_Ecantidad.Mensaje="Cantidad";
	}
}

LRESULT CSalidaView::OnMysqlMessage(WPARAM wParam, LPARAM lParam){
	CMySQLMessage mess(lParam);
	int idmess=mess.GetID();

	switch( wParam) {
		case QUERY_RESULT:
			if(idmess==query_loadlist){
				CItemAlmacen *item,*prod;
				prod= FindProducto(atoi(mess["item"]));
				
				int pos=m_CLproductos.AddItem(prod->GetNombre());
				m_CLproductos.Text[pos][1]=mess["cantidad"];
				m_CLproductos.Text[pos][2]=mess["lote"];	
				m_CLproductos.SetItemData(pos,(DWORD)new CItemAlmacen(atoi(mess["item"]),mess["lote"],atof(mess["cantidad"]),mess["id"]));
			} else if(idmess==query_proveedores){
				m_CBdestino.SetItemData(m_CBdestino.AddString(mess["nombre"]), atoi(mess["id"]));
			} else if(idmess==query_productos){
				m_pProductos.Add(new CItemAlmacen(
					atoi(mess["id"]),
					mess["nombre"],
					mess["descripcion"],
					mess["unidad"]
					));
			} else if(idmess==query_salida){
				m_nExisteSalida=atoi(mess["id"]);
				m_CBdestino.SelectedData=atoi(mess["destino"]);
				CMyTime tiempo(mess["fecha"]);
				m_DEfecha.SetTime(tiempo);
				//CArgar lista
				CString condicion,query;
				condicion.Format("salida=%s",mess["id"]);
				CQuery queryLoadList("salidaitems$$");
				queryLoadList["id"]="id";
				queryLoadList["item"]="item";
				queryLoadList["cantidad"]="cantidad";
				queryLoadList["lote"]="lote";
				query=queryLoadList.GetSelect(condicion);
				condicion.Format("%d",m_dwAlmacen);
				query.Replace("$$",condicion);
				m_pConector->Query(query,query_loadlist,this);
			}
			break;
		case QUERY_EMPTY:
			if(idmess==query_salida){
				m_nExisteSalida=0;
				m_CBdestino.Text="";
			}
			break;
		case THREAD_END:
			if(idmess==query_loadlist){
				m_CLproductos.AutoSizeColumns();
				m_CLproductos.UpdateSize();
				::RecalculateScroll(&m_Baceptar,this);
				::RecalculateScroll(&m_Baceptar,this);
			}
			break;
	}
	return 0;
}

void CSalidaView::OnBnClickedBagregar()
{
	if(m_CBproductos.GetCurSel()==-1){
		SetErrorEx(&m_CBproductos, "Selecione un producto", 2);
		return;
	}
	if(m_Ecantidad.Text.IsEmpty()){
		SetErrorEx(&m_Ecantidad, "Introduzca la cantidad", 2);
		return;
	}
	int pos=m_CLproductos.AddItem(m_CBproductos.Text);
	m_CLproductos.Text[pos][1]=m_Ecantidad.Text;
	
	CItemAlmacen *prod;
	prod=(CItemAlmacen *)m_CBproductos.SelectedData;
	m_CLproductos.Text[pos][2]=prod->GetLote();
	m_CLproductos.SetItemData(pos,(DWORD)new CItemAlmacen(prod->GetID(),prod->GetLote(),atof(m_Ecantidad.GetNumero())));
	
	m_CBproductos.Text="";
	m_Ecantidad.Text="";
	
	m_CLproductos.UpdateSize();
	::RecalculateScroll(&m_Baceptar,this);
	::RecalculateScroll(&m_Baceptar,this);
}

void CSalidaView::OnEnKillfocusEnumero()
{
	m_CLproductos.DeleteAllItems();
	if(m_Enumero.Text.IsEmpty()){
		return;
	}
	if(m_dwAlmacen==-2){
		return;
	}
	CString query,condicion;
	condicion.Format("salida%d",m_dwAlmacen);
	CQuery querySalida(condicion);
	querySalida["id"]="id";
	querySalida["fecha"]="fecha";
	querySalida["destino"]="destino";
	condicion.Format("numero=%s",m_Enumero.Text);
	query=querySalida.GetSelect(condicion);
	m_pConector->Query(query,query_salida,this);
}

void CSalidaView::OnBnClickedBaceptar1()
{
	if(m_Enumero.Text.IsEmpty()){
		SetErrorEx(&m_Enumero, "Introduzca un numero de entrada", 2);
		return;	
	}
	if(m_CBdestino.GetItemData(m_CBdestino.GetCurSel())==-1){
		SetErrorEx(&m_CBdestino, "Elija un proveedor", 2);
		return;	
	}
	if(m_dwAlmacen==-2){
		SetErrorEx(&m_Baceptar, "Elija un almacen", 2);
		return;
	}
	CMyTime tiempo;
	CString query, condicion,destino,salida,tablaIndex;
	CStringArray valores;

	tablaIndex.Format("salida%d",m_dwAlmacen);
	CQuery querySalidaInsert(tablaIndex);
	querySalidaInsert["numero"]=m_Enumero.Text;
	m_DEfecha.GetTime(tiempo);
	querySalidaInsert["fecha"]=tiempo.GetFormatoMysql();
	destino.Format("%d",m_CBdestino.GetItemData(m_CBdestino.GetCurSel()));
	querySalidaInsert["destino"]=destino;// id proveedor

	if(m_nExisteSalida) {
		condicion.Format("id=%d",m_nExisteSalida);
		query = querySalidaInsert.GetUpdate(condicion);
	}else{
		query = querySalidaInsert.GetInsert();
	}
	m_pConector->Find(query,this);

	if(m_nExisteSalidaItem){
		salida.Format("%d",m_nExisteSalidaItem);
	} else {
		//Consultar id
		tablaIndex.Format("salida%d",m_dwAlmacen);
		CQuery querySalidaSelect(tablaIndex);
		querySalidaSelect["id"]="id";
		condicion.Format("numero=%s", m_Enumero.Text);
		query=querySalidaSelect.GetSelect(condicion);
		m_pConector->Find(query, this,&valores);
		salida=valores.GetAt(0);
	}

	tablaIndex.Format("salidaitems%d",m_dwAlmacen);
	CQuery querySalidaItemInsert(tablaIndex);
	CItemAlmacen *prod;
	for(int i=0; i<m_CLproductos.GetItemCount();i++){
		prod=(CItemAlmacen *)m_CLproductos.GetItemData(i);
		CString idsalidaitems;
		idsalidaitems.Format("%s",prod->GetIDMysql());
		if(idsalidaitems.IsEmpty()){
			CString temp;
			m_CBproductos.Text=m_CLproductos.Text[i][0];
			querySalidaItemInsert["salida"]=salida;
			temp.Format("%d",prod->GetID());
			querySalidaItemInsert["item"]=temp;
			temp.Format("%f",prod->GetCantidad());
			querySalidaItemInsert["cantidad"]=temp;
			querySalidaItemInsert["lote"]=prod->GetLote();
			query=querySalidaItemInsert.GetInsert();
			m_pConector->Query(query,0,this);
			m_CBproductos.Text="";
		}
	}
	OnBnClickedBcancelar();
}

void CSalidaView::OnNMDblclkLproductos(NMHDR *pNMHDR, LRESULT *pResult)
{
	OnEditar();
	*pResult = 0;
}

void CSalidaView::OnNMRclickLproductos(NMHDR *pNMHDR, LRESULT *pResult)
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
	m_CLproductos.GetMenuContextual(&menu);

	POINT point;
	GetCursorPos(&point);
	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());
	*pResult = 0;
}

void CSalidaView::OnEditar(){
	int index= m_CLproductos.GetNextItem(-1, LVIS_SELECTED);
	if(index==-1)
		return;
	m_CBproductos.Text=m_CLproductos.Text[index][0];
	m_Ecantidad.Text=m_CLproductos.Text[index][1];
}

void CSalidaView::OnEliminar(){
	int index= m_CLproductos.GetNextItem(-1, LVIS_SELECTED);
	if(index==-1)
		return;
	if(MessageBox("Esta seguro de eliminar los elementos", NULL, MB_YESNO)==IDNO)
		return;
	CString deleteWhere;
	while((index= m_CLproductos.GetNextItem(-1, LVIS_SELECTED))!=-1) {
		CItemAlmacen *prod;
		prod=(CItemAlmacen *)m_CLproductos.GetItemData(index);
		deleteWhere.Format("DELETE FROM salidaitems%d WHERE id=%d",m_dwAlmacen, prod->GetID());
		m_pConector->Query(deleteWhere,0,this);
		m_CLproductos.DeleteItem(index);
	}

	m_CLproductos.UpdateSize();
	::RecalculateScroll(&m_Baceptar,this);
	::RecalculateScroll(&m_Baceptar,this);
}

void CSalidaView::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);
}

//////////////////////////////////////////////////////////////////////
//Print Section

BOOL CSalidaView::OnPreparePrinting(CPrintInfo* pInfo)
{
	if( m_pListPrint)
		delete m_pListPrint;
	m_pListPrint= new CListDemoViewPrint();


	m_pListPrint->SetListCtrl(&m_CLproductos);
	m_pListPrint->SetAppName(CApplicacion::GetAppName());
	m_pListPrint->SetDocTitle(GetDocument()->GetTitle());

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

void CSalidaView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pListPrint->OnBeginPrinting(pDC, pInfo);
}

void CSalidaView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pListPrint->OnPrint(pDC, pInfo);
}

void CSalidaView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pListPrint->OnEndPrinting(pDC, pInfo);
	if( m_pListPrint)
		delete m_pListPrint;
	m_pListPrint= NULL;

}

void CSalidaView::OnUpdatePrint(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_CLproductos.GetItemCount());
}
//////////////////////////////////////////////////////////////////////////
// File section
void CSalidaView::OnGuardar() {

	Exportar(&m_CLproductos, GetDocument()->GetTitle(), true);

}

//////////////////////////////////////////////////////////////////////////
// toolbar section
void CSalidaView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	CToolBarAlmacen::Show(bActivate);
	if(bActivate)
		OnAlmacen();
	CFormView::OnActivateView(bActivate, pActivateView, pDeactiveView);
}

void CSalidaView::OnAlmacen() {

	DWORD almacen= CToolBarAlmacen::GetAlmacen();
	if(m_dwAlmacen!=almacen) {
		m_dwAlmacen= almacen;
		OnBnClickedBcancelar();
	}
	m_pAlmacen= CToolBarAlmacen::Show();
	loadProducto();
}
