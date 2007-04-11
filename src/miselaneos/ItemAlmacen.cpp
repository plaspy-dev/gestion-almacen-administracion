#include "StdAfx.h"
#include "ItemAlmacen.h"

CItemAlmacen::CItemAlmacen(void)
{
	m_nID=0;
	m_nCantidad=0;
	m_nEstado=0;
}

CItemAlmacen::CItemAlmacen(DWORD id, CString lote, float cantidad, CString idmysql/*=""*/) {

	m_nID=id;
	m_nCantidad=cantidad;
	m_nEstado=0;
	m_szIDMySQL= idmysql;
	m_szLote= lote;
}

CItemAlmacen::CItemAlmacen(DWORD id, CString nombre, CString descripcion, CString unidad) {

	m_nCantidad=0;
	m_nEstado=0;
	m_nID=id;
	m_szNombre= nombre;
	m_szDescripcion= descripcion;
	m_szUnidad= unidad;
}

CItemAlmacen::~CItemAlmacen(void)
{
}
void CItemAlmacen::SetUnidad(CString unidad){
	m_szUnidad=unidad;
}
CString CItemAlmacen::GetUnidad() const{
	return m_szUnidad;
}
void CItemAlmacen::SetDescripcion(CString descripcion){
	m_szDescripcion=descripcion;
}
CString CItemAlmacen::GetDescripcion() const{
	return m_szDescripcion;
}
float 	CItemAlmacen::GetCantidad() const {
	return m_nCantidad;
}
void	CItemAlmacen::SetCantidad(float cantidad) {
	m_nCantidad= cantidad;
}
DWORD	CItemAlmacen::GetEstado() const {
	return m_nEstado;
}
void	CItemAlmacen::SetEstado(DWORD estado) {
	m_nEstado= estado;
}
CString CItemAlmacen::GetNombre() const {
	return m_szNombre;
}
void	CItemAlmacen::SetNombre(CString nombre) {
	m_szNombre= nombre;
}
DWORD	CItemAlmacen::GetID() const {
	return m_nID;
}
void	CItemAlmacen::SetID(DWORD id) {
	m_nID= id;
}
CString CItemAlmacen::GetIngreso() const {
	return m_szIngreso;
}
void	CItemAlmacen::SetIngreso(CString ingreso) {
	m_szIngreso= ingreso;
}

void	CItemAlmacen::SetIDMysql(CString idmysql) {

	m_szIDMySQL= idmysql;
}

CString	CItemAlmacen::GetIDMysql() const {

	return m_szIDMySQL;
}

CString	CItemAlmacen::GetLote() const {

	return m_szLote;
}

void CItemAlmacen::SetLote(CString lote) {

	m_szLote= lote;
}

bool CItemAlmacen::WriteXml(XmlWriter *xml) {

	if( !xml || !m_szIDMySQL.IsEmpty() || !m_nID)
		return false;
	XmlElement xmle("item");
	xml->SetIndentLevel(1);
	xmle.Write(*xml);
	CString temp;

	temp.Format("%d", m_nID);

	xml->SetIndentLevel(2);
	xmle.SetName("id");
	xmle.Write(*xml,0, true, false);
	xml->WriteString(GetEscapedXmlString(temp));
	xmle.WriteClosingTag(*xml, 0, false);

	temp.Format("%d", m_nCantidad);
	xmle.SetName("cantidad");
	xmle.Write(*xml,0, true, false);
	xml->WriteString(GetEscapedXmlString(temp));
	xmle.WriteClosingTag(*xml, 0, false);

	temp= m_szLote;
	xmle.SetName("lote");
	xmle.Write(*xml,0, true, false);
	xml->WriteString(GetEscapedXmlString(temp));
	xmle.WriteClosingTag(*xml, 0, false);

	xml->SetIndentLevel(1);
	xmle.SetName("lote");
	xmle.WriteClosingTag(*xml);
	return true;
}

bool CItemAlmacen::ReadXml(XmlReader *xml) {

	if( !xml)
		return false;
	m_nID=0;

	CString szName;
	CString szValue;

	while( xml->ReadString()) {
		if(xml->GetNodeType()==NODETYPE_CONTENT) {
			xml->GetNodeName(szName);
			xml->GetNodeContent(szValue);
			szValue= GetUnescapedXmlString(szValue);
			szValue.TrimLeft("\t ");
			if( szValue.IsEmpty())
				continue;
			if( !szName.CompareNoCase("id")) {
				if(m_nID)
					return true;
				m_nID= atol(szValue);
			} else if( !szName.CompareNoCase("cantidad")) {
				m_nCantidad= atol(szValue);
			} else if( !szName.CompareNoCase("lote")) {
				m_szLote= szValue;
				return m_nID!=0;
			}
		}
	}
	return m_nID!=0;
}
