
#pragma once

enum JsonValueType
{
    JSON_NULL,
    JSON_BOOL,
    JSON_NUMBER,
    JSON_STRING,
    JSON_ARRAY,
    JSON_OBJECT,
    JSON_UNKNOWN
};

struct JsonNode
{
    JsonValueType type;
    std::wstring key;
    std::wstring value;
    std::vector<JsonNode*> children;
    
    JsonNode() : type(JSON_NULL) {}
    ~JsonNode()
    {
        for (size_t i = 0; i < children.size(); i++)
        {
            delete children[i];
        }
        children.clear();
    }
};

class CJsonParserDlg : public CDialog
{
public:
    CJsonParserDlg(CWnd* pParent = NULL);

    enum { IDD = IDD_JSONPARSER_DIALOG };

    protected:
    virtual void DoDataExchange(CDataExchange* pDX);

protected:
    HICON m_hIcon;

    virtual BOOL OnInitDialog();
    afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
    afx_msg void OnPaint();
    afx_msg HCURSOR OnQueryDragIcon();
    DECLARE_MESSAGE_MAP()

public:
    CEdit m_editInput;
    CTreeCtrl m_treeResult;
    CButton m_btnFormat;
    
    afx_msg void OnBnClickedButtonFormat();
    
private:
    JsonNode* ParseJson(const std::wstring& str);
    JsonNode* ParseValue(const std::wstring& str, size_t& pos);
    JsonNode* ParseObject(const std::wstring& str, size_t& pos);
    JsonNode* ParseArray(const std::wstring& str, size_t& pos);
    JsonNode* ParseString(const std::wstring& str, size_t& pos);
    JsonNode* ParseNumber(const std::wstring& str, size_t& pos);
    JsonNode* ParseBool(const std::wstring& str, size_t& pos);
    JsonNode* ParseNull(const std::wstring& str, size_t& pos);
    
    void SkipWhitespace(const std::wstring& str, size_t& pos);
    void AddToTree(HTREEITEM hParent, JsonNode* node);
    void FormatNonJson(const CString& input);
    std::wstring FormatJsonText(const std::wstring& str);
    void DisplayFormattedText(const CString& text);
};
