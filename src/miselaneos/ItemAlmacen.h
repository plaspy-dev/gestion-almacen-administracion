#pragma once
# include <Componentes/Componentes.h>

class __declspec(dllexport) CItemAlmacen
{
protected:
	DWORD		m_nID;
	float 		m_nCantidad;
	DWORD		m_nEstado;
	CString		m_szIngreso;
	CString		m_szIDMySQL;
	CString		m_szLote;
	CString		m_szNombre;
	CString		m_szDescripcion;
	CString		m_szUnidad;
public: // constructores
	CItemAlmacen(DWORD id, CString lote, float cantidad, CString idmysql="");
	CItemAlmacen(DWORD id, CString nombre, CString descripcion, CString unidad);
	CItemAlmacen(void);
	~CItemAlmacen(void);
public:
	float 	GetCantidad() const;
	void	SetCantidad(float cantidad);
	DWORD	GetEstado() const;
	void	SetEstado(DWORD estado);
	CString GetNombre() const;
	void	SetNombre(CString nombre);
	DWORD	GetID() const;
	void	SetID(DWORD id);
	CString GetIngreso() const;
	void	SetIngreso(CString ingreso);
	void	SetIDMysql(CString idmysql);
	CString	GetIDMysql() const;
	CString	GetLote() const;
	void	SetLote(CString lote);
	CString GetDescripcion() const;
	void	SetDescripcion(CString descripcion);
	CString GetUnidad() const;
	void	SetUnidad(CString unidad);

// operaciones de archivos
	bool	WriteXml(XmlWriter *xml);
	bool	ReadXml(XmlReader *xml);
};
