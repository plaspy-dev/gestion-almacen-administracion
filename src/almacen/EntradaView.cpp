// EntradaView.cpp : implementation file
//

#include "stdafx.h"
#include "almacen.h"
#include "EntradaView.h"


// CEntradaView

IMPLEMENT_DYNCREATE(CEntradaView, CFormView)

CEntradaView::CEntradaView()
	: CFormView(CEntradaView::IDD)
{
	m_nExisteEntrada=0;
	m_nExisteEntradaItem=0;
	m_dwAlmacen=0;
	m_pAlmacen=NULL;
}

CEntradaView::~CEntradaView()
{
}

void CEntradaView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_Enumero);
	DDX_Control(pDX, IDC_CBPROVEEDOR, m_CBproveedor);
	DDX_Control(pDX, IDC_CPRODUCTOS, m_CBproductos);
	DDX_Control(pDX, IDC_ECANTIDAD, m_Ecantidad);
	DDX_Control(pDX, IDC_ELOTE, m_Elote);
	DDX_Control(pDX, IDC_LPRODUCTOS, m_CLproductos);
	DDX_Control(pDX, IDC_BAGREGAR, m_Bagregar);
	DDX_Control(pDX, IDC_BACEPTAR1, m_Baceptar);
	DDX_Control(pDX, IDC_BCANCELAR, m_Bcancelar);
	DDX_Control(pDX, IDC_SLPRODUCTOS, m_SProductos);
	DDX_Control(pDX, IDC_DATETIMEPICKER1, m_DEfecha);
}

BEGIN_MESSAGE_MAP(CEntradaView, CFormView)
	ON_MESSAGE(WM_MYSQL, OnMysqlMessage)
	ON_BN_CLICKED(IDC_BAGREGAR, &CEntradaView::OnBnClickedBagregar)
	ON_CBN_SELCHANGE(IDC_CPRODUCTOS, &CEntradaView::OnCbnSelchangeCproductos)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CEntradaView::OnEnKillfocusEnumero)
	ON_BN_CLICKED(IDC_BCANCELAR, &CEntradaView::OnBnClickedBcancelar)
	ON_BN_CLICKED(IDC_BACEPTAR1, &CEntradaView::OnBnClickedBaceptar1)
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnEliminar)
	ON_NOTIFY(NM_DBLCLK, IDC_LPRODUCTOS, &CEntradaView::OnNMDblclkLproductos)
	ON_NOTIFY(NM_RCLICK, IDC_LPRODUCTOS, &CEntradaView::OnNMRclickLproductos)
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
	// ToolBar
	ON_COMMAND(ID_BIR, OnAlmacen)
END_MESSAGE_MAP()


// CEntradaView diagnostics

#ifdef _DEBUG
void CEntradaView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CEntradaView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG

void CEntradaView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();

	GetDocument()->SetTitle("Entrada");
	m_pConector = (CConector *)AfxGetMainWnd()->SendMessage( WM_QUERYCONECTOR);
	
	m_Elote.Mensaje="Lote";

	m_CLproductos.InsertColumn(0,"Producto",0,100);
	m_CLproductos.InsertColumn(1,"Cantidad",0,100);
	m_CLproductos.InsertColumn(2,"Lote",0,100);
	m_CLproductos.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	m_CLproductos.SetMessageLista("No hay productos");
	m_CLproductos.SetOrdenable();	
	m_CBproductos.Mensaje="Producto";
	m_Ecantidad.Mensaje="Cantidad";

	CRect rect;
	m_CLproductos.GetWindowRect(rect);
	m_CLproductos.SetMinSize(CSize(rect.Width(), rect.Height()));
	m_CLproductos.SetMaxSize(CSize(-1,-1));
	m_CLproductos.SetLabel(&m_SProductos);

	

	loadProveedor();	//ComboBox proveedor 
	loadProducto();		//ComboBox pruducto

	CToolBarAlmacen::GetToolBar(GetRuntimeClass()->m_lpszClassName);
}


// CEntradaView message handlers
void CEntradaView::loadProveedor()
{
	CString query;
	CQuery queryProveedores("terceros");
	queryProveedores["id"]="id";
	queryProveedores["nombre"]="nombre";
	query=queryProveedores.GetSelect("tipo=2");
	m_pConector->Query(query,query_proveedores,this);
}

void CEntradaView::loadProducto()
{
	CString query;
	CQuery queryProductos("productos");
	queryProductos["id"]="id";
	queryProductos["nombre"]="nombre";
	queryProductos["descripcion"]="descripcion";
	queryProductos["unidad"]="unidad";
	query=queryProductos.GetSelect();
	m_pConector->Query(query,query_productos,this);
}

void CEntradaView::OnBnClickedBcancelar()
{
	m_Enumero.Text="";
	m_CBproveedor.Text="";
	m_CBproductos.Text="";
	m_Ecantidad.Text="";
	m_Elote.Text="";
	m_CLproductos.DeleteAllItems();

	m_CLproductos.UpdateSize();
	::RecalculateScroll(&m_Baceptar,this);
	::RecalculateScroll(&m_Baceptar,this);
}

void CEntradaView::OnCbnSelchangeCproductos(){

	int index = m_CBproductos.SelectedIndex;
	if(index==-1){
		m_SProductos.SetWindowText("Productos");
		m_Ecantidad.Mensaje="Cantidad";
	} else {
		CMiscelaneosEx *info = (CMiscelaneosEx *)m_CBproductos.SelectedData;
		m_SProductos.SetWindowText(info->GetNombre());
		m_Ecantidad.Mensaje= info->GetExtra();
	}
}

LRESULT CEntradaView::OnMysqlMessage(WPARAM wParam, LPARAM lParam){
	CMySQLMessage mess(lParam);
	int idmess=mess.GetID();

	switch( wParam) {
		case QUERY_RESULT:
			if(idmess==query_loadlist){
				int pos=m_CLproductos.AddItem(mess["nombre"]);
				m_CLproductos.Text[pos][1]=mess["cantidad"];
				m_CLproductos.Text[pos][2]=mess["lote"];	
				m_CLproductos.SetItemData(pos,atoi(mess["id"]));
			} else if(idmess==query_proveedores){
				m_CBproveedor.SetItemData(m_CBproveedor.AddString(mess["nombre"]), atoi(mess["id"]));
			} else if(idmess==query_productos){
				m_CBproductos.SetItemData(m_CBproductos.AddString(mess["nombre"]), 
					(DWORD)m_pProductos.Add(mess["descripcion"],atoi(mess["id"]),mess["unidad"]));
			} else if(idmess==query_entrada){
				m_nExisteEntrada=atoi(mess["id"]);
				m_CBproveedor.SelectedData= atoi(mess["proveedor"]);
				CMyTime tiempo(mess["fecha"]);
				m_DEfecha.SetTime(tiempo);
				//CArgar lista
				CString condicion,query;
				condicion.Format("entradaitems$$.entrada=%s",mess["id"]);
				CQuery queryLoadList("entradaitems$$");
				queryLoadList["id"]="entradaitems$$.id";
				queryLoadList["nombre"]="productos.nombre";
				queryLoadList["cantidad"]="entradaitems$$.cantidad";
				queryLoadList["lote"]="entradaitems$$.lote";
				query=queryLoadList.GetSelect(condicion,"LEFT JOIN productos ON productos.id=entradaitems$$.item");
				condicion.Format("%d", m_dwAlmacen);
				query.Replace("$$", condicion);
				m_pConector->Query(query,query_loadlist,this);
			}
			break;
		case QUERY_EMPTY:
			if(idmess==query_entrada){
				m_nExisteEntrada=0;
				m_CBproveedor.Text="";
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

void CEntradaView::OnBnClickedBagregar()
{
	if(m_CBproductos.GetItemData(m_CBproductos.GetCurSel())==-1){
		SetErrorEx(&m_CBproductos, "Selecione un producto", 2);
		return;
	}
	if(m_Ecantidad.Text.IsEmpty()){
		SetErrorEx(&m_Ecantidad, "Introduzca la cantidad", 2);
		return;
	}
	if(m_Elote.Text.IsEmpty()){
		SetErrorEx(&m_Elote, "Introduzca el lote", 2);
		return;
	}
	int pos=m_CLproductos.AddItem(m_CBproductos.Text);
	m_CLproductos.Text[pos][1]=m_Ecantidad.Text;
	m_CLproductos.Text[pos][2]=m_Elote.Text;

	m_CBproductos.Text="";
	m_Ecantidad.Text="";
	m_Elote.Text="";

	m_CLproductos.UpdateSize();
	::RecalculateScroll(&m_Baceptar,this);
	::RecalculateScroll(&m_Baceptar,this);
}

void CEntradaView::OnEnKillfocusEnumero()
{
	m_CLproductos.DeleteAllItems();
	if(m_Enumero.Text.IsEmpty()){
		return;
	}
	if(m_dwAlmacen==-2){
		return;
	}

	CString query,condicion;
	condicion.Format("entrada%d", m_dwAlmacen);
	CQuery queryEntrada(condicion);
	queryEntrada["id"]="id";
	queryEntrada["fecha"]="fecha";
	queryEntrada["proveedor"]="proveedor";
	condicion.Format("numero=%s",m_Enumero.Text);
	query=queryEntrada.GetSelect(condicion);
	m_pConector->Query(query,query_entrada,this);
}

void CEntradaView::OnBnClickedBaceptar1()
{
	if(m_Enumero.Text.IsEmpty()){
		SetErrorEx(&m_Enumero, "Introduzca un numero de entrada", 2);
		return;	
	}
	if(m_CBproveedor.GetItemData(m_CBproveedor.GetCurSel())==-1){
		SetErrorEx(&m_CBproveedor, "Elija un proveedor", 2);
		return;	
	}
	if(m_dwAlmacen==-2){
		SetErrorEx(&m_Baceptar, "Elija un almacen", 2);
		return;
	}
	
	CMyTime tiempo;
	CString query, condicion,proveedor,entrada, tablaIndex;
	CStringArray valores;

	tablaIndex.Format("entrada%d",m_dwAlmacen);
	CQuery queryEntradaInsert(tablaIndex);
	queryEntradaInsert["numero"]=m_Enumero.Text;
	m_DEfecha.GetTime(tiempo);
	queryEntradaInsert["fecha"]=tiempo.GetFormatoMysql();
	proveedor.Format("%d",m_CBproveedor.GetItemData(m_CBproveedor.GetCurSel()));
	queryEntradaInsert["proveedor"]=proveedor;// id proveedor

	if(m_nExisteEntrada) {
		condicion.Format("id=%d",m_nExisteEntrada);
		query = queryEntradaInsert.GetUpdate(condicion);
	}else{
		query = queryEntradaInsert.GetInsert();
	}
	m_pConector->Find(query,this);

	if(m_nExisteEntrada){
		entrada.Format("%d",m_nExisteEntrada);
	} else {
		//Consultar id
		tablaIndex.Format("entrada%d",m_dwAlmacen);
		CQuery queryEntradaSelect(tablaIndex);
		queryEntradaSelect["id"]="id";
		condicion.Format("numero=%s", m_Enumero.Text);
		query=queryEntradaSelect.GetSelect(condicion);
		m_pConector->Find(query, this,&valores);
		entrada=valores.GetAt(0);
	}

	tablaIndex.Format("entradaitems%d",m_dwAlmacen);
	CQuery queryEntradaItemInsert(tablaIndex);
	for(int i=0; i<m_CLproductos.GetItemCount();i++){
		if(m_CLproductos.GetItemData(i)==0){
			queryEntradaItemInsert["entrada"]=entrada;
			m_CBproductos.Text=m_CLproductos.Text[i][0];
			CString temp;
			CMiscelaneosEx *info= (CMiscelaneosEx *) m_CBproductos.SelectedData;
			temp.Format("%d",info->GetData());
			queryEntradaItemInsert["item"]=temp;
			m_CBproductos.Text="";
			queryEntradaItemInsert["cantidad"]=CEditFloat::GetNormal(m_CLproductos.Text[i][1]);
			queryEntradaItemInsert["lote"]=m_CLproductos.Text[i][2];
			query=queryEntradaItemInsert.GetInsert();
			m_pConector->Query(query,0,this);
		}
	}
	OnBnClickedBcancelar();
	CToolBarAlmacen::UpdateAlmacen();
}

void CEntradaView::OnNMDblclkLproductos(NMHDR *pNMHDR, LRESULT *pResult)
{
	OnEditar();
	*pResult = 0;
}

void CEntradaView::OnNMRclickLproductos(NMHDR *pNMHDR, LRESULT *pResult)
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

void CEntradaView::OnEditar(){
	int index= m_CLproductos.GetNextItem(-1, LVIS_SELECTED);
	if(index==-1)
		return;
	m_CBproductos.Text=m_CLproductos.Text[index][0];
	m_Ecantidad.Text=m_CLproductos.Text[index][1];
	m_Elote.Text=m_CLproductos.Text[index][2];
}

void CEntradaView::OnEliminar(){
	int index= m_CLproductos.GetNextItem(-1, LVIS_SELECTED);
	if(index==-1)
		return;
	if(MessageBox("Esta seguro de eliminar los elementos selecionados", NULL, MB_YESNO)==IDNO)
		return;
	CString deleteWhere;
	while((index= m_CLproductos.GetNextItem(-1, LVIS_SELECTED))!=-1) {
		if(m_CLproductos.GetItemData(index)) { // No generar consulta sin necesidad
			deleteWhere.Format("DELETE FROM entradaitems%d WHERE id=%d", m_dwAlmacen, m_CLproductos.GetItemData(index));
			m_pConector->Query(deleteWhere,0,this);
			CToolBarAlmacen::UpdateAlmacen();
		}
		m_CLproductos.DeleteItem(index);//Actualizacion
	}

	m_CLproductos.UpdateSize();
	::RecalculateScroll(&m_Baceptar,this);
	::RecalculateScroll(&m_Baceptar,this);
}

void CEntradaView::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);
}

//////////////////////////////////////////////////////////////////////
//Print Section

BOOL CEntradaView::OnPreparePrinting(CPrintInfo* pInfo)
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

void CEntradaView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pListPrint->OnBeginPrinting(pDC, pInfo);
}

void CEntradaView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	m_pListPrint->OnPrint(pDC, pInfo);
}

void CEntradaView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	m_pListPrint->OnEndPrinting(pDC, pInfo);
	if( m_pListPrint)
		delete m_pListPrint;
	m_pListPrint= NULL;

}

void CEntradaView::OnUpdatePrint(CCmdUI *pCmdUI) {

	pCmdUI->Enable(m_CLproductos.GetItemCount());
}
//////////////////////////////////////////////////////////////////////////
// File section
void CEntradaView::OnGuardar() {

	Exportar(&m_CLproductos, GetDocument()->GetTitle(), true);

}
//////////////////////////////////////////////////////////////////////////
// toolbar section
void CEntradaView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	CToolBarAlmacen::Show(bActivate);
	if(bActivate)
		OnAlmacen();
	CFormView::OnActivateView(bActivate, pActivateView, pDeactiveView);
}

void CEntradaView::OnAlmacen() {

	DWORD almacen= CToolBarAlmacen::GetAlmacen();
	if(m_dwAlmacen!=almacen) {
		m_dwAlmacen= almacen;
		OnBnClickedBcancelar();
	}
	m_pAlmacen= CToolBarAlmacen::Show();
}

