// miselaneos.h : main header file for the miselaneos DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include <Componentes/Componentes.h>

# include "toolbar/toolbaralmacen.h"
# include "AlmacenState.h"

// CmiselaneosApp
// See miselaneos.cpp for the implementation of this class
//

class CmiselaneosApp : public CWinApp
{
public:
	CmiselaneosApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
