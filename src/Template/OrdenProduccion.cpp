// OrdenProduccion.cpp : implementation file
//

#include "stdafx.h"
#include "Template.h"
#include "OrdenProduccion.h"


// COrdenProduccion

IMPLEMENT_DYNCREATE(COrdenProduccion, CFormView)

COrdenProduccion::COrdenProduccion()
	: CFormView(COrdenProduccion::IDD)
{

}

COrdenProduccion::~COrdenProduccion()
{
}

void COrdenProduccion::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(COrdenProduccion, CFormView)
END_MESSAGE_MAP()


// COrdenProduccion diagnostics

#ifdef _DEBUG
void COrdenProduccion::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void COrdenProduccion::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// COrdenProduccion message handlers

void COrdenProduccion::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	GetDocument()->SetTitle("Ordén de producción");
}
