// AlmacenView.cpp : implementation file
//

#include "stdafx.h"
#include "almacen.h"
#include "AlmacenView.h"


// CAlmacenView

IMPLEMENT_DYNCREATE(CAlmacenView, CFormView)

CAlmacenView::CAlmacenView()
	: CFormView(CAlmacenView::IDD)
{

}

CAlmacenView::~CAlmacenView()
{
}

void CAlmacenView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAlmacenView, CFormView)
END_MESSAGE_MAP()


// CAlmacenView diagnostics

#ifdef _DEBUG
void CAlmacenView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CAlmacenView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CAlmacenView message handlers
