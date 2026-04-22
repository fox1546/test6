
#include "stdafx.h"
#include "JsonParser.h"
#include "JsonParserDlg.h"

BEGIN_MESSAGE_MAP(CJsonParserApp, CWinApp)
    ON_COMMAND(ID_HELP, &CWinApp::OnHelp)
END_MESSAGE_MAP()

CJsonParserApp::CJsonParserApp()
{
}

CJsonParserApp theApp;

BOOL CJsonParserApp::InitInstance()
{
    CWinApp::InitInstance();

    CJsonParserDlg dlg;
    m_pMainWnd = &dlg;
    INT_PTR nResponse = dlg.DoModal();
    if (nResponse == IDOK)
    {
    }
    else if (nResponse == IDCANCEL)
    {
    }

    return FALSE;
}
