#include "Interface.h"
#include "resource.h"  // si usas iconos, menús, etc.
#include <cstdio>

AppWindow::AppWindow(HINSTANCE hInstance) : hInst(hInstance), hWnd(nullptr) {
    LoadStringW(hInst, IDS_APP_TITLE, szTitle, 100);
    LoadStringW(hInst, IDC_LANGUAGENATURALTOCTRANSLATOR, szWindowClass, 100);
}

ATOM AppWindow::RegisterClass() {
    WNDCLASSEXW wcex{};
    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = AppWindow::WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = sizeof(AppWindow*);
    wcex.hInstance = hInst;
    wcex.hIcon = LoadIcon(hInst, MAKEINTRESOURCE(IDI_LANGUAGENATURALTOCTRANSLATOR));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_LANGUAGENATURALTOCTRANSLATOR);
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIcon(hInst, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

bool AppWindow::Init(int nCmdShow) {
    RegisterClass();

    hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInst, this);

    if (!hWnd)
        return false;

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);
    return true;
}

int AppWindow::Run() {
    MSG msg{};
    HACCEL hAccelTable = LoadAccelerators(hInst, MAKEINTRESOURCE(IDC_LANGUAGENATURALTOCTRANSLATOR));

    while (GetMessage(&msg, nullptr, 0, 0)) {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    return (int)msg.wParam;
}

void AppWindow::LoadFile(const wchar_t* path) {
    fileContent.clear();

    FILE* f = nullptr;
    if (_wfopen_s(&f, path, L"r, ccs=UNICODE") == 0 && f) {
        wchar_t buffer[256];
        while (fgetws(buffer, 256, f)) {
            fileContent += buffer;
        }
        fclose(f);
    }
    else {
        MessageBox(hWnd, L"No se pudo abrir el archivo", L"Error", MB_OK | MB_ICONERROR);
    }
}

LRESULT CALLBACK AppWindow::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    AppWindow* pThis;

    if (message == WM_NCCREATE) {
        CREATESTRUCT* cs = (CREATESTRUCT*)lParam;
        pThis = (AppWindow*)cs->lpCreateParams;
        SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)pThis);
        pThis->hWnd = hWnd;
    }
    else {
        pThis = (AppWindow*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
    }

    if (pThis) {
        return pThis->InstanceWndProc(hWnd, message, wParam, lParam);
    }

    return DefWindowProc(hWnd, message, wParam, lParam);
}

LRESULT CALLBACK AppWindow::InstanceWndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:
        CreateWindowW(L"BUTTON", L"Mi Botón",
            WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
            50, 50, 100, 30, hWnd, (HMENU)1, hInst, nullptr);

        CreateWindowW(L"BUTTON", L"Abrir archivo",
            WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
            50, 100, 120, 30, hWnd, (HMENU)2, hInst, nullptr);
        break;

    case WM_COMMAND: {
        int wmId = LOWORD(wParam);
        switch (wmId) {
        case 1:
            MessageBox(hWnd, L"¡Botón presionado!", L"Info", MB_OK);
            break;
        case 2: {
            OPENFILENAME ofn;
            wchar_t szFile[MAX_PATH];
            ZeroMemory(&ofn, sizeof(ofn));
            ZeroMemory(szFile, sizeof(szFile));
            ofn.lStructSize = sizeof(ofn);
            ofn.hwndOwner = hWnd;
            ofn.lpstrFile = szFile;
            ofn.nMaxFile = MAX_PATH;
            ofn.lpstrFilter = L"Archivos de texto\0*.txt\0Todos\0*.*\0";
            ofn.nFilterIndex = 1;
            ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

            if (GetOpenFileName(&ofn)) {
                LoadFile(szFile);
                MessageBox(hWnd, fileContent.c_str(), L"Contenido del archivo", MB_OK);
            }
            break;
        }
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
        break;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        EndPaint(hWnd, &ps);
    } break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}
