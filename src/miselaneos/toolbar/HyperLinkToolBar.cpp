#include "StdAfx.h"
#include "HyperLinkToolBar.h"

CHyperLinkToolBar::CHyperLinkToolBar(void)
{
}

CHyperLinkToolBar::~CHyperLinkToolBar(void)
{
}

BEGIN_MESSAGE_MAP(CHyperLinkToolBar, CHyperLink)
	ON_WM_WINDOWPOSCHANGING()
END_MESSAGE_MAP()

void CHyperLinkToolBar::OnWindowPosChanging(WINDOWPOS* lpwndpos)
{
	lpwndpos->y+= lpwndpos->cy/2;
	lpwndpos->cy=::GetSystemMetrics (SM_CXHTHUMB)+4;
	lpwndpos->y-=lpwndpos->cy/2;
	CHyperLink::OnWindowPosChanging(lpwndpos);
}
