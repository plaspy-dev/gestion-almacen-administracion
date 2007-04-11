// almacen.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "almacen.h"
#include "EntradaView.h"
#include "SalidaView.h"
# include "EstadoView.h"

#include <atlbase.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

static AFX_EXTENSION_MODULE almacenDLL= {NULL, NULL};
HINSTANCE g_hInstance=NULL;

// CalmacenApp

BEGIN_MESSAGE_MAP(CalmacenApp, CWinApp)
END_MESSAGE_MAP()


// CalmacenApp construction

CalmacenApp::CalmacenApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}


// The one and only CalmacenApp object

CalmacenApp theApp;


// CalmacenApp initialization

BOOL CalmacenApp::InitInstance()
{
	CWinApp::InitInstance();

	if (!AfxSocketInit())
	{
		AfxMessageBox(IDP_SOCKETS_INIT_FAILED);
		return FALSE;
	}

	g_hInstance=m_hInstance;
	if (!AfxInitExtensionModule(almacenDLL, m_hInstance))
		return false;

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// DllRegisterServer - Adds entries to the system registry

STDAPI DllRegisterServer(void)
{
	CRegKey key;
	HRESULT result;
	
	if( (result= key.Create( HKEY_LOCAL_MACHINE, CApplicacion::GetAppKey() + "\\Addins\\almacen"))==ERROR_SUCCESS) {

		if( (result= key.SetStringValue( "Nombre", "flujo_Almacen"))!= ERROR_SUCCESS)
			return result;
		if( (result= key.SetStringValue( "Descripcion", "Modulo_Almacen"))!= ERROR_SUCCESS)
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

	if( (result= key.Open( HKEY_LOCAL_MACHINE, CApplicacion::GetAppKey() + "\\Addins\\"))==ERROR_SUCCESS) {

		if( (result= key.DeleteSubKey("almacen"))!=ERROR_SUCCESS)
			if( (result= key.RecurseDeleteKey("almacen"))!=ERROR_SUCCESS)
				return result;
		key.Close();
		return S_OK;
	}
	return NULL;
}


__declspec(dllexport) UINT LoadFunciones( CStringArray *funciones) {
	new CDynLinkLibrary(almacenDLL);
	(*funciones).Add("Initentrada");
	(*funciones).Add("Initsalida");
	(*funciones).Add("InitEstado");
	//(*funciones).Add("Initalmacenes");
	return 1;
}

__declspec(dllexport) CMultiDocTemplateXP *Initentrada(CString *strLabel, DWORD dwGrupo, CString *parent)
{
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);

	CMultiDocTemplateXP *pDocTemplate;
	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CEntradaView));
	pApp->AddDocTemplate(pDocTemplate);
	// hIcon = pApp->LoadIcon(128);
	*strLabel = "Entrada";
	*parent= "Almacen";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *Initsalida(CString *strLabel, DWORD dwGrupo, CString *parent)
{
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);

	CMultiDocTemplateXP *pDocTemplate;
	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CSalidaView));
	pApp->AddDocTemplate(pDocTemplate);
	// hIcon = pApp->LoadIcon(128);
	*strLabel = "Salida";
	*parent= "Almacen";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *InitEstado(CString *strLabel, DWORD dwGrupo, CString *parent)
{
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);

	CMultiDocTemplateXP *pDocTemplate;
	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CEstadoView));
	pApp->AddDocTemplate(pDocTemplate);
	// hIcon = pApp->LoadIcon(128);
	*strLabel = "Estado";
	*parent= "Almacen";
	return pDocTemplate;
}
