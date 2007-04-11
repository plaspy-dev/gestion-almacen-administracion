#pragma once
#include <Componentes\Componentes.h>

class CHyperLinkToolBar : public CHyperLink
{
public:
	CHyperLinkToolBar(void);
public:
	~CHyperLinkToolBar(void);
public:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnWindowPosChanging(WINDOWPOS* lpwndpos);
};
