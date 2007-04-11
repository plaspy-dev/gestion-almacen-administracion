#include "StdAfx.h"
#include "AlmacenState.h"

CAlmacenState::CAlmacenState(void)
{
}

CAlmacenState::~CAlmacenState(void)
{
	RemoveAll();
}

int CAlmacenState::Add(CItemAlmacen *item) {

	return m_pItems.Add(item);
}

void CAlmacenState::RemoveAll() {
	
	CItemAlmacen *info;
	for(int i=0;i<m_pItems.GetCount(); i++) {
		info= (CItemAlmacen *)m_pItems[i];
		delete info;
	}
	m_pItems.RemoveAll();
}

CItemAlmacen *CAlmacenState::operator [](const int index) {
	ASSERT(index<m_pItems.GetCount());
	if(index>=m_pItems.GetCount())
		return NULL;
	return (CItemAlmacen *)m_pItems[index];
}

int	CAlmacenState::GetCount() const {
	return m_pItems.GetCount();
}

CItemAlmacen *CAlmacenState::GetAt(DWORD id,int *inicio/*=NULL*/) {

	CItemAlmacen *info;
	int i= inicio ? *inicio : 0;
	for(i; i<m_pItems.GetCount(); i++) {
		info= (CItemAlmacen *)m_pItems[i];
		if(info && info->GetID()==id)  {
			if(inicio)
				*inicio= i;
			return info;
		}
	}
	return NULL;
}

CItemAlmacen *CAlmacenState::GetAt(CString nombre, int *inicio) {

	CItemAlmacen *info;
	int i= inicio ? *inicio : 0;
	for(i; i<m_pItems.GetCount(); i++) {
		info= (CItemAlmacen *)m_pItems[i];
		if(info->GetNombre()==nombre) {
			if(inicio)
				*inicio= i;
			return info;
		}
	}
	return NULL;
}

void CAlmacenState::SetEstado(int estado) {

	for(int i=0;i<m_pItems.GetCount(); i++) 
		((CItemAlmacen *)m_pItems[i])->SetEstado(estado);
}

float CAlmacenState::GetCantidadTotal(DWORD item) {

	float total=0;
	CItemAlmacen *info;
	for(int i=0; i<m_pItems.GetCount(); i++) {
		info= (CItemAlmacen *)m_pItems[i];
		if(info->GetID()==item) 
			total+= info->GetCantidad();
	}
	return total;
}

CItemAlmacen *CAlmacenState::Find(DWORD id, const CString &lote) {

	CItemAlmacen *info;
	for(int i=0; i<m_pItems.GetCount(); i++) {
		info= (CItemAlmacen *)m_pItems[i];
		if(info->GetID()==id && info->GetLote()==lote) 
			return info;
	}
	return NULL;
}
