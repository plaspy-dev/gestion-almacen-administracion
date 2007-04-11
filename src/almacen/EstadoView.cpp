// EstadoView.cpp : implementation file
//

#include "stdafx.h"
#include "almacen.h"
#include "EstadoView.h"


// CEstadoView

IMPLEMENT_DYNCREATE(CEstadoView, CFormView)

CEstadoView::CEstadoView()
	: CFormView(CEstadoView::IDD)
{
	m_dwAlmacen=0;
	m_pAlmacen=NULL;
}

CEstadoView::~CEstadoView()
{
	CItemAlmacen *item;
	for(int i=0; i<m_pProductos.GetCount(); i++) {
		item= (CItemAlmacen *)m_pProductos[i];
		delete item;
	}
}

void CEstadoView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LELEMENTOS, m_LCElementos);
}

BEGIN_MESSAGE_MAP(CEstadoView, CFormView)
	ON_MESSAGE(WM_MYSQL, OnMySQLMessage)
	ON_WM_SIZE()
	ON_COMMAND(ID_BIR, OnAlmacen)
END_MESSAGE_MAP()


// CEstadoView diagnostics

#ifdef _DEBUG
void CEstadoView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CEstadoView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CEstadoView message handlers

void CEstadoView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();

	m_pConector= (CConector *) AfxGetMainWnd()->SendMessage(WM_QUERYCONECTOR);

	GetDocument()->SetTitle("Estado");
	m_LCElementos.AddColumn("Producto");
	m_LCElementos.AddColumn("Lote");
	m_LCElementos.AddColumn("Cantidad", CMyListCtrl::tipocol_numero);
	m_LCElementos.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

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

LRESULT CEstadoView::OnMySQLMessage(WPARAM wParam, LPARAM lParam) {

	CMySQLMessage mess(lParam);
	switch(wParam) {
		case QUERY_RESULT:
			if(mess.GetID()==query_productos){
				m_pProductos.Add(new CItemAlmacen(
					atoi(mess["id"]),
					mess["nombre"],
					mess["descripcion"],
					mess["unidad"]
				));
			}
			break;
	}
	return 0;
}

void CEstadoView::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);
	if(::IsWindow(m_LCElementos)) {
		m_LCElementos.MoveWindow(5,5,cx-10,cy-10);
	}
}

void CEstadoView::OnAlmacen() {

	DWORD almacen= CToolBarAlmacen::GetAlmacen();
	if(m_dwAlmacen!=almacen) 
		m_dwAlmacen= almacen;
	m_pAlmacen= CToolBarAlmacen::Show();
	// fill all.
	if(m_pAlmacen) {

		CWaitCursor wait;
		m_LCElementos.DeleteAllItems();
		CItemAlmacen *item,*prod;
		for(int i=0; i<m_pAlmacen->GetCount(); i++) {
			item= (*m_pAlmacen)[i];

			CItemAlmacen *producto;
			for(int j=0; j<m_pProductos.GetCount(); j++) {
				producto= (CItemAlmacen *)m_pProductos[j];
				if(producto->GetID()==item->GetID()) {
					int pos= m_LCElementos.AddItem(producto->GetNombre());
					m_LCElementos.Items[pos][1]=item->GetLote();
					CString texto= CEditFloat::GetFormatNumber(item->GetCantidad());
					texto+=" " + producto->GetUnidad();
					m_LCElementos.Items[pos][2]=texto;
				}
			}
		}
	}
}


void CEstadoView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	CToolBarAlmacen::Show(bActivate);
	if(bActivate)
		OnAlmacen();
	CFormView::OnActivateView(bActivate, pActivateView, pDeactiveView);
}
