#pragma once

class CToolTipEx : public IToolTip
	, public IMsgFilter
	, public SHostWnd
{
public:
	CToolTipEx(void);
	virtual ~CToolTipEx(void);

	BOOL CreateWnd();
	HWND Hwnd();

public://IToolTip
	STDMETHOD_(BOOL, Create)(THIS) OVERRIDE;
	STDMETHOD_(BOOL, Destroy)(THIS) OVERRIDE;
	STDMETHOD_(BOOL, PreTranslateMessage)(THIS_ MSG* pMsg) OVERRIDE;
	STDMETHOD_(void, UpdateTip)(THIS_ const TIPID* id, RECT rc, LPCTSTR pszTip, int nScale) OVERRIDE;
	STDMETHOD_(void, SetToolTip)(THIS_ LPCRECT rc, UINT tipAlign, LPCTSTR pszTip, int nScale) OVERRIDE;
	STDMETHOD_(void, ClearTip)(THIS) OVERRIDE;
	STDMETHOD_(void, RelayEvent)(THIS_ const MSG* pMsg) OVERRIDE;

	STDMETHOD_(long, AddRef)(THIS) OVERRIDE {
		return SNativeWnd::AddRef();
	}
	STDMETHOD_(long, Release)(THIS) OVERRIDE {
		return SNativeWnd::Release();
	}
	STDMETHOD_(void, OnFinalRelease)(THIS) OVERRIDE {
		delete this;
	}

	STDMETHOD_(IMsgFilter*, GetMsgFilter)(THIS) OVERRIDE {
		return this;
	}

	virtual IToolTip* CreateTooltip() const { return NULL; }
	virtual void DestroyTooltip(IToolTip* pTooltip) {}
protected:
	int OnCreate(LPCREATESTRUCT lpCreateStruct);
	BOOL OnInitDialog(HWND wndFocus, LPARAM lInitParam);
	void OnTimer(UINT_PTR idEvent);

	BEGIN_MSG_MAP_EX(CToolTipEx)
		MSG_WM_CREATE(OnCreate)
		MSG_WM_INITDIALOG(OnInitDialog)
		MSG_WM_TIMER(OnTimer)
		CHAIN_MSG_MAP(SHostWnd)
		REFLECT_NOTIFICATIONS_EX()
		END_MSG_MAP()

	void ShowTip(BOOL bShow);

private:
	HWND m_hWnd;
	DWORD		   m_Tick;
	int            m_nDelay;
	int            m_nShowSpan;
	SStringT       m_strTip;
	int            m_nScale;
	CRect          m_rcTarget;
	SStatic* m_txtTip;
	TIPID          m_id;
	bool	m_bShow;
};

