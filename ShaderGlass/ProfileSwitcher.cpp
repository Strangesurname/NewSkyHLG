#include "pch.h"
#include "ProfileSwitcher.h"
#include <filesystem>
#include <algorithm>
#include <cwctype>
#include <cmath>

#pragma comment(lib, "gdiplus.lib")

namespace
{
struct HotkeyCaptureData
{
    const wchar_t* title;
    UINT hotkeyWord;
};

static float Clamp01(float v)
{
    if(v < 0.0f) return 0.0f;
    if(v > 1.0f) return 1.0f;
    return v;
}

static float SmoothStep(float edge0, float edge1, float x)
{
    float t = Clamp01((x - edge0) / max(0.0001f, edge1 - edge0));
    return t * t * (3.0f - 2.0f * t);
}
}

ProfileSwitcher::ProfileSwitcher()
{
    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    if(Gdiplus::GdiplusStartup(&m_gdiplusToken, &gdiplusStartupInput, nullptr) == Gdiplus::Ok)
    {
        m_gdiplusReady = true;
    }
}

ProfileSwitcher::~ProfileSwitcher()
{
    Shutdown();
    if(m_gdiplusReady)
    {
        Gdiplus::GdiplusShutdown(m_gdiplusToken);
        m_gdiplusReady = false;
    }
}

void ProfileSwitcher::Initialize(HWND ownerWindow, HINSTANCE instance, LoadProfileCallback loadCallback)
{
    m_ownerWindow = ownerWindow;
    m_instance = instance;
    m_loadCallback = loadCallback;
    ScanProfiles();

    WNDCLASSEXW wc {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.lpfnWndProc = ProfileSwitcher::OverlayWndProc;
    wc.hInstance = m_instance;
    wc.lpszClassName = L"ShaderGlassProfileOverlayClass";
    RegisterClassExW(&wc);

    m_overlayWindow = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
        L"ShaderGlassProfileOverlayClass",
        nullptr,
        WS_POPUP,
        0, 0, 100, 100,
        m_ownerWindow,
        nullptr,
        m_instance,
        this);

    UpdateOverlayBounds();
}

void ProfileSwitcher::Shutdown()
{
    if(m_ownerWindow)
    {
        KillTimer(m_ownerWindow, TIMER_ANIM);
    }
    if(m_overlayWindow)
    {
        DestroyWindow(m_overlayWindow);
        m_overlayWindow = nullptr;
    }
}

std::wstring ProfileSwitcher::GetExecutableDirectory()
{
    wchar_t buf[MAX_PATH * 2] = {0};
    GetModuleFileNameW(nullptr, buf, _countof(buf));
    std::filesystem::path p(buf);
    return p.parent_path().wstring();
}

bool ProfileSwitcher::ParseLeadingNumber(const std::wstring& stem, int& outNumber)
{
    size_t dotPos = stem.find(L'.');
    if(dotPos == std::wstring::npos || dotPos == 0)
    {
        return false;
    }
    for(size_t i = 0; i < dotPos; ++i)
    {
        if(!iswdigit(stem[i]))
        {
            return false;
        }
    }
    try
    {
        long long val = std::stoll(stem.substr(0, dotPos));
        if(val < 0 || val > INT_MAX)
        {
            return false;
        }
        outNumber = static_cast<int>(val);
        return true;
    }
    catch(...)
    {
        return false;
    }
}

void ProfileSwitcher::ScanProfiles()
{
    std::wstring prevPath;
    if(m_currentProfilePos >= 0 && m_currentProfilePos < static_cast<int>(m_profiles.size()))
    {
        prevPath = m_profiles[m_currentProfilePos].fullPath;
    }

    m_profiles.clear();
    m_currentProfilePos = -1;

    std::filesystem::path profilesDir = std::filesystem::path(GetExecutableDirectory()) / L"Profiles";
    std::error_code ec;
    if(!std::filesystem::exists(profilesDir, ec) || !std::filesystem::is_directory(profilesDir, ec))
    {
        return;
    }

    for(const auto& entry : std::filesystem::directory_iterator(profilesDir, ec))
    {
        if(ec) break;
        if(!entry.is_regular_file(ec)) continue;

        const auto& path = entry.path();
        std::wstring ext = path.extension().wstring();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::towlower);
        if(ext != L".sgp") continue;

        std::wstring stem = path.stem().wstring();
        int num = 0;
        if(!ParseLeadingNumber(stem, num)) continue;

        NumberedProfileEntry item;
        item.indexNumber = num;
        item.fullPath = path.wstring();
        item.displayName = stem;
        m_profiles.push_back(std::move(item));
    }

    std::stable_sort(m_profiles.begin(), m_profiles.end(), [](const NumberedProfileEntry& a, const NumberedProfileEntry& b) {
        if(a.indexNumber != b.indexNumber)
        {
            return a.indexNumber < b.indexNumber;
        }
        return a.displayName < b.displayName;
    });

    if(!prevPath.empty())
    {
        for(size_t i = 0; i < m_profiles.size(); ++i)
        {
            if(_wcsicmp(m_profiles[i].fullPath.c_str(), prevPath.c_str()) == 0)
            {
                m_currentProfilePos = static_cast<int>(i);
                break;
            }
        }
    }
}

int ProfileSwitcher::FindClosestIndex(int targetNum, int direction, int excludePos) const
{
    int bestPos = -1;
    int bestDist = INT_MAX;

    for(int i = 0; i < static_cast<int>(m_profiles.size()); ++i)
    {
        if(i == excludePos) continue;
        int n = m_profiles[i].indexNumber;
        if(direction > 0 && n < targetNum) continue;
        if(direction < 0 && n > targetNum) continue;

        int dist = std::abs(n - targetNum);
        if(dist < bestDist)
        {
            bestDist = dist;
            bestPos = i;
        }
    }

    if(bestPos != -1)
    {
        return bestPos;
    }

    for(int i = 0; i < static_cast<int>(m_profiles.size()); ++i)
    {
        if(i == excludePos) continue;
        int dist = std::abs(m_profiles[i].indexNumber - targetNum);
        if(dist < bestDist)
        {
            bestDist = dist;
            bestPos = i;
        }
    }
    return bestPos;
}

bool ProfileSwitcher::SwitchNext()
{
    ScanProfiles();
    if(m_profiles.empty())
    {
        return false;
    }

    int targetPos = -1;
    if(m_currentProfilePos < 0)
    {
        targetPos = 0;
    }
    else
    {
        int currNum = m_profiles[m_currentProfilePos].indexNumber;
        int desiredNum = currNum + 1;

        for(int i = m_currentProfilePos + 1; i < static_cast<int>(m_profiles.size()); ++i)
        {
            if(m_profiles[i].indexNumber >= desiredNum)
            {
                targetPos = i;
                break;
            }
        }
        if(targetPos == -1)
        {
            targetPos = FindClosestIndex(desiredNum, 1, m_currentProfilePos);
        }
        if(targetPos == -1)
        {
            targetPos = 0;
        }
    }

    if(targetPos == m_currentProfilePos && m_profiles.size() == 1)
    {
        StartOverlayAnimation(1);
        return true;
    }

    m_currentProfilePos = targetPos;
    if(m_loadCallback)
    {
        m_loadCallback(m_profiles[m_currentProfilePos].fullPath);
    }

    StartOverlayAnimation(1);
    return true;
}

bool ProfileSwitcher::SwitchPrevious()
{
    ScanProfiles();
    if(m_profiles.empty())
    {
        return false;
    }

    int targetPos = -1;
    if(m_currentProfilePos < 0)
    {
        targetPos = static_cast<int>(m_profiles.size()) - 1;
    }
    else
    {
        int currNum = m_profiles[m_currentProfilePos].indexNumber;
        int desiredNum = currNum - 1;

        for(int i = m_currentProfilePos - 1; i >= 0; --i)
        {
            if(m_profiles[i].indexNumber <= desiredNum)
            {
                targetPos = i;
                break;
            }
        }
        if(targetPos == -1)
        {
            targetPos = FindClosestIndex(desiredNum, -1, m_currentProfilePos);
        }
        if(targetPos == -1)
        {
            targetPos = static_cast<int>(m_profiles.size()) - 1;
        }
    }

    if(targetPos == m_currentProfilePos && m_profiles.size() == 1)
    {
        StartOverlayAnimation(-1);
        return true;
    }

    m_currentProfilePos = targetPos;
    if(m_loadCallback)
    {
        m_loadCallback(m_profiles[m_currentProfilePos].fullPath);
    }

    StartOverlayAnimation(-1);
    return true;
}

void ProfileSwitcher::BuildSnapshot(int centerPos, DisplaySlotSnapshot& outSnap) const
{
    outSnap.aboveText.clear();
    outSnap.centerText.clear();
    outSnap.belowText.clear();

    int count = static_cast<int>(m_profiles.size());
    if(count <= 0 || centerPos < 0 || centerPos >= count)
    {
        return;
    }

    outSnap.centerText = m_profiles[centerPos].displayName;

    if(centerPos + 1 < count)
    {
        outSnap.aboveText = m_profiles[centerPos + 1].displayName;
    }
    else if(count > 1)
    {
        outSnap.aboveText = m_profiles[0].displayName;
    }

    if(centerPos - 1 >= 0)
    {
        outSnap.belowText = m_profiles[centerPos - 1].displayName;
    }
    else if(count > 1)
    {
        outSnap.belowText = m_profiles[count - 1].displayName;
    }
}

void ProfileSwitcher::StartOverlayAnimation(int direction)
{
    if(!m_overlayWindow || !IsWindowVisible(m_ownerWindow))
    {
        return;
    }

    if(m_active)
    {
        m_prevSnapshot = m_currSnapshot;
        m_transitioning = true;
        m_transitionProgress = 0.0f;
    }
    else
    {
        m_transitioning = false;
        m_transitionProgress = 1.0f;
    }

    m_transitionDir = direction;
    BuildSnapshot(m_currentProfilePos, m_currSnapshot);
    if(!m_active)
    {
        m_prevSnapshot = m_currSnapshot;
    }

    m_animStartTick = GetTickCount64();
    m_lastFrameTick = m_animStartTick;
    m_active = true;

    UpdateOverlayBounds();
    ShowWindow(m_overlayWindow, SW_SHOWNOACTIVATE);
    SetTimer(m_ownerWindow, TIMER_ANIM, 15, nullptr);

    HDC screenDc = GetDC(nullptr);
    RECT rc;
    GetWindowRect(m_overlayWindow, &rc);
    RenderFrame(screenDc, rc.right - rc.left, rc.bottom - rc.top);
    ReleaseDC(nullptr, screenDc);
}

void ProfileSwitcher::OnResize(HWND hWnd)
{
    UNREFERENCED_PARAMETER(hWnd);
    UpdateOverlayBounds();
}

void ProfileSwitcher::UpdateOverlayBounds()
{
    if(!m_ownerWindow || !m_overlayWindow || !IsWindow(m_ownerWindow))
    {
        return;
    }

    RECT clientRc {};
    if(!GetClientRect(m_ownerWindow, &clientRc))
    {
        return;
    }

    POINT topLeft {clientRc.left, clientRc.top};
    ClientToScreen(m_ownerWindow, &topLeft);

    int clientW = max(1, static_cast<int>(clientRc.right - clientRc.left));
    int clientH = max(1, static_cast<int>(clientRc.bottom - clientRc.top));

    int boxW = static_cast<int>(std::lround(clientW * 0.28f));
    int boxH = static_cast<int>(std::lround(clientH * 0.22f));
    boxW = max(120, min(boxW, clientW));
    boxH = max(72, min(boxH, clientH));

    int boxX = topLeft.x + static_cast<int>(std::lround(clientW * 0.38f));
    int boxY = topLeft.y + static_cast<int>(std::lround(clientH * 0.45f));

    if(boxX + boxW > topLeft.x + clientW)
    {
        boxX = topLeft.x + clientW - boxW;
    }
    if(boxY + boxH > topLeft.y + clientH)
    {
        boxY = topLeft.y + clientH - boxH;
    }
    if(boxX < topLeft.x) boxX = topLeft.x;
    if(boxY < topLeft.y) boxY = topLeft.y;

    SetWindowPos(m_overlayWindow, HWND_TOPMOST, boxX, boxY, boxW, boxH, SWP_NOACTIVATE);
}

void ProfileSwitcher::OnTimer(UINT_PTR timerId)
{
    if(timerId != TIMER_ANIM || !m_active || !m_overlayWindow)
    {
        return;
    }

    ULONGLONG now = GetTickCount64();
    ULONGLONG dtMs = now - m_lastFrameTick;
    m_lastFrameTick = now;

    ULONGLONG elapsed = now - m_animStartTick;
    if(elapsed >= TOTAL_DURATION_MS)
    {
        m_active = false;
        m_transitioning = false;
        KillTimer(m_ownerWindow, TIMER_ANIM);
        ShowWindow(m_overlayWindow, SW_HIDE);
        return;
    }

    if(m_transitioning)
    {
        float step = static_cast<float>(dtMs) / static_cast<float>(TRANSITION_DURATION_MS);
        m_transitionProgress += step;
        if(m_transitionProgress >= 1.0f)
        {
            m_transitionProgress = 1.0f;
            m_transitioning = false;
        }
    }

    HDC screenDc = GetDC(nullptr);
    RECT rc;
    GetWindowRect(m_overlayWindow, &rc);
    RenderFrame(screenDc, rc.right - rc.left, rc.bottom - rc.top);
    ReleaseDC(nullptr, screenDc);
}

void ProfileSwitcher::OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);
    RECT rc;
    GetClientRect(hWnd, &rc);
    RenderFrame(hdc, rc.right - rc.left, rc.bottom - rc.top);
    EndPaint(hWnd, &ps);
}

std::wstring ProfileSwitcher::FitTextToWidth(Gdiplus::Graphics& g, const std::wstring& text, Gdiplus::Font& font, float maxWidth)
{
    if(text.empty() || maxWidth <= 4.0f)
    {
        return L"";
    }

    Gdiplus::StringFormat fmt(Gdiplus::StringFormat::GenericTypographic());
    fmt.SetFormatFlags(fmt.GetFormatFlags() | Gdiplus::StringFormatFlagsNoWrap);

    Gdiplus::RectF bounds;
    g.MeasureString(text.c_str(), -1, &font, Gdiplus::PointF(0.0f, 0.0f), &fmt, &bounds);
    if(bounds.Width <= maxWidth)
    {
        return text;
    }

    const std::wstring ellipsis = L"...";
    Gdiplus::RectF ellBounds;
    g.MeasureString(ellipsis.c_str(), -1, &font, Gdiplus::PointF(0.0f, 0.0f), &fmt, &ellBounds);
    if(ellBounds.Width > maxWidth)
    {
        return L"";
    }

    size_t lo = 0;
    size_t hi = text.size();
    while(lo < hi)
    {
        size_t mid = (lo + hi + 1) / 2;
        std::wstring candidate = text.substr(0, mid) + ellipsis;
        Gdiplus::RectF candBounds;
        g.MeasureString(candidate.c_str(), -1, &font, Gdiplus::PointF(0.0f, 0.0f), &fmt, &candBounds);
        if(candBounds.Width <= maxWidth)
        {
            lo = mid;
        }
        else
        {
            hi = mid - 1;
        }
    }

    return text.substr(0, lo) + ellipsis;
}

void ProfileSwitcher::FillRoundedRect(Gdiplus::Graphics& g, const Gdiplus::RectF& rect, float radius, const Gdiplus::Brush& brush)
{
    float r = min(radius, min(rect.Width * 0.5f, rect.Height * 0.5f));
    if(r <= 0.0f)
    {
        g.FillRectangle(&brush, rect);
        return;
    }

    Gdiplus::GraphicsPath path;
    float d = r * 2.0f;
    path.AddArc(rect.X, rect.Y, d, d, 180.0f, 90.0f);
    path.AddArc(rect.X + rect.Width - d, rect.Y, d, d, 270.0f, 90.0f);
    path.AddArc(rect.X + rect.Width - d, rect.Y + rect.Height - d, d, d, 0.0f, 90.0f);
    path.AddArc(rect.X, rect.Y + rect.Height - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
    g.FillPath(&brush, &path);
}

void ProfileSwitcher::RenderFrame(HDC targetDc, int width, int height)
{
    if(!m_gdiplusReady || width <= 0 || height <= 0 || !m_overlayWindow)
    {
        return;
    }

    ULONGLONG now = GetTickCount64();
    ULONGLONG elapsed = now - m_animStartTick;
    float fadeIn = SmoothStep(0.0f, static_cast<float>(FADE_DURATION_MS), static_cast<float>(elapsed));
    float fadeOut = 1.0f - SmoothStep(static_cast<float>(TOTAL_DURATION_MS - FADE_DURATION_MS), static_cast<float>(TOTAL_DURATION_MS), static_cast<float>(elapsed));
    float masterAlpha = Clamp01(fadeIn * fadeOut);

    HDC memDc = CreateCompatibleDC(targetDc);
    BITMAPINFO bmi {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* dibBits = nullptr;
    HBITMAP hBmp = CreateDIBSection(memDc, &bmi, DIB_RGB_COLORS, &dibBits, nullptr, 0);
    if(!hBmp || !dibBits)
    {
        DeleteDC(memDc);
        return;
    }

    HGDIOBJ oldBmp = SelectObject(memDc, hBmp);
    ZeroMemory(dibBits, static_cast<size_t>(width) * static_cast<size_t>(height) * 4);

    {
        Gdiplus::Graphics g(memDc);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
        g.SetCompositingMode(Gdiplus::CompositingModeSourceOver);

        float w = static_cast<float>(width);
        float h = static_cast<float>(height);

        float centerFontPx = max(14.0f, min(28.0f, h * 0.19f));
        float sideFontPx = max(9.0f, centerFontPx * 0.5f);

        float padY = centerFontPx * 0.15f;
        float padX = centerFontPx * 0.15f;
        float pillH = centerFontPx + padY * 2.0f;
        float pillW = max(24.0f, w - padX * 2.0f);
        float pillX = (w - pillW) * 0.5f;
        float pillY = (h - pillH) * 0.5f;

        BYTE backdropAlpha = static_cast<BYTE>(std::lround(215.0f * masterAlpha));
        if(backdropAlpha > 0)
        {
            Gdiplus::SolidBrush backdropBrush(Gdiplus::Color(backdropAlpha, 58, 58, 62));
            Gdiplus::RectF pillRect(pillX, pillY, pillW, pillH);
            FillRoundedRect(g, pillRect, pillH * 0.45f, backdropBrush);
        }

        float textMaxW = max(12.0f, pillW - padX * 2.0f);
        float aboveCenterY = pillY - sideFontPx * 0.72f - padY * 0.5f;
        float belowCenterY = pillY + pillH + sideFontPx * 0.72f + padY * 0.5f;
        float midCenterY = pillY + pillH * 0.5f;
        float shiftDist = std::fabs(aboveCenterY - midCenterY);

        Gdiplus::FontFamily fontFamily(L"Segoe UI");
        Gdiplus::Font centerFont(&fontFamily, centerFontPx, Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font sideFont(&fontFamily, sideFontPx, Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);

        Gdiplus::StringFormat fmt;
        fmt.SetAlignment(Gdiplus::StringAlignmentCenter);
        fmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        fmt.SetFormatFlags(fmt.GetFormatFlags() | Gdiplus::StringFormatFlagsNoWrap);

        float t = m_transitioning ? SmoothStep(0.0f, 1.0f, m_transitionProgress) : 1.0f;
        float dirSign = (m_transitionDir >= 0) ? 1.0f : -1.0f;

        auto drawSlot = [&](const std::wstring& rawText, float cy, Gdiplus::Font& font, float slotAlphaFactor) {
            if(rawText.empty()) return;
            BYTE a = static_cast<BYTE>(std::lround(255.0f * masterAlpha * slotAlphaFactor));
            if(a == 0) return;

            std::wstring fitted = FitTextToWidth(g, rawText, font, textMaxW);
            Gdiplus::SolidBrush textBrush(Gdiplus::Color(a, 255, 255, 255));
            Gdiplus::RectF rect(0.0f, cy - font.GetSize() * 0.75f, w, font.GetSize() * 1.5f);
            g.DrawString(fitted.c_str(), -1, &font, rect, &fmt, &textBrush);
        };

        if(!m_transitioning || t >= 1.0f)
        {
            drawSlot(m_currSnapshot.aboveText, aboveCenterY, sideFont, 0.5f);
            drawSlot(m_currSnapshot.centerText, midCenterY, centerFont, 1.0f);
            drawSlot(m_currSnapshot.belowText, belowCenterY, sideFont, 0.5f);
        }
        else
        {
            float outAlpha = 1.0f - t;
            float inAlpha = t;
            float dy = dirSign * shiftDist * t;

            drawSlot(m_prevSnapshot.aboveText, aboveCenterY + dy, sideFont, 0.5f * outAlpha);
            drawSlot(m_prevSnapshot.centerText, midCenterY + dy, centerFont, outAlpha);
            drawSlot(m_prevSnapshot.belowText, belowCenterY + dy, sideFont, 0.5f * outAlpha);

            drawSlot(m_currSnapshot.aboveText, aboveCenterY - dirSign * shiftDist * (1.0f - t), sideFont, 0.5f * inAlpha);
            drawSlot(m_currSnapshot.centerText, midCenterY - dirSign * shiftDist * (1.0f - t), centerFont, inAlpha);
            drawSlot(m_currSnapshot.belowText, belowCenterY - dirSign * shiftDist * (1.0f - t), sideFont, 0.5f * inAlpha);
        }
    }

    RECT winRc {};
    GetWindowRect(m_overlayWindow, &winRc);
    POINT ptDst {winRc.left, winRc.top};
    SIZE szWnd {width, height};
    POINT ptSrc {0, 0};

    BLENDFUNCTION bf {};
    bf.BlendOp = AC_SRC_OVER;
    bf.BlendFlags = 0;
    bf.SourceConstantAlpha = 255;
    bf.AlphaFormat = AC_SRC_ALPHA;

    UpdateLayeredWindow(m_overlayWindow, targetDc, &ptDst, &szWnd, memDc, &ptSrc, 0, &bf, ULW_ALPHA);

    SelectObject(memDc, oldBmp);
    DeleteObject(hBmp);
    DeleteDC(memDc);
}

std::wstring ProfileSwitcher::FormatHotkeyLabel(UINT hotkeyWord)
{
    if(hotkeyWord == 0)
    {
        return L"None";
    }
    BYTE mods = HIBYTE(hotkeyWord);
    BYTE vk = LOBYTE(hotkeyWord);

    std::wstring label;
    if(mods & MOD_CONTROL) label += L"Ctrl+";
    if(mods & MOD_ALT) label += L"Alt+";
    if(mods & MOD_SHIFT) label += L"Shift+";
    if(mods & MOD_WIN) label += L"Win+";

    if(vk == VK_UP) label += L"Up Arrow";
    else if(vk == VK_DOWN) label += L"Down Arrow";
    else if(vk == VK_LEFT) label += L"Left Arrow";
    else if(vk == VK_RIGHT) label += L"Right Arrow";
    else
    {
        UINT scan = MapVirtualKeyW(vk, MAPVK_VK_TO_VSC);
        wchar_t keyName[64] = {0};
        if(GetKeyNameTextW(static_cast<LONG>(scan << 16), keyName, _countof(keyName)) > 0)
        {
            label += keyName;
        }
        else
        {
            wchar_t ch = static_cast<wchar_t>(vk);
            label += ch;
        }
    }
    return label;
}

INT_PTR CALLBACK ProfileSwitcher::HotkeyCaptureDlgProc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    HotkeyCaptureData* data = reinterpret_cast<HotkeyCaptureData*>(GetWindowLongPtrW(hDlg, DWLP_USER));

    switch(msg)
    {
    case WM_INITDIALOG: {
        data = reinterpret_cast<HotkeyCaptureData*>(lParam);
        SetWindowLongPtrW(hDlg, DWLP_USER, reinterpret_cast<LONG_PTR>(data));
        if(data && data->title)
        {
            SetWindowTextW(hDlg, data->title);
            std::wstring currentStr = L"Current: " + FormatHotkeyLabel(data->hotkeyWord) + L"\nPress key combination (Esc to cancel):";
            SetDlgItemTextW(hDlg, 1001, currentStr.c_str());
        }
        SetFocus(hDlg);
        return FALSE;
    }
    case WM_SYSKEYDOWN:
    case WM_KEYDOWN: {
        UINT vk = static_cast<UINT>(wParam);
        if(vk == VK_ESCAPE)
        {
            EndDialog(hDlg, IDCANCEL);
            return TRUE;
        }
        if(vk == VK_CONTROL || vk == VK_LCONTROL || vk == VK_RCONTROL ||
           vk == VK_SHIFT || vk == VK_LSHIFT || vk == VK_RSHIFT ||
           vk == VK_MENU || vk == VK_LMENU || vk == VK_RMENU ||
           vk == VK_LWIN || vk == VK_RWIN)
        {
            return TRUE;
        }

        BYTE mods = 0;
        if(GetKeyState(VK_CONTROL) & 0x8000) mods |= MOD_CONTROL;
        if(GetKeyState(VK_MENU) & 0x8000) mods |= MOD_ALT;
        if(GetKeyState(VK_SHIFT) & 0x8000) mods |= MOD_SHIFT;

        if(data)
        {
            data->hotkeyWord = MAKEWORD(static_cast<BYTE>(vk), mods);
        }
        EndDialog(hDlg, IDOK);
        return TRUE;
    }
    case WM_COMMAND:
        if(LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, IDCANCEL);
            return TRUE;
        }
        break;
    case WM_CLOSE:
        EndDialog(hDlg, IDCANCEL);
        return TRUE;
    }
    return FALSE;
}

bool ProfileSwitcher::ConfigureHotkey(HWND parentWnd, HINSTANCE instance, bool isNext, UINT& currentHotkey)
{
    #pragma pack(push, 1)
    struct DlgTemplateBuf
    {
        DLGTEMPLATE dlg;
        WORD menu;
        WORD windowClass;
        wchar_t title[48];
        WORD pointSize;
        wchar_t fontName[16];
        DLGITEMTEMPLATE item;
        WORD itemClass;
        wchar_t itemText[128];
        WORD creationData;
    };
    #pragma pack(pop)

    DlgTemplateBuf buf {};
    buf.dlg.style = DS_MODALFRAME | DS_CENTER | WS_POPUP | WS_CAPTION | WS_SYSMENU | DS_SETFONT;
    buf.dlg.dwExtendedStyle = 0;
    buf.dlg.cdit = 1;
    buf.dlg.x = 0;
    buf.dlg.y = 0;
    buf.dlg.cx = 220;
    buf.dlg.cy = 70;
    wcscpy_s(buf.title, isNext ? L"Next Profile Hotkey" : L"Previous Profile Hotkey");
    buf.pointSize = 9;
    wcscpy_s(buf.fontName, L"Segoe UI");

    buf.item.style = WS_CHILD | WS_VISIBLE | SS_CENTER;
    buf.item.dwExtendedStyle = 0;
    buf.item.x = 10;
    buf.item.y = 14;
    buf.item.cx = 200;
    buf.item.cy = 40;
    buf.item.id = 1001;
    buf.itemClass = 0x0082;
    buf.itemText[0] = L'\0';
    buf.creationData = 0;

    HotkeyCaptureData data {isNext ? L"Next Profile Hotkey" : L"Previous Profile Hotkey", currentHotkey};
    INT_PTR res = DialogBoxIndirectParamW(instance, &buf.dlg, parentWnd, HotkeyCaptureDlgProc, reinterpret_cast<LPARAM>(&data));
    if(res == IDOK && data.hotkeyWord != 0)
    {
        currentHotkey = data.hotkeyWord;
        return true;
    }
    return false;
}

LRESULT CALLBACK ProfileSwitcher::OverlayWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    ProfileSwitcher* self = reinterpret_cast<ProfileSwitcher*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
    if(msg == WM_NCCREATE)
    {
        auto cs = reinterpret_cast<LPCREATESTRUCTW>(lParam);
        self = static_cast<ProfileSwitcher*>(cs->lpCreateParams);
        SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }

    switch(msg)
    {
    case WM_PAINT:
        if(self)
        {
            self->OnPaint(hWnd);
            return 0;
        }
        break;
    case WM_NCHITTEST:
        return HTTRANSPARENT;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}