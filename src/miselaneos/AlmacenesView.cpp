// AlmacenesView.cpp : implementation file
//

#include "stdafx.h"
#include "miselaneos.h"
#include "AlmacenesView.h"
#include <IOFile/IOFile.h>


// CAlmacenesView

IMPLEMENT_DYNCREATE(CAlmacenesView, CFormView)

CAlmacenesView::CAlmacenesView()
	: CFormView(CAlmacenesView::IDD)
{
	m_nExiste = 0;
}

CAlmacenesView::~CAlmacenesView()
{
}

void CAlmacenesView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EALMACEN, m_Ealmacen);
	DDX_Control(pDX, IDC_EDESCRIPCION, m_Edescripcion);
	DDX_Control(pDX, IDC_BACEPTAR, m_Baceptar);
	DDX_Control(pDX, IDC_BCANCELAR, m_Bcancelar);
	DDX_Control(pDX, IDC_LCALMACEN, m_CLalmacen);
}

BEGIN_MESSAGE_MAP(CAlmacenesView, CFormView)
	ON_MESSAGE(WM_MYSQL, OnMysqlMessage)
	ON_BN_CLICKED(IDC_BACEPTAR, &CAlmacenesView::OnBnClickedBaceptar)
	ON_BN_CLICKED(IDC_BCANCELAR, &CAlmacenesView::OnBnClickedBcancelar)
	ON_WM_SIZE()
	ON_COMMAND(2000, OnEditar)
	ON_COMMAND(2001, OnEliminar)
	ON_COMMAND(2002, OnCrearTablas)
	ON_NOTIFY(NM_DBLCLK, IDC_LCALMACEN, &CAlmacenesView::OnNMDblclkLcalmacen)
	ON_NOTIFY(NM_RCLICK, IDC_LCALMACEN, &CAlmacenesView::OnNMRclickLcalmacen)
END_MESSAGE_MAP()


// CAlmacenesView diagnostics

#ifdef _DEBUG
void CAlmacenesView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CAlmacenesView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG

void CAlmacenesView::OnInitialUpdate(){
	CFormView::OnInitialUpdate();

	GetDocument()->SetTitle("Almacenes");
	m_pConector = (CConector *)AfxGetMainWnd()->SendMessage( WM_QUERYCONECTOR);

	m_CLalmacen.InsertColumn(0,"Almacen",0,100);
	m_CLalmacen.InsertColumn(1,"Descripcion",0,100);
	m_CLalmacen.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	m_CLalmacen.SetMessageLista("No hay almacenes");
	m_CLalmacen.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	m_CLalmacen.SetMessageLista("No hay Almacenes");
	m_CLalmacen.SetOrdenable();	

	OnLoadAll();
}

// CAlmacenesView message handlers
LRESULT CAlmacenesView::OnMysqlMessage(WPARAM wParam, LPARAM lParam){
	CMySQLMessage mess(lParam);
	int idmess=mess.GetID();

	switch( wParam) {
		case QUERY_RESULT:
			if(idmess==query_loadlist){
				int pos= m_CLalmacen.AddItem(mess["nombre"]);
				m_CLalmacen.Text[pos][1]=mess["descripcion"];
				m_CLalmacen.SetItemData(pos, atoi(mess["id"]));
			} 
			break;
		case THREAD_END:
			if(idmess==query_loadlist) {
				m_CLalmacen.AutoSizeColumns();
			}
			break;
	}
	return 0;
}

void CAlmacenesView::OnLoadAll(){
	CString query;

	CQuery queryAlmacenes("shared");
	queryAlmacenes["id"]="id";
	queryAlmacenes["nombre"]="nombre";
	queryAlmacenes["descripcion"]="descripcion";

	query=queryAlmacenes.GetSelect("nReservado=3");

	m_pConector->Query(query,query_loadlist,this);
}
void CAlmacenesView::OnBnClickedBaceptar()
{
	if(m_Ealmacen.Text.IsEmpty()){
		SetErrorEx(&m_Ealmacen, "Introduzca un almacen", 2);
		return;	
	}

	CString query, id, condicion;
	CStringArray valores;
	CQuery queryAlmacenes("shared");

	queryAlmacenes["nombre"]=m_Ealmacen.Text;
	queryAlmacenes["descripcion"]=m_Edescripcion.Text;
	queryAlmacenes["nReservado"]="3";

	if(m_nExiste) {
		CString condicion;
		condicion.Format("id=%d",m_nExiste);
		query = queryAlmacenes.GetUpdate(condicion);

		int ntemp;
		for(int i=0; i<m_CLalmacen.GetItemCount();i++){
			ntemp=m_CLalmacen.GetItemData(i);
			if(ntemp==m_nExiste){
				m_CLalmacen.Text[i][0]=m_Ealmacen.Text;
				m_CLalmacen.Text[i][1]=m_Edescripcion.Text;
				break;
			}
		}
	}else {
		query = queryAlmacenes.GetInsert();
		
		int pos = m_CLalmacen.GetItemCount();
		m_CLalmacen.InsertItem(pos, m_Ealmacen.Text);
		m_CLalmacen.Text[pos][1]=m_Edescripcion.Text;
	}
	m_pConector->Find(query,this);

	condicion.Format("nombre='%s'",m_Ealmacen.Text);
	CQuery queryAlmacenesId("shared");
	queryAlmacenesId["id"]="id";
	query=queryAlmacenesId.GetSelect(condicion);
	m_pConector->Find(query,this,&valores);
	id=valores.GetAt(0);
	BuildAlmacen(atoi(id));
	m_CLalmacen.AutoSizeColumns();

	OnBnClickedBcancelar();	
}

void CAlmacenesView::BuildAlmacen(int id) {

	CString temp;
	CStringArray querys,mensajes;

	temp.Format("CREATE TABLE IF NOT EXISTS aestado%d (\
				item 	BIGINT NOT NULL REFERENCES productos(id),\
				lote	 VARCHAR(255),\
				cantidad FLOAT,\
				PRIMARY KEY(item,lote)\
				) ENGINE=MyISAM;",id);
	querys.Add(temp);
	mensajes.Add("Creando tabla de aestado");

	temp.Format("CREATE TABLE IF NOT EXISTS entrada%d (\
					id BIGINT UNSIGNED NOT NULL AUTO_INCREMENT,\
					numero VARCHAR(255),\
					fecha date,\
					proveedor BIGINT REFERENCES terceros(id),\
					proveedora BIGINT REFERENCES terceros(id),\
					tipo INT,\
					nReservado INT,\
					PRIMARY KEY(id)\
				) ENGINE=MyISAM;", id);
	querys.Add(temp);
	mensajes.Add("Creando tabla de entradas");

	temp.Format("CREATE TABLE IF NOT EXISTS salida%d (\
					id BIGINT UNSIGNED NOT NULL AUTO_INCREMENT,\
					numero VARCHAR(255),\
					fecha date,\
					destino BIGINT REFERENCES terceros(id),\
					destinoa BIGINT REFERENCES terceros(id),\
					tipo INT,\
					nReservado INT,\
					PRIMARY KEY(id)\
				) ENGINE=MyISAM;",id);
	querys.Add(temp);
	mensajes.Add("Creando tabla de salida");

	temp.Format("CREATE TABLE IF NOT EXISTS entradaitems%d (\
					id BIGINT UNSIGNED NOT NULL AUTO_INCREMENT,\
					entrada BIGINT NOT NULL REFERENCES entrada(id),\
					item BIGINT NOT NULL REFERENCES productos(id),\
					cantidad FLOAT,\
					lote VARCHAR(255),\
					tipo INT,\
					nReservado INT,\
					PRIMARY KEY(id)\
				) ENGINE=MyISAM;",id);
	querys.Add(temp);
	mensajes.Add("Creando tabla de entradaitems");

	temp.Format("DROP TRIGGER bi_entradaitems%d;",id);
	querys.Add(temp);
	mensajes.Add("Eliminando disparador de bi_entradaitems");

	temp.Format("CREATE TRIGGER bi_entradaitems%d BEFORE INSERT ON entradaitems%d \
				FOR EACH ROW\
				BEGIN\
					UPDATE aestado%d SET cantidad=cantidad+NEW.cantidad WHERE item=NEW.item AND lote=NEW.lote;\
					INSERT IGNORE INTO aestado%d (item, lote, cantidad) VALUES (NEW.item, NEW.lote, NEW.cantidad);\
				END;",id,id,id,id);
	querys.Add(temp);
	mensajes.Add("Creando disparador de entrada en bi_entradaitems");

	temp.Format("DROP TRIGGER bd_entradaitems%d;",id);
	querys.Add(temp);
	mensajes.Add("Eliminando disparador de bd_entradaitems");

	temp.Format("CREATE TRIGGER bd_entradaitems%d BEFORE DELETE ON entradaitems%d\
				FOR EACH ROW\
				BEGIN\
					UPDATE aestado0 SET cantidad=cantidad-OLD.cantidad WHERE item=OLD.item AND lote=OLD.lote;\
				END;",id,id);
	querys.Add(temp);
	mensajes.Add("Creando disparador de entrada en bd_entradaitems");

	temp.Format("CREATE TABLE IF NOT EXISTS salidaitems%d (\
					id BIGINT UNSIGNED NOT NULL AUTO_INCREMENT,\
					salida BIGINT NOT NULL REFERENCES salida(id),\
					item BIGINT NOT NULL REFERENCES productos(id),\
					cantidad FLOAT,\
					lote VARCHAR(255),\
					tipo INT,\
					nReservado INT,\
					PRIMARY KEY(id)\
				) ENGINE=MyISAM;",id);
	querys.Add(temp);
	mensajes.Add("Creando tabla de entradaitems");

	temp.Format("DROP TRIGGER bi_salidaitems%d;",id);
	querys.Add(temp);
	mensajes.Add("Eliminando disparador de bi_salidaitems");

	temp.Format("CREATE TRIGGER bi_salidaitems%d BEFORE INSERT ON salidaitems%d\
					FOR EACH ROW \
					BEGIN\
						UPDATE aestado0 SET cantidad=cantidad-NEW.cantidad WHERE item=NEW.item AND lote=NEW.lote;\
					END;",id,id);
	querys.Add(temp);
	mensajes.Add("Creando disparador de entrada en bi_salidaitems");

	temp.Format("DROP TRIGGER bd_salidaitems%d;",id);
	querys.Add(temp);
	mensajes.Add("Eliminando disparador de bd_salidaitems");

	temp.Format("CREATE TRIGGER bd_salidaitems%d BEFORE DELETE ON salidaitems%d\
					FOR EACH ROW\
					BEGIN\
						UPDATE aestado0 SET cantidad=cantidad+OLD.cantidad WHERE item=OLD.item AND lote=OLD.lote;\
					END;",id,id);
	querys.Add(temp);
	mensajes.Add("Creando disparador de entrada en salidaitems");

	GetProgressDlg(&querys, &mensajes, "Creando almacén", 
#ifdef  _DEBUG
		false
# else
		true
#endif
		);

}

void CAlmacenesView::OnBnClickedBcancelar()	
{
	m_Ealmacen.Text="";
	m_Edescripcion.Text="";

	m_nExiste = 0;
}

void CAlmacenesView::OnNMDblclkLcalmacen(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	if( pNMListView->iItem == -1 || pNMListView->iSubItem == -1) 
		return;
	OnEditar();
	*pResult = 0;
}

void CAlmacenesView::OnEliminar(){
	int index= m_CLalmacen.GetNextItem(-1, LVIS_SELECTED);
	if(index==-1)
		return;
	if(MessageBox("Esta seguro de eliminar los elementos", NULL, MB_YESNO)==IDNO)
		return;
	CQuery query("shared");
	query["nReservado"]="-1";
	CString temp;

	while((index= m_CLalmacen.GetNextItem(-1, LVIS_SELECTED))!=-1) {
		temp.Format("id=%d", m_CLalmacen.GetItemData(index));
		m_pConector->Query(query.GetUpdate(temp), 0, this);
		m_CLalmacen.DeleteItem(index);
	}
}

void CAlmacenesView::OnEditar(){
	int index= m_CLalmacen.GetNextItem(-1, LVIS_SELECTED);
	if(index==-1)
		return;

	m_Ealmacen.Text=m_CLalmacen.Text[index][0];
	m_Edescripcion.Text=m_CLalmacen.Text[index][1];
	
	m_nExiste=m_CLalmacen.GetItemData(index);
}

void CAlmacenesView::OnCrearTablas(){

	int index= -1;	
	CString temp;
	while((index= m_CLalmacen.GetNextItem(index, LVIS_SELECTED))!=-1) {
		BuildAlmacen(m_CLalmacen.GetItemData(index));
	}
}

void CAlmacenesView::OnNMRclickLcalmacen(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	if( pNMListView->iItem == -1 || pNMListView->iSubItem == -1) 
		return;
	
	int index= pNMListView->iItem;

	CNewMenu menu;
	menu.CreatePopupMenu();

	menu.AppendMenu(MF_STRING, 2000, "&Editar");
	menu.AppendMenu(MF_STRING, 2001, "Eliminar");
	menu.AppendMenu(MF_SEPARATOR);
	menu.AppendMenu(MF_STRING, 2002, "Crear tablas");
	menu.SetDefaultItem(2000);
	menu.AppendMenu(MF_SEPARATOR);
	m_CLalmacen.GetMenuContextual(&menu);
	menu.SetDefaultItem(2000);

	POINT point;
	GetCursorPos(&point);
	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, AfxGetMainWnd());

	*pResult = 0;
}

void CAlmacenesView::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);
	if(::IsWindow(m_CLalmacen)) {
		CRect rect;
		m_CLalmacen.GetWindowRect(rect);
		ScreenToClient(rect);
		rect.right= cx-5;
		rect.bottom= cy-5;
		m_CLalmacen.MoveWindow(rect);
	}
}