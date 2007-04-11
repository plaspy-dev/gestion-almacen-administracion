// miselaneos.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "miselaneos.h"
#include "ProductosView.h"
#include "TercerosView.h"
#include "AlmacenesView.h"

# include <ResourceDLL.h>
#include <atlbase.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

static AFX_EXTENSION_MODULE miselaneosDLL= {NULL, NULL};
HINSTANCE g_hInstance=NULL;

// CmiselaneosApp

BEGIN_MESSAGE_MAP(CmiselaneosApp, CWinApp)
END_MESSAGE_MAP()


// CmiselaneosApp construction

CmiselaneosApp::CmiselaneosApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}


// The one and only CmiselaneosApp object

CmiselaneosApp theApp;


// CmiselaneosApp initialization

BOOL CmiselaneosApp::InitInstance()
{
	CWinApp::InitInstance();

	if (!AfxSocketInit())
	{
		AfxMessageBox(IDP_SOCKETS_INIT_FAILED);
		return FALSE;
	}

	g_hInstance=m_hInstance;
	if (!AfxInitExtensionModule(miselaneosDLL, m_hInstance))
		return false;
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// DllRegisterServer - Adds entries to the system registry

STDAPI DllRegisterServer(void)
{
	CRegKey key;
	HRESULT result;
	// registramos la ruta del dll
	if( (result= key.Create( HKEY_LOCAL_MACHINE, CApplicacion::GetAppKey() + "\\Addins\\miselaneos"))==ERROR_SUCCESS) {

		if( (result= key.SetStringValue( "Nombre", "miselaneos TEX"))!= ERROR_SUCCESS)
			return result;
		if( (result= key.SetStringValue( "Descripcion", "Modulo miselaneos"))!= ERROR_SUCCESS)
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
	if( (result= key.Open( HKEY_LOCAL_MACHINE, CApplicacion::GetAppKey() + "\\Addins\\"))==ERROR_SUCCESS) {

		if( (result= key.DeleteSubKey("miselaneos"))!=ERROR_SUCCESS)
			if( (result= key.RecurseDeleteKey("miselaneos"))!=ERROR_SUCCESS)
				return result;
		key.Close();
		return S_OK;
	}
	return NULL;
}


__declspec(dllexport) UINT LoadFunciones( CStringArray *funciones) {
	new CDynLinkLibrary(miselaneosDLL);
	(*funciones).Add("Initproductos");
	(*funciones).Add("Initterceros");
	(*funciones).Add("Initalmacenes");
	return 1;
}

__declspec(dllexport) CMultiDocTemplateXP *Initproductos(CString *strLabel, DWORD dwGrupo, CString *parent)
{
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);

	CMultiDocTemplateXP *pDocTemplate;
	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CProductosView));
	pApp->AddDocTemplate(pDocTemplate);
	// hIcon = pApp->LoadIcon(128);
	*strLabel = "Productos";
	*parent= "Micelaneos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *Initterceros(CString *strLabel, DWORD dwGrupo, CString *parent)
{
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);

	CMultiDocTemplateXP *pDocTemplate;
	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CTercerosView));
	pApp->AddDocTemplate(pDocTemplate);
	// hIcon = pApp->LoadIcon(128);
	*strLabel = "Terceros";
	*parent= "Micelaneos";
	return pDocTemplate;
}

__declspec(dllexport) CMultiDocTemplateXP *Initalmacenes(CString *strLabel, DWORD dwGrupo, CString *parent)
{
	CWinApp* pApp = AfxGetApp();
	ASSERT(pApp != NULL);

	CMultiDocTemplateXP *pDocTemplate;
	pDocTemplate =  new CMultiDocTemplateXP(128,
		RUNTIME_CLASS(CComponentesDoc),
		RUNTIME_CLASS(CMDIChildWndXP),
		RUNTIME_CLASS(CAlmacenesView));
	pApp->AddDocTemplate(pDocTemplate);
	// hIcon = pApp->LoadIcon(128);
	*strLabel = "Almacenes";
	*parent= "Micelaneos";
	return pDocTemplate;
}

// necesario para los recursos de la barra de herramientas
CResourceDLL::CResourceDLL()
{
	m_hOldInst = AfxGetResourceHandle ();
	ASSERT (m_hOldInst != NULL);

	AfxSetResourceHandle(miselaneosDLL.hResource);
}

CResourceDLL::~CResourceDLL()
{
	AfxSetResourceHandle( m_hOldInst );
}
