
#include "stdafx.h"
#include "JsonParser.h"
#include "JsonParserDlg.h"
#include "Resource.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

BEGIN_MESSAGE_MAP(CJsonParserDlg, CDialog)
    ON_WM_SYSCOMMAND()
    ON_WM_PAINT()
    ON_WM_QUERYDRAGICON()
    ON_BN_CLICKED(IDC_BUTTON_FORMAT, &CJsonParserDlg::OnBnClickedButtonFormat)
END_MESSAGE_MAP()

CJsonParserDlg::CJsonParserDlg(CWnd* pParent /*=NULL*/)
    : CDialog(CJsonParserDlg::IDD, pParent)
{
    m_hIcon = AfxGetApp()->LoadStandardIcon(IDI_APPLICATION);
}

void CJsonParserDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_EDIT_INPUT, m_editInput);
    DDX_Control(pDX, IDC_TREE_RESULT, m_treeResult);
    DDX_Control(pDX, IDC_BUTTON_FORMAT, m_btnFormat);
}

BOOL CJsonParserDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
    ASSERT(IDM_ABOUTBOX < 0xF000);

    CMenu* pSysMenu = GetSystemMenu(FALSE);
    if (pSysMenu != NULL)
    {
        CString strAboutMenu;
        strAboutMenu.LoadString(IDS_ABOUTBOX);
        if (!strAboutMenu.IsEmpty())
        {
            pSysMenu->AppendMenu(MF_SEPARATOR);
            pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
        }
    }

    SetIcon(m_hIcon, TRUE);
    SetIcon(m_hIcon, FALSE);

    return TRUE;
}

void CJsonParserDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
    if ((nID & 0xFFF0) == IDM_ABOUTBOX)
    {
    }
    else
    {
        CDialog::OnSysCommand(nID, lParam);
    }
}

void CJsonParserDlg::OnPaint()
{
    if (IsIconic())
    {
        CPaintDC dc(this);

        SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

        int cxIcon = GetSystemMetrics(SM_CXICON);
        int cyIcon = GetSystemMetrics(SM_CYICON);
        CRect rect;
        GetClientRect(&rect);
        int x = (rect.Width() - cxIcon + 1) / 2;
        int y = (rect.Height() - cyIcon + 1) / 2;

        dc.DrawIcon(x, y, m_hIcon);
    }
    else
    {
        CDialog::OnPaint();
    }
}

HCURSOR CJsonParserDlg::OnQueryDragIcon()
{
    return static_cast<HCURSOR>(m_hIcon);
}

void CJsonParserDlg::SkipWhitespace(const std::wstring& str, size_t& pos)
{
    while (pos < str.length() && (str[pos] == L' ' || str[pos] == L'\t' || str[pos] == L'\n' || str[pos] == L'\r'))
    {
        pos++;
    }
}

JsonNode* CJsonParserDlg::ParseNull(const std::wstring& str, size_t& pos)
{
    SkipWhitespace(str, pos);
    if (pos + 3 < str.length() && 
        str[pos] == L'n' && str[pos+1] == L'u' && str[pos+2] == L'l' && str[pos+3] == L'l')
    {
        pos += 4;
        JsonNode* node = new JsonNode();
        node->type = JSON_NULL;
        node->value = L"null";
        return node;
    }
    return NULL;
}

JsonNode* CJsonParserDlg::ParseBool(const std::wstring& str, size_t& pos)
{
    SkipWhitespace(str, pos);
    JsonNode* node = new JsonNode();
    node->type = JSON_BOOL;
    
    if (pos + 3 < str.length() && 
        str[pos] == L't' && str[pos+1] == L'r' && str[pos+2] == L'u' && str[pos+3] == L'e')
    {
        pos += 4;
        node->value = L"true";
        return node;
    }
    else if (pos + 4 < str.length() && 
             str[pos] == L'f' && str[pos+1] == L'a' && str[pos+2] == L'l' && str[pos+3] == L's' && str[pos+4] == L'e')
    {
        pos += 5;
        node->value = L"false";
        return node;
    }
    
    delete node;
    return NULL;
}

JsonNode* CJsonParserDlg::ParseNumber(const std::wstring& str, size_t& pos)
{
    SkipWhitespace(str, pos);
    size_t start = pos;
    
    if (str[pos] == L'-')
    {
        pos++;
    }
    
    while (pos < str.length() && str[pos] >= L'0' && str[pos] <= L'9')
    {
        pos++;
    }
    
    if (pos < str.length() && str[pos] == L'.')
    {
        pos++;
        while (pos < str.length() && str[pos] >= L'0' && str[pos] <= L'9')
        {
            pos++;
        }
    }
    
    if (pos < str.length() && (str[pos] == L'e' || str[pos] == L'E'))
    {
        pos++;
        if (pos < str.length() && (str[pos] == L'+' || str[pos] == L'-'))
        {
            pos++;
        }
        while (pos < str.length() && str[pos] >= L'0' && str[pos] <= L'9')
        {
            pos++;
        }
    }
    
    if (pos > start)
    {
        JsonNode* node = new JsonNode();
        node->type = JSON_NUMBER;
        node->value = str.substr(start, pos - start);
        return node;
    }
    
    return NULL;
}

JsonNode* CJsonParserDlg::ParseString(const std::wstring& str, size_t& pos)
{
    SkipWhitespace(str, pos);
    if (str[pos] != L'"')
    {
        return NULL;
    }
    
    pos++;
    size_t start = pos;
    std::wstring result;
    
    while (pos < str.length() && str[pos] != L'"')
    {
        if (str[pos] == L'\\')
        {
            pos++;
            if (pos >= str.length()) break;
            
            switch (str[pos])
            {
                case L'"': result += L'"'; break;
                case L'\\': result += L'\\'; break;
                case L'/': result += L'/'; break;
                case L'b': result += L'\b'; break;
                case L'f': result += L'\f'; break;
                case L'n': result += L'\n'; break;
                case L'r': result += L'\r'; break;
                case L't': result += L'\t'; break;
                case L'u':
                    if (pos + 4 < str.length())
                    {
                        std::wstring hex = str.substr(pos + 1, 4);
                        wchar_t ch = (wchar_t)wcstol(hex.c_str(), NULL, 16);
                        result += ch;
                        pos += 4;
                    }
                    break;
                default:
                    result += str[pos];
                    break;
            }
        }
        else
        {
            result += str[pos];
        }
        pos++;
    }
    
    if (pos < str.length() && str[pos] == L'"')
    {
        pos++;
        JsonNode* node = new JsonNode();
        node->type = JSON_STRING;
        node->value = result;
        return node;
    }
    
    return NULL;
}

JsonNode* CJsonParserDlg::ParseArray(const std::wstring& str, size_t& pos)
{
    SkipWhitespace(str, pos);
    if (str[pos] != L'[')
    {
        return NULL;
    }
    
    pos++;
    SkipWhitespace(str, pos);
    
    JsonNode* node = new JsonNode();
    node->type = JSON_ARRAY;
    node->value = L"[]";
    
    if (str[pos] == L']')
    {
        pos++;
        return node;
    }
    
    while (pos < str.length())
    {
        JsonNode* item = ParseValue(str, pos);
        if (item)
        {
            node->children.push_back(item);
        }
        else
        {
            break;
        }
        
        SkipWhitespace(str, pos);
        if (pos < str.length() && str[pos] == L',')
        {
            pos++;
            SkipWhitespace(str, pos);
        }
        else if (pos < str.length() && str[pos] == L']')
        {
            pos++;
            break;
        }
        else
        {
            break;
        }
    }
    
    return node;
}

JsonNode* CJsonParserDlg::ParseObject(const std::wstring& str, size_t& pos)
{
    SkipWhitespace(str, pos);
    if (str[pos] != L'{')
    {
        return NULL;
    }
    
    pos++;
    SkipWhitespace(str, pos);
    
    JsonNode* node = new JsonNode();
    node->type = JSON_OBJECT;
    node->value = L"{}";
    
    if (str[pos] == L'}')
    {
        pos++;
        return node;
    }
    
    while (pos < str.length())
    {
        JsonNode* keyNode = ParseString(str, pos);
        if (!keyNode)
        {
            break;
        }
        
        SkipWhitespace(str, pos);
        if (pos < str.length() && str[pos] != L':')
        {
            delete keyNode;
            break;
        }
        pos++;
        
        JsonNode* valueNode = ParseValue(str, pos);
        if (valueNode)
        {
            valueNode->key = keyNode->value;
            node->children.push_back(valueNode);
        }
        delete keyNode;
        
        SkipWhitespace(str, pos);
        if (pos < str.length() && str[pos] == L',')
        {
            pos++;
            SkipWhitespace(str, pos);
        }
        else if (pos < str.length() && str[pos] == L'}')
        {
            pos++;
            break;
        }
        else
        {
            break;
        }
    }
    
    return node;
}

JsonNode* CJsonParserDlg::ParseValue(const std::wstring& str, size_t& pos)
{
    SkipWhitespace(str, pos);
    if (pos >= str.length()) return NULL;
    
    JsonNode* result = NULL;
    
    result = ParseNull(str, pos);
    if (result) return result;
    
    result = ParseBool(str, pos);
    if (result) return result;
    
    result = ParseString(str, pos);
    if (result) return result;
    
    result = ParseNumber(str, pos);
    if (result) return result;
    
    result = ParseArray(str, pos);
    if (result) return result;
    
    result = ParseObject(str, pos);
    if (result) return result;
    
    return NULL;
}

JsonNode* CJsonParserDlg::ParseJson(const std::wstring& str)
{
    size_t pos = 0;
    return ParseValue(str, pos);
}

void CJsonParserDlg::AddToTree(HTREEITEM hParent, JsonNode* node)
{
    if (!node) return;
    
    CString text;
    
    if (!node->key.empty())
    {
        text.Format(L"\"%s\": ", node->key.c_str());
    }
    
    switch (node->type)
    {
        case JSON_STRING:
            text += L"\"" + CString(node->value.c_str()) + L"\"";
            break;
        case JSON_NUMBER:
        case JSON_BOOL:
        case JSON_NULL:
            text += CString(node->value.c_str());
            break;
        case JSON_ARRAY:
            if (node->children.empty())
            {
                text += L"[]";
            }
            else
            {
                text += L"[...]";
            }
            break;
        case JSON_OBJECT:
            if (node->children.empty())
            {
                text += L"{}";
            }
            else
            {
                text += L"{...}";
            }
            break;
        default:
            break;
    }
    
    HTREEITEM hItem = m_treeResult.InsertItem(text, hParent);
    
    for (size_t i = 0; i < node->children.size(); i++)
    {
        AddToTree(hItem, node->children[i]);
    }
    
    if (node->type == JSON_ARRAY || node->type == JSON_OBJECT)
    {
        m_treeResult.Expand(hItem, TVE_EXPAND);
    }
}

std::wstring CJsonParserDlg::FormatJsonText(const std::wstring& str)
{
    std::wstring result;
    int indent = 0;
    bool inString = false;
    bool escapeNext = false;
    
    for (size_t i = 0; i < str.length(); i++)
    {
        wchar_t ch = str[i];
        
        if (inString)
        {
            if (escapeNext)
            {
                result += ch;
                escapeNext = false;
            }
            else if (ch == L'\\')
            {
                result += ch;
                escapeNext = true;
            }
            else if (ch == L'"')
            {
                result += ch;
                inString = false;
            }
            else
            {
                result += ch;
            }
        }
        else
        {
            if (ch == L'"')
            {
                result += ch;
                inString = true;
            }
            else if (ch == L'{' || ch == L'[')
            {
                result += ch;
                result += L'\n';
                indent++;
                for (int j = 0; j < indent; j++)
                {
                    result += L"    ";
                }
            }
            else if (ch == L'}' || ch == L']')
            {
                result += L'\n';
                indent--;
                if (indent < 0) indent = 0;
                for (int j = 0; j < indent; j++)
                {
                    result += L"    ";
                }
                result += ch;
            }
            else if (ch == L',')
            {
                result += ch;
                result += L'\n';
                for (int j = 0; j < indent; j++)
                {
                    result += L"    ";
                }
            }
            else if (ch == L':')
            {
                result += ch;
                result += L' ';
            }
            else if (ch == L' ' || ch == L'\t' || ch == L'\n' || ch == L'\r')
            {
            }
            else
            {
                result += ch;
            }
        }
    }
    
    return result;
}

void CJsonParserDlg::FormatNonJson(const CString& input)
{
    std::wstring str = (LPCWSTR)input;
    std::wstring result;
    int indent = 0;
    bool inString = false;
    bool escapeNext = false;
    
    for (size_t i = 0; i < str.length(); i++)
    {
        wchar_t ch = str[i];
        
        if (inString)
        {
            if (escapeNext)
            {
                result += ch;
                escapeNext = false;
            }
            else if (ch == L'\\')
            {
                result += ch;
                escapeNext = true;
            }
            else if (ch == L'"')
            {
                result += ch;
                inString = false;
            }
            else
            {
                result += ch;
            }
        }
        else
        {
            if (ch == L'"')
            {
                result += ch;
                inString = true;
            }
            else if (ch == L'{' || ch == L'[')
            {
                result += ch;
                result += L'\n';
                indent++;
                for (int j = 0; j < indent; j++)
                {
                    result += L"    ";
                }
            }
            else if (ch == L'}' || ch == L']')
            {
                result += L'\n';
                indent--;
                if (indent < 0) indent = 0;
                for (int j = 0; j < indent; j++)
                {
                    result += L"    ";
                }
                result += ch;
            }
            else if (ch == L',')
            {
                result += ch;
                result += L'\n';
                for (int j = 0; j < indent; j++)
                {
                    result += L"    ";
                }
            }
            else if (ch == L':')
            {
                result += ch;
                result += L' ';
            }
            else
            {
                result += ch;
            }
        }
    }
    
    DisplayFormattedText(CString(result.c_str()));
}

void CJsonParserDlg::DisplayFormattedText(const CString& text)
{
    m_treeResult.DeleteAllItems();
    
    HTREEITEM hRoot = m_treeResult.InsertItem(L"格式化结果", TVI_ROOT);
    
    CString remaining = text;
    int lineNum = 1;
    
    while (remaining.GetLength() > 0)
    {
        int pos = remaining.Find(L'\n');
        CString line;
        
        if (pos >= 0)
        {
            line = remaining.Left(pos);
            remaining = remaining.Mid(pos + 1);
        }
        else
        {
            line = remaining;
            remaining = L"";
        }
        
        CString itemText;
        itemText.Format(L"%d: %s", lineNum++, line);
        m_treeResult.InsertItem(itemText, hRoot);
    }
    
    m_treeResult.Expand(hRoot, TVE_EXPAND);
}

void CJsonParserDlg::OnBnClickedButtonFormat()
{
    CString input;
    m_editInput.GetWindowText(input);
    
    if (input.IsEmpty())
    {
        m_treeResult.DeleteAllItems();
        m_treeResult.InsertItem(L"请输入文本", TVI_ROOT);
        return;
    }
    
    std::wstring str = (LPCWSTR)input;
    JsonNode* root = ParseJson(str);
    
    if (root)
    {
        m_treeResult.DeleteAllItems();
        AddToTree(TVI_ROOT, root);
        delete root;
    }
    else
    {
        FormatNonJson(input);
    }
}
