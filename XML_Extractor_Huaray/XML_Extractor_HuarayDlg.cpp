
// XML_Extractor_HuarayDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "XML_Extractor_Huaray.h"
#include "XML_Extractor_HuarayDlg.h"
#include "afxdialogex.h"

#include "tinyxml2.h"
#include <vector>
#include "IMVApi.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

using namespace tinyxml2;
unsigned int feature_num = 0;

// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CXMLExtractorHuarayDlg 대화 상자



CXMLExtractorHuarayDlg::CXMLExtractorHuarayDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_XML_EXTRACTOR_HUARAY_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CXMLExtractorHuarayDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_FEATURE, m_listFeature);
	DDX_Control(pDX, IDC_LIST_INFO, m_listInfo);
	DDX_Control(pDX, IDC_COMBO_CAMERA, m_combo);
}

BEGIN_MESSAGE_MAP(CXMLExtractorHuarayDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON_XML, &CXMLExtractorHuarayDlg::OnBnClickedButtonXml)
	ON_LBN_SELCHANGE(IDC_LIST_FEATURE, &CXMLExtractorHuarayDlg::OnLbnSelchangeListFeature)
	ON_BN_CLICKED(IDC_BUTTON2, &CXMLExtractorHuarayDlg::OnBnClickedButton2)
END_MESSAGE_MAP()


// CXMLExtractorHuarayDlg 메시지 처리기

BOOL CXMLExtractorHuarayDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	ModifyStyle(WS_THICKFRAME, WS_BORDER);  // 크기 조절 비활성화

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	IMV_DeviceList deviceInfoList = {};  // 구조체 zero-init (쓰레기값 방지)
	int ret;

	ret = IMV_EnumDevices(&deviceInfoList, interfaceTypeAll);
	if (IMV_OK != ret)
	{
		m_combo.AddString(_T("Enumeration devices failed!"));
		return TRUE;
	}

	if (deviceInfoList.nDevNum < 1)
	{
		m_combo.AddString(_T("No camera found."));
		return TRUE;
	}

	for (unsigned int i = 0; i < deviceInfoList.nDevNum; i++) {
		const IMV_DeviceInfo& dev = deviceInfoList.pDevInfo[i];
		CString displayName;
		if (strlen(dev.modelName) > 0)
			displayName.Format(_T("%S  [%S]"), dev.modelName, dev.serialNumber);
		else
			displayName = CString(dev.cameraKey);  // fallback: Vendor:SerialNumber
		m_combo.AddString(displayName);
	}
	m_combo.SetCurSel(0);


	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CXMLExtractorHuarayDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CXMLExtractorHuarayDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CXMLExtractorHuarayDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CXMLExtractorHuarayDlg::OnBnClickedButtonXml()
{
	CFileDialog dlg(TRUE, _T("xml"), nullptr,
		OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,
		_T("XML Files (*.xml)|*.xml|All Files (*.*)|*.*||"));

	if (dlg.DoModal() != IDOK)
		return;

	m_strXmlFilePath = CStringA(dlg.GetPathName());
	SetWindowText(_T("XML Extractor - ") + dlg.GetFileName());

	const char* path = m_strXmlFilePath.GetString();
	tinyxml2::XMLDocument doc;
	if (doc.LoadFile(path) != XML_SUCCESS) {
		AfxMessageBox(_T("Failed to load XML file."));
		return;
	}

	XMLElement* root = doc.RootElement();
	if (!root) {
		AfxMessageBox(_T("No XML root element."));
		return;
	}

	m_listFeature.ResetContent();
	m_listInfo.ResetContent();
	m_featureMap.clear();
	feature_num = 0;

	std::vector<const char*> featureTags;

	XMLElement* firstGroupElem = root->FirstChildElement("Group");
	XMLElement* firstCategoryElem = firstGroupElem ? firstGroupElem->FirstChildElement("Category") : nullptr;
	if (!firstCategoryElem) return;

	for (XMLElement* pElem = firstCategoryElem->FirstChildElement("pFeature");
		pElem != nullptr;
		pElem = pElem->NextSiblingElement("pFeature"))
	{
		const char* name = pElem->GetText();
		if (name) featureTags.push_back(name);
	}

	for (XMLElement* groupElem = root->FirstChildElement("Group");
		groupElem != nullptr;
		groupElem = groupElem->NextSiblingElement("Group"))
	{
		m_listFeature.AddString(CString("----------------------------"));
		const char* comment = groupElem->Attribute("Comment");
		if (!comment) continue;

		for (const char* tag : featureTags)
		{
			if (strcmp(comment, tag) != 0) continue;

			// --- LIST_FEATURE: feature names from Category/pFeature ---
			for (XMLElement* catElem = groupElem->FirstChildElement("Category");
				catElem != nullptr;
				catElem = catElem->NextSiblingElement("Category"))
			{
				for (XMLElement* pElem = catElem->FirstChildElement("pFeature");
					pElem != nullptr;
					pElem = pElem->NextSiblingElement("pFeature"))
				{
					const char* featureName = pElem->GetText();
					if (featureName) {
						m_listFeature.AddString(CString(featureName));
						//output << comment << "," << catElem->Attribute("Name") << "," << featureName << "\n";
						feature_num++;
					}
				}
			}

			// --- featureMap: Enumeration 속성 저장 ---
			for (XMLElement* e = groupElem->FirstChildElement("Enumeration");
				e != nullptr;
				e = e->NextSiblingElement("Enumeration"))
			{
				const char* name = e->Attribute("Name");
				if (!name) continue;
				FeatureInfo fi;
				fi.type        = _T("Enum");
				fi.visibility  = e->FirstChildElement("Visibility")  ? CString(e->FirstChildElement("Visibility")->GetText())  : _T("");
				fi.displayName = e->FirstChildElement("DisplayName") ? CString(e->FirstChildElement("DisplayName")->GetText()) : _T("");
				for (XMLElement* entry = e->FirstChildElement("EnumEntry");
					entry != nullptr;
					entry = entry->NextSiblingElement("EnumEntry"))
				{
					const char* entryName = entry->Attribute("Name");
					if (entryName) fi.enumEntries.push_back(CString(entryName));
				}
				m_featureMap[CString(name)] = fi;
			}

			// --- featureMap: Integer 속성 저장 ---
			for (XMLElement* e = groupElem->FirstChildElement("Integer");
				e != nullptr;
				e = e->NextSiblingElement("Integer"))
			{
				const char* name = e->Attribute("Name");
				if (!name) continue;
				FeatureInfo fi;
				fi.type        = _T("Int");
				fi.visibility  = e->FirstChildElement("Visibility") ? CString(e->FirstChildElement("Visibility")->GetText()) : _T("");
				fi.displayName = e->FirstChildElement("DisplayName") ? CString(e->FirstChildElement("DisplayName")->GetText()) : _T("");
				fi.min         = e->FirstChildElement("Min") ? CString(e->FirstChildElement("Min")->GetText()) : _T("");
				fi.max         = e->FirstChildElement("Max") ? CString(e->FirstChildElement("Max")->GetText()) : _T("");
				fi.inc         = e->FirstChildElement("Inc") ? CString(e->FirstChildElement("Inc")->GetText()) : _T("");
				m_featureMap[CString(name)] = fi;
			}

			// --- featureMap: Float 속성 저장 ---
			for (XMLElement* e = groupElem->FirstChildElement("Float");
				e != nullptr;
				e = e->NextSiblingElement("Float"))
			{
				const char* name = e->Attribute("Name");
				if (!name) continue;
				FeatureInfo fi;
				fi.type        = _T("Float");
				fi.visibility  = e->FirstChildElement("Visibility")  ? CString(e->FirstChildElement("Visibility")->GetText())  : _T("");
				fi.displayName = e->FirstChildElement("DisplayName") ? CString(e->FirstChildElement("DisplayName")->GetText()) : _T("");
				fi.min         = e->FirstChildElement("Min") ? CString(e->FirstChildElement("Min")->GetText()) : _T("");
				fi.max         = e->FirstChildElement("Max") ? CString(e->FirstChildElement("Max")->GetText()) : _T("");
				m_featureMap[CString(name)] = fi;
			}

			// --- featureMap: Boolean 속성 저장 ---
			for (XMLElement* e = groupElem->FirstChildElement("Boolean");
				e != nullptr;
				e = e->NextSiblingElement("Boolean"))
			{
				const char* name = e->Attribute("Name");
				if (!name) continue;
				FeatureInfo fi;
				fi.type         = _T("Bool");
				fi.visibility   = e->FirstChildElement("Visibility")  ? CString(e->FirstChildElement("Visibility")->GetText())  : _T("");
				fi.displayName  = e->FirstChildElement("DisplayName") ? CString(e->FirstChildElement("DisplayName")->GetText()) : _T("");
				fi.currentValue = e->FirstChildElement("Value")       ? CString(e->FirstChildElement("Value")->GetText())       : _T("");
				m_featureMap[CString(name)] = fi;
			}

			// --- featureMap: String/StringReg 속성 저장 ---
			for (const char* tag : { "StringReg", "String" })
			{
				for (XMLElement* e = groupElem->FirstChildElement(tag);
					e != nullptr;
					e = e->NextSiblingElement(tag))
				{
					const char* name = e->Attribute("Name");
					if (!name) continue;
					FeatureInfo fi;
					fi.type         = _T("String");
					fi.visibility   = e->FirstChildElement("Visibility")  ? CString(e->FirstChildElement("Visibility")->GetText())  : _T("");
					fi.displayName  = e->FirstChildElement("DisplayName") ? CString(e->FirstChildElement("DisplayName")->GetText()) : _T("");
					fi.currentValue = e->FirstChildElement("Value")       ? CString(e->FirstChildElement("Value")->GetText())       : _T("");
					m_featureMap[CString(name)] = fi;
				}
			}
		}
	}
}

void CXMLExtractorHuarayDlg::OnLbnSelchangeListFeature()
{
	int idx = m_listFeature.GetCurSel();
	if (idx == LB_ERR) return;

	CString selectedName;
	m_listFeature.GetText(idx, selectedName);

	m_listInfo.ResetContent();

	auto it = m_featureMap.find(selectedName);
	if (it == m_featureMap.end()) return;

	const FeatureInfo& fi = it->second;
	CString line;

	line.Format(_T("Type        : %s"), (LPCTSTR)fi.type);
	m_listInfo.AddString(line);

	line.Format(_T("Visibility  : %s"), fi.visibility.IsEmpty() ? _T("-") : (LPCTSTR)fi.visibility);
	m_listInfo.AddString(line);

	if (!fi.displayName.IsEmpty()) {
		line.Format(_T("DisplayName : %s"), (LPCTSTR)fi.displayName);
		m_listInfo.AddString(line);
	}

	if (fi.type == _T("Enum")) {
		m_listInfo.AddString(_T("--- Options ---"));
		for (const CString& entry : fi.enumEntries) {
			line.Format(_T("  %s"), (LPCTSTR)entry);
			m_listInfo.AddString(line);
		}
	}
	else if (fi.type == _T("Bool") || fi.type == _T("String")) {
		line.Format(_T("Value       : %s"), fi.currentValue.IsEmpty() ? _T("-") : (LPCTSTR)fi.currentValue);
		m_listInfo.AddString(line);
	}
	else {
		if (!fi.min.IsEmpty()) {
			line.Format(_T("Min         : %s"), (LPCTSTR)fi.min);
			m_listInfo.AddString(line);
		}
		if (!fi.max.IsEmpty()) {
			line.Format(_T("Max         : %s"), (LPCTSTR)fi.max);
			m_listInfo.AddString(line);
		}
		if (!fi.inc.IsEmpty()) {
			line.Format(_T("Inc (Step)  : %s"), (LPCTSTR)fi.inc);
			m_listInfo.AddString(line);
		}
	}
}

void CXMLExtractorHuarayDlg::OnBnClickedButton2()
{
	int sel = m_combo.GetCurSel();
	if (sel == CB_ERR) {
		AfxMessageBox(_T("No camera selected."));
		return;
	}

	// XML 저장 경로 선택
	CFileDialog saveDlg(FALSE, _T("xml"), _T("camera.xml"),
		OFN_OVERWRITEPROMPT,
		_T("XML Files (*.xml)|*.xml|All Files (*.*)|*.*||"));
	if (saveDlg.DoModal() != IDOK)
		return;

	CStringA savePath(saveDlg.GetPathName());  // narrow 변환 (IMV API는 char* 요구)

	IMV_HANDLE devHandle = NULL;
	unsigned int devIndex = (unsigned int)sel;
	int ret = IMV_CreateHandle(&devHandle, modeByIndex, (void*)&devIndex);
	if (IMV_OK != ret) {
		AfxMessageBox(_T("Create devHandle failed!"));
		return;
	}

	ret = IMV_Open(devHandle);
	if (IMV_OK != ret) {
		AfxMessageBox(_T("Open Camera failed!"));
		IMV_DestroyHandle(devHandle);
		return;
	}

	ret = IMV_DownLoadGenICamXML(devHandle, savePath.GetString());
	if (IMV_OK != ret)
		AfxMessageBox(_T("Failed to download XML."));
	else
		AfxMessageBox(_T("XML saved successfully."));

	IMV_Close(devHandle);
	IMV_DestroyHandle(devHandle);
}
