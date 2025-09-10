#pragma once
#include <windows.h>
#include <commdlg.h>
#include <string>

class AppWindow {

private:
    HINSTANCE hInst;
    HWND hWnd;
    WCHAR szTitle[100];
    WCHAR szWindowClass[100];
    std::wstring fileContent;

    static LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
    LRESULT CALLBACK InstanceWndProc(HWND, UINT, WPARAM, LPARAM);

    ATOM RegisterClass();

public:
    AppWindow(HINSTANCE hInstance);
    bool Init(int nCmdShow);
    int Run();
    void LoadFile(const wchar_t* path);

};
