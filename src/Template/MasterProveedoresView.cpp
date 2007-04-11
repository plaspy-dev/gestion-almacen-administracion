// MasterProveedoresView.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "MasterProveedoresView.h"


// CMasterProveedoresView

IMPLEMENT_DYNCREATE(CMasterProveedoresView, CFormView)

CMasterProveedoresView::CMasterProveedoresView()
	: CFormView(CMasterProveedoresView::IDD)
{
	m_dwAlmacen=0;
}

CMasterProveedoresView::~CMasterProveedoresView()
{
}

void CMasterProveedoresView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENUMERO, m_ENumero);
	DDX_Control(pDX, IDC_DFECHA, m_DTFecha);
	DDX_Control(pDX, IDC_CPRODUCTO, m_CBProducto);
	DDX_Control(pDX, IDC_BAGREGAR, m_BAgregar);
	DDX_Control(pDX, IDC_LPRODCUTOS, m_LCProductos);
	DDX_Control(pDX, IDC_BACEPTAR, m_BAceptar);
	DDX_Control(pDX, IDC_BCANCELAR, m_BCancelar);
	DDX_Control(pDX, IDC_CPROVEEDOR, m_CBProveedor);
}

BEGIN_MESSAGE_MAP(CMasterProveedoresView, CFormView)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BAGREGAR, &CMasterProveedoresView::OnBnClickedBagregar)
	ON_BN_CLICKED(IDC_BACEPTAR, &CMasterProveedoresView::OnBnClickedBaceptar)
	ON_BN_CLICKED(IDC_BCANCELAR, &CMasterProveedoresView::OnBnClickedBcancelar)
	ON_COMMAND(ID_BIR, OnAlmacen)
	ON_EN_KILLFOCUS(IDC_ENUMERO, &CMasterProveedoresView::OnEnKillfocusEnumero)
END_MESSAGE_MAP()


// CMasterProveedoresView diagnostics

#ifdef _DEBUG
void CMasterProveedoresView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CMasterProveedoresView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CMasterProveedoresView message handlers

void CMasterProveedoresView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Master de proveedores");
	m_pConector= (CConector *)AfxGetMainWnd()->SendMessage(WM_QUERYCONECTOR);
	
	m_LCProductos.AddColumn("Producto");
	m_LCProductos.AddColumn("Lote");


	CQuery query("productos");
	query["id"]="id";
	query["nombre"]="nombre";
	query["descripcion"]="descripcion";
	query["unidad"]="unidad";
	m_pConector->Query(query.GetSelect(),query_productos,this);

	query.SetTabla("terceros");
	query.Clean();
	query+="id";
	query+="codigo";
	query+="nombre";

	m_pConector->Query(query.GetSelect("tipo=2"),query_proveedores,this);
}

LRESULT CMasterProveedoresView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage mess(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(mess.GetID()==query_productos){
				CItemAlmacen *item= new CItemAlmacen(
					atoi(mess["id"]),
					mess["nombre"],
					mess["descripcion"],
					mess["unidad"]
				);
				m_CBProducto.SetItemData(m_CBProducto.AddString(item->GetNombre()), (DWORD_PTR)item);
			}else if(mess.GetID()==query_proveedores) {
				m_CBProveedor.SetItemData(m_CBProveedor.AddString(mess["codigo"]),atoi(mess["id"]));
				m_CBProveedor.SetItemData(m_CBProveedor.AddString(mess["nombre"]),atoi(mess["id"]));
			}
			break;
	}
	return 0;
}
void CMasterProveedoresView::OnDestroy()
{
	CFormView::OnDestroy();
	CItemAlmacen *item;
	for(int i=0; i<m_CBProducto.GetCount(); i++) {
		item= (CItemAlmacen *)m_CBProducto.GetItemData(i);
		delete item;
	}
	m_CBProducto.ResetContent();
}

void CMasterProveedoresView::OnBnClickedBagregar()
{
	if(m_CBProveedor.SelectedIndex==-1) {

		SetErrorEx(&m_CBProveedor, "Por favor seleccione un proveedor", 2, "master");
		return;
	}
	if(m_CBProducto.SelectedIndex==-1) {
		SetErrorEx(&m_CBProducto, "Por favor seleccione un producto", 2, "master");
		return;
	}	
	CItemAlmacen *item= (CItemAlmacen *)m_CBProducto.SelectedData;
	int pos= m_LCProductos.AddItem(m_CBProducto.Text);

	CString lote;
	lote="generarAutomatico";
	m_LCProductos.Items[pos][1]=lote;
	m_LCProductos.SetItemData(pos, item->GetID());
	m_CBProducto.SelectedIndex=-1;
}

void CMasterProveedoresView::OnBnClickedBaceptar()
{
	
}

void CMasterProveedoresView::OnBnClickedBcancelar()
{
	m_CBProducto.Text="";
	m_CBProveedor.Text="";
	m_ENumero.Text="";
	m_LCProductos.DeleteAllItems();
}

void CMasterProveedoresView::OnAlmacen() {

	DWORD almacen= CToolBarAlmacen::GetAlmacen();
	if(m_dwAlmacen!=almacen) {
		m_dwAlmacen= almacen;
		OnBnClickedBcancelar();
	}
}


void CMasterProveedoresView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	CToolBarAlmacen::Show(bActivate);
	if(bActivate)
		OnAlmacen();
	CFormView::OnActivateView(bActivate, pActivateView, pDeactiveView);
}

void CMasterProveedoresView::OnEnKillfocusEnumero()
{
	
}
