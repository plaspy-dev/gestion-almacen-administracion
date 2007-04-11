#pragma once
# include "ItemAlmacen.h"

class __declspec(dllexport) CAlmacenState
{
	CPtrArray	m_pItems;
public:
	CAlmacenState(void);
	~CAlmacenState(void);
public:
	void RemoveAll();
	CItemAlmacen *operator [](const int index);
	int		GetCount() const;
	CItemAlmacen *GetAt(DWORD id,int *inicio=NULL);
	CItemAlmacen *GetAt(CString nombre,int *inicio=NULL);
	int Add(CItemAlmacen *item);
	void SetEstado(int estado);

	// operaciones con el
	float GetCantidadTotal(DWORD item);
	CItemAlmacen *Find(DWORD id, const CString &lote);
};
