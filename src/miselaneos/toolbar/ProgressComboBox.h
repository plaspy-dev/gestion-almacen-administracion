#pragma once
#include <Componentes\Componentes.h>

class CProgressComboBox : public CComboBoxXP
{
public:
	CProgressComboBox(void);
public:
	~CProgressComboBox(void);
public:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnWindowPosChanging(WINDOWPOS* lpwndpos);
};
