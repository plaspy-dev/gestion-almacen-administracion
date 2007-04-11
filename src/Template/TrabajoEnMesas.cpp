// TrabajoEnMesas.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "TrabajoEnMesas.h"


// CTrabajoEnMesas

IMPLEMENT_DYNCREATE(CTrabajoEnMesas, CFormView)

CTrabajoEnMesas::CTrabajoEnMesas()
	: CFormView(CTrabajoEnMesas::IDD)
{

}

CTrabajoEnMesas::~CTrabajoEnMesas()
{
}

void CTrabajoEnMesas::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CTrabajoEnMesas, CFormView)
END_MESSAGE_MAP()


// CTrabajoEnMesas diagnostics

#ifdef _DEBUG
void CTrabajoEnMesas::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CTrabajoEnMesas::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CTrabajoEnMesas message handlers

void CTrabajoEnMesas::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Trabajo en mesas");
}
