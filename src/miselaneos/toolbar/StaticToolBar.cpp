// StaticToolBar.cpp : implementation file
//

#include "stdafx.h"
#include "StaticToolBar.h"

// CStaticToolBar

IMPLEMENT_DYNAMIC(CStaticToolBar, CStatic)

CStaticToolBar::CStaticToolBar()
{

}

CStaticToolBar::~CStaticToolBar()
{
}


BEGIN_MESSAGE_MAP(CStaticToolBar, CStatic)
	ON_WM_WINDOWPOSCHANGING()
	ON_WM_CTLCOLOR_REFLECT()
END_MESSAGE_MAP()



// CStaticToolBar message handlers

void CStaticToolBar::OnWindowPosChanging(WINDOWPOS* lpwndpos)
{
	lpwndpos->y+= lpwndpos->cy/2;
	lpwndpos->cy=::GetSystemMetrics (SM_CXHTHUMB);
	lpwndpos->y-=lpwndpos->cy/2;
	CStatic::OnWindowPosChanging(lpwndpos);
}

HBRUSH CStaticToolBar::CtlColor(CDC* pDC, UINT nCtlColor)
{
	if(!pDC || !pDC->m_hDC)
		return (HBRUSH)GetStockObject(NULL_BRUSH);
	
	pDC->SetBkMode(TRANSPARENT);
	return (HBRUSH)GetStockObject(NULL_BRUSH);
}
