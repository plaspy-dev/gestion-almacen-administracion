// Administrador.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "Administrador.h"

# include "FormUser.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif

static AFX_EXTENSION_MODULE AdministradorDLL= {NULL, NULL};
HINSTANCE g_hInstance=NULL;


BEGIN_MESSAGE_MAP(CAdministradorApp, CWinApp)
END_MESSAGE_MAP()


CAdministradorApp::CAdministradorApp()
{
}

CAdministradorApp theApp;


// CAdministradorApp initialization

BOOL CAdministradorApp::InitInstance()
{
	CWinApp::InitInstance();
	if (!AfxSocketInit())
	{
		AfxMessageBox(104);// IDP_SOCKETS_INIT_FAILED);
		return FALSE;
	}
	g_hInstance= m_hInstance;
	if (!AfxInitExtensionModule(AdministradorDLL, m_hInstance))
		return false;
	return TRUE;
}

__declspec(dllexport) UINT LoadFunciones( CStringArray *funciones) {

	new CDynLinkLibrary(AdministradorDLL);
	(*funciones).Add("InitAdministrador");
	return 1;
}

/////////////////////////////////////////////////////////////////////////////
// DllRegisterServer - Adds entries to the system registry

STDAPI DllRegisterServer(void)
{
	CRegKey key;
	HRESULT result;
	// registramos la ruta del dll
	CString llave;
# ifdef _DEBUG
	llave= "Software\\SDG\\Almacen\\Addins\\Administrador";
# else 
	llave=CApplicacion::GetAppKey() + "\\Addins\\Administrador";
# endif
	if( (result= key.Create( HKEY_LOCAL_MACHINE, llave))==ERROR_SUCCESS) {

		if( (result= key.SetStringValue( "Nombre", "Administración"))!= ERROR_SUCCESS)
			return result;
		if( (result= key.SetStringValue( "Descripcion", "Modulo de Administración"))!= ERROR_SUCCESS)
			return result;
		if( (result= key.SetDWORDValue("ValidGrups", 1))!= ERROR_SUCCESS)
			return result;
		TCHAR szEXEPath[MAX_PATH];
		ASSERT(g_hInstance);
		GetModuleFileName(g_hInstance, szEXEPath, MAX_PATH);
		if( (result= key.SetStringValue( "FullPath", szEXEPath))!= ERROR_SUCCESS)
			return result;
		key.Close();
		return S_OK;
	}
	return result;
}

/////////////////////////////////////////////////////////////////////////////
// DllUnregisterServer - Removes entries from the system registry
STDAPI DllUnregisterServer(void)
{
	CRegKey key;
	HRESULT result;
	CString llave;
# ifdef _DEBUG
	llave= "Software\\SDG\\Almacen\\Addins\\";
# else 
	llave=CApplicacion::GetAppKey() + "\\Addins\\";
# endif
	if( (result= key.Open( HKEY_LOCAL_MACHINE, llave))==ERROR_SUCCESS) {

		if( (result= key.DeleteSubKey("Administrador"))!=ERROR_SUCCESS)
			if( (result= key.RecurseDeleteKey("Administrador"))!=ERROR_SUCCESS)
				return result;
		key.Close();
		return S_OK;
	}
	return NULL;
}


__declspec(dllexport) CMultiDocTemplateXP *InitAdministrador(CString *strLabel, DWORD dwGrupo, CString *parent)
{
	if( (dwGrupo & 1)==0)
		return NULL;
	HICON hIcon;
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplateXP *pDocTemplate;


	pDocTemplate =  new CMultiDocTemplateXP(128,
											RUNTIME_CLASS(CComponentesDoc),
											RUNTIME_CLASS(CMDIChildWndXP),
											RUNTIME_CLASS(CFormUser));
	pApp->AddDocTemplate(pDocTemplate);
	// hIcon = pApp->LoadIcon(128);
	*strLabel = "Usuarios";
	*parent= "Administrador";
	return pDocTemplate;
}
