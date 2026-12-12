#pragma once

#include <windows.h>
#include <gdiplus.h>
#include <string>
#include <vector>
#include <functional>

#define ID_GLOBALHOTKEYS_PROFILE_NEXT 49901
#define ID_GLOBALHOTKEYS_PROFILE_PREV 49902

struct NumberedProfileEntry
{
    int indexNumber;
    std::wstring fullPath;
    std::wstring displayName;
};

class ProfileSwitcher
{
public:
    using LoadProfileCallback = std::function<bool(const std::wstring&)>;

    ProfileSwitcher();
    ~ProfileSwitcher();

    void Initialize(HWND ownerWindow, HINSTANCE instance, LoadProfileCallback loadCallback);
    void Shutdown();

    void ScanProfiles();
    bool SwitchNext();
    bool SwitchPrevious();

    void OnPaint(HWND hWnd);
    void OnTimer(UINT_PTR timerId);
    void OnResize(HWND hWnd);

    bool ConfigureHotkey(HWND parentWnd, HINSTANCE instance, bool isNext, UINT& currentHotkey);
    static std::wstring FormatHotkeyLabel(UINT hotkeyWord);

private:
    struct DisplaySlotSnapshot
    {
        std::wstring aboveText;
        std::wstring centerText;
        std::wstring belowText;
    };

    HWND m_ownerWindow {nullptr};
    HWND m_overlayWindow {nullptr};
    HINSTANCE m_instance {nullptr};
    LoadProfileCallback m_loadCallback;

    std::vector<NumberedProfileEntry> m_profiles;
    int m_currentProfilePos {-1};

    ULONGLONG m_animStartTick {0};
    ULONGLONG m_lastFrameTick {0};
    bool m_active {false};
    bool m_transitioning {false};
    int m_transitionDir {0};
    float m_transitionProgress {1.0f};

    DisplaySlotSnapshot m_prevSnapshot;
    DisplaySlotSnapshot m_currSnapshot;

    ULONG_PTR m_gdiplusToken {0};
    bool m_gdiplusReady {false};

    static const UINT_PTR TIMER_ANIM = 9001;
    static const ULONGLONG TOTAL_DURATION_MS = 3000;
    static const ULONGLONG FADE_DURATION_MS = 350;
    static const ULONGLONG TRANSITION_DURATION_MS = 220;

    static std::wstring GetExecutableDirectory();
    static bool ParseLeadingNumber(const std::wstring& stem, int& outNumber);
    static std::wstring FitTextToWidth(Gdiplus::Graphics& g, const std::wstring& text, Gdiplus::Font& font, float maxWidth);
    static void FillRoundedRect(Gdiplus::Graphics& g, const Gdiplus::RectF& rect, float radius, const Gdiplus::Brush& brush);

    void BuildSnapshot(int centerPos, DisplaySlotSnapshot& outSnap) const;
    int FindClosestIndex(int targetNum, int direction, int excludePos) const;
    void StartOverlayAnimation(int direction);
    void UpdateOverlayBounds();
    void RenderFrame(HDC targetDc, int width, int height);

    static LRESULT CALLBACK OverlayWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
    static INT_PTR CALLBACK HotkeyCaptureDlgProc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam);
};