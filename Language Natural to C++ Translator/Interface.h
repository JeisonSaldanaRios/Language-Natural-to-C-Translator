#pragma once
#include <windows.h>
#include <commdlg.h>
#include <string>

#include "LogicMenu.h"
#include <fstream>
#include <sstream>

#include <iostream>

#include <locale>
#include <codecvt>

using namespace std;
class Interface {

private:
    HINSTANCE hInst;
    HWND hWnd;
    WCHAR szTitle[100];
    WCHAR szWindowClass[100];
    wstring fileContent;
    wstring fileResults;
    bool fileOpened;

    static LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
    LRESULT CALLBACK InstanceWndProc(HWND, UINT, WPARAM, LPARAM);

    ATOM RegisterClass();

public:
    Interface(HINSTANCE hInstance);
    bool Init(int nCmdShow);
    int Run();
    void LoadFile(const wchar_t* path);

    void generateFileCPP(const std::wstring& nombreArchivo, std::wstring& contenido);

};
