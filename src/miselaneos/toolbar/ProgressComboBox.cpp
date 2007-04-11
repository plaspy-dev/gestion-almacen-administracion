#include "StdAfx.h"
#include "ProgressComboBox.h"

CProgressComboBox::CProgressComboBox(void)
{
}

CProgressComboBox::~CProgressComboBox(void)
{
}

BEGIN_MESSAGE_MAP(CProgressComboBox, CComboBoxXP)
	ON_WM_WINDOWPOSCHANGING()
END_MESSAGE_MAP()

void CProgressComboBox::OnWindowPosChanging(WINDOWPOS* lpwndpos)
{
	lpwndpos->y+= lpwndpos->cy/2;
	lpwndpos->cy=::GetSystemMetrics (SM_CXHTHUMB)+4;
	lpwndpos->y-=lpwndpos->cy/2;
	CComboBoxXP::OnWindowPosChanging(lpwndpos);
}
