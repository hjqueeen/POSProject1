#include "framework.h"
#include "POSProject1.h"
#include <map>
#include <vector>
#include <string>
#include <sstream>

#define MAX_LOADSTRING 100
#define IDC_BARCODE_EDIT 101
#define IDC_ADD_BUTTON 102
#define IDC_LISTVIEW 103
#define IDC_TOTAL_LABEL 104

HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];

std::map<std::wstring, std::pair<std::wstring, double>> database = {
    {L"123456", {L"cola", 1.5}},
    {L"789012", {L"cider", 1.4}},
    {L"345678", {L"cookie", 2}}
};

std::vector<std::pair<std::wstring, double>> cart;
double total = 0;

ATOM MyRegisterClass(HINSTANCE hInstance);
BOOL InitInstance(HINSTANCE, int);
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nCmdShow) {
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_POSPROJECT1, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);
    if (!InitInstance(hInstance, nCmdShow)) return FALSE;

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}

ATOM MyRegisterClass(HINSTANCE hInstance) {
    WNDCLASSEXW wcex = { sizeof(WNDCLASSEX), CS_HREDRAW | CS_VREDRAW, WndProc, 0, 0, hInstance,
        LoadIcon(hInstance, MAKEINTRESOURCE(IDI_POSPROJECT1)), LoadCursor(nullptr, IDC_ARROW),
        (HBRUSH)(COLOR_WINDOW + 1), MAKEINTRESOURCEW(IDC_POSPROJECT1), szWindowClass,
        LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL)) };
    return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow) {
    hInst = hInstance;
    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, 600, 400, nullptr, nullptr, hInstance, nullptr);
    if (!hWnd) return FALSE;
    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);
    return TRUE;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    static HWND hEdit, hButton, hTotal;
    switch (message) {
    case WM_CREATE:
        hEdit = CreateWindow(L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_BORDER,
            20, 20, 200, 25, hWnd, (HMENU)IDC_BARCODE_EDIT, hInst, nullptr);
        hButton = CreateWindow(L"BUTTON", L"ADD Product", WS_CHILD | WS_VISIBLE,
            230, 20, 100, 25, hWnd, (HMENU)IDC_ADD_BUTTON, hInst, nullptr);
        hTotal = CreateWindow(L"STATIC", L"Total: 0euro", WS_CHILD | WS_VISIBLE,
            20, 60, 200, 25, hWnd, (HMENU)IDC_TOTAL_LABEL, hInst, nullptr);
        break;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDC_ADD_BUTTON) {
            wchar_t barcode[128];
            GetWindowText(hEdit, barcode, 128);
            std::wstring code(barcode);
            if (database.count(code)) {
                auto item = database[code];
                cart.push_back(item);
                total += item.second;
                std::wstringstream ss;
                ss << L"total: " << total << L"euro";
                SetWindowText(hTotal, ss.str().c_str());
            }
            else {
                MessageBox(hWnd, L"No product", L"Error", MB_OK);
            }
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}