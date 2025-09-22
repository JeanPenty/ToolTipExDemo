#include "stdafx.h"
#include "CToolTipEx.h"

#define TIMERID_DELAY2   1
#define TIMERID_SPAN2     2
#define MARGIN_TIP2        5

CToolTipEx::CToolTipEx(void) : SHostWnd(_T("LAYOUT:XML_TOOLTIP"))
, m_nDelay(50)
, m_nShowSpan(5000)
, m_Tick(0)
{
	m_id.dwHi = m_id.dwLow = 0;
	m_bShow = false;
}

CToolTipEx::~CToolTipEx(void)
{
	//
}

BOOL CToolTipEx::CreateWnd()
{
	m_hWnd = SHostWnd::Create(::GetActiveWindow(), 0, 0, 0, 0);
	SendMessage(WM_INITDIALOG);

	return TRUE;
}

HWND CToolTipEx::Hwnd()
{
	return m_hWnd;
}

BOOL CToolTipEx::Create()
{
	CreateWnd();

	return TRUE;
}

BOOL CToolTipEx::Destroy()
{
	return TRUE;
}

BOOL CToolTipEx::PreTranslateMessage(MSG* pMsg)
{
	if (IsWindow())
		RelayEvent(pMsg);

	return FALSE;
}

void CToolTipEx::UpdateTip(const TIPID* id, RECT rc, LPCTSTR pszTip, int nScale)
{
	if (m_id.dwHi == id->dwHi && m_id.dwLow == id->dwLow) return;

	m_id = *id;
	m_rcTarget = rc;
	m_strTip = pszTip;
	m_strTip.Replace(_T("\\n"), _T("\n"));

	if (IsWindowVisible())
		ShowTip(TRUE);
}

void CToolTipEx::SetToolTip(LPCRECT rc, UINT tipAlign, LPCTSTR pszTip, int nScale)
{
}

void CToolTipEx::ClearTip()
{
	m_id.dwHi = m_id.dwLow = 0;
	ShowTip(FALSE);
}

void CToolTipEx::RelayEvent(const MSG* pMsg)
{
	switch (pMsg->message)
	{
	case WM_LBUTTONDOWN:
	case WM_LBUTTONUP:
	case WM_RBUTTONDOWN:
	case WM_RBUTTONUP:
	case WM_MBUTTONUP:
	case WM_MBUTTONDOWN:
		OnTimer(TIMERID_SPAN2);//hide tip
		break;
	case WM_MOUSEMOVE:
	{
		CPoint pt(GET_X_LPARAM(pMsg->lParam), GET_Y_LPARAM(pMsg->lParam));
		if (!m_rcTarget.PtInRect(pt))
		{
			OnTimer(TIMERID_SPAN2);//hide tip
		}
		else if (/*!IsWindowVisible() &&*/ !m_strTip.IsEmpty())
		{
			DWORD t = ::GetTickCount();
			if ((t - m_Tick) > DWORD(m_nDelay))
			{
				KillTimer(TIMERID_DELAY2);
				SetTimer(TIMERID_DELAY2, m_nDelay);
				m_Tick = t;
			}
			::ClientToScreen(pMsg->hwnd, &pt);
			SetWindowPos(0, pt.x, pt.y + 18, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOSENDCHANGING | SWP_NOACTIVATE);
		}
	}
	break;
	default:
		break;
	}
}

int CToolTipEx::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	SHostWnd::OnCreate(lpCreateStruct);

	return 0;
}

BOOL CToolTipEx::OnInitDialog(HWND wndFocus, LPARAM lInitParam)
{
	m_txtTip = FindChildByName2<SStatic>(L"txt_tip");
	return TRUE;
}

void CToolTipEx::OnTimer(UINT_PTR idEvent)
{
	SetMsgHandled(FALSE);
	switch (idEvent)
	{
	case TIMERID_DELAY2:
	{
		if (!m_bShow)
		{
			KillTimer(TIMERID_DELAY2);
			ShowTip(TRUE);
			m_bShow = true;
		}
		SetTimer(TIMERID_SPAN2, m_nShowSpan);
	}
	break;
	case TIMERID_SPAN2:
	{
		ShowTip(FALSE);
		KillTimer(TIMERID_SPAN2);
		m_bShow = false;
	}
	break;
	}
}

void CToolTipEx::ShowTip(BOOL bShow)
{
	if (!bShow)
	{
		ShowWindow(SW_HIDE);
		m_rcTarget.SetRect(0, 0, 0, 0);
		m_strTip = _T("");
	}
	else if (!m_strTip.IsEmpty())
	{
		ShowWindow(SW_SHOW);
		m_txtTip->SetWindowText(m_strTip);
	}
}