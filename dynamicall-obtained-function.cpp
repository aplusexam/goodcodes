#include <windows.h>
#include <iostream>

int main() {
    // 1. 尝试获取已加载的 user32.dll 句柄
    HMODULE hUser32 = GetModuleHandle(L"user32.dll");

    if (hUser32 == NULL) {
        std::cout << "user32.dll is not loaded yet. Trying to load it..." << std::endl;
        // 如果没加载，退而求其次使用 LoadLibrary
        hUser32 = LoadLibrary(L"user32.dll");
    }

    if (hUser32 != NULL) {
        // 2. 获取 MessageBoxW 函数的地址
        typedef int (WINAPI* MSGBOXW)(HWND, LPCWSTR, LPCWSTR, UINT);
        MSGBOXW pMessageBoxW = (MSGBOXW)GetProcAddress(hUser32, "MessageBoxW");

        if (pMessageBoxW != NULL) {
            // 3. 动态调用
            pMessageBoxW(NULL, L"Hello from dynamically obtained function!", L"Test", MB_OK);
        }

        // 注意：如果这里是通过 LoadLibrary 加载的，需要 FreeLibrary
        // 如果是 GetModuleHandle 获取的，不要 FreeLibrary！
        // 为了简单演示，假设我们没有使用 LoadLibrary，不调用 FreeLibrary。
    }

    return 0;
}