
// XML_Extractor_HuarayDlg.h: 헤더 파일
//

#pragma once
#include <map>
#include <string>
#include <vector>

struct FeatureInfo {
	CString type;
	CString visibility;
	CString displayName;
	CString min;
	CString max;
	CString inc;
	CString currentValue;             // Bool / String 현재 값
	std::vector<CString> enumEntries; // Enum 선택 가능 항목들
};

// CXMLExtractorHuarayDlg 대화 상자
class CXMLExtractorHuarayDlg : public CDialogEx
{
// 생성입니다.
public:
	CXMLExtractorHuarayDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_XML_EXTRACTOR_HUARAY_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnBnClickedButtonXml();
	afx_msg void OnLbnSelchangeListFeature();
	DECLARE_MESSAGE_MAP()

public:
	CStringA m_strXmlFilePath;
	CListBox m_listFeature;
	CListBox m_listInfo;
	std::map<CString, FeatureInfo> m_featureMap;
	afx_msg void OnBnClickedButton2();
	CComboBox m_combo;
};
