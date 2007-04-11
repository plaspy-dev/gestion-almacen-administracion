// TrabajoEnMarmitas.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "TrabajoEnMarmitas.h"


// CTrabajoEnMarmitas

IMPLEMENT_DYNCREATE(CTrabajoEnMarmitas, CFormView)

CTrabajoEnMarmitas::CTrabajoEnMarmitas()
	: CFormView(CTrabajoEnMarmitas::IDD)
{

}

CTrabajoEnMarmitas::~CTrabajoEnMarmitas()
{
}

void CTrabajoEnMarmitas::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CTrabajoEnMarmitas, CFormView)
END_MESSAGE_MAP()


// CTrabajoEnMarmitas diagnostics

#ifdef _DEBUG
void CTrabajoEnMarmitas::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CTrabajoEnMarmitas::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CTrabajoEnMarmitas message handlers

void CTrabajoEnMarmitas::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Trabajo en marmitas");
}
