#pragma once


// CStaticToolBar

class CStaticToolBar : public CStatic
{
	DECLARE_DYNAMIC(CStaticToolBar)

public:
	CStaticToolBar();
	virtual ~CStaticToolBar();

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnWindowPosChanging(WINDOWPOS* lpwndpos);
public:
	afx_msg HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);
};


