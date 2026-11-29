#include <windows.h>
#include <stdio.h>

// 定义 MessageBox 函数指针类型
typedef int (WINAPI *MESSAGEBOX)(HWND, LPCSTR, LPCSTR, UINT);

int main() {
    HMODULE hUser32 = NULL;
    MESSAGEBOX pMessageBox = NULL;
    
    // 1. 使用LoadLibrary，加载user32.dll
    hUser32 = LoadLibrary("user32.dll");
    if (hUser32 == NULL) {
        printf("Failed to load user32.dll. Error code: %lu\n", GetLastError());
        return 1;
    }
    
    printf("user32.dll loaded successfully at address: %p\n", hUser32);
    
    // 2. GetProcAddress，获取MessageBoxA函数地址
    pMessageBox = (MESSAGEBOX)GetProcAddress(hUser32, "MessageBoxA");
    if (pMessageBox == NULL) {
        printf("Failed to get MessageBoxA address. Error code: %lu\n", GetLastError());
        FreeLibrary(hUser32);
        return 1;
    }
    
    printf("MessageBoxA function address: %p\n", pMessageBox);
    
    // 3. 调用 MessageBox 函数
    int result = pMessageBox(
        NULL,                       // 父窗口句柄
        "Hello from LoadLibrary!",  // 消息内容
        "LoadLibrary Demo",         // 标题
        MB_OK | MB_ICONINFORMATION  // 按钮和图标
    );
    
    printf("MessageBox returned: %d\n", result);
    
    // 4. 卸载 DLL
    FreeLibrary(hUser32);
    printf("user32.dll unloaded.\n");
    
    return 0;
}