// almacen.h : main header file for the almacen DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols

#include <Componentes/Componentes.h>
#include "../miselaneos/miselaneos.h"
// CalmacenApp
// See almacen.cpp for the implementation of this class
//

class CalmacenApp : public CWinApp
{
public:
	CalmacenApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};