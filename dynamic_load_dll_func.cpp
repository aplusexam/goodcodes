#include <windows.h>
#include <stdio.h>

int main() {
    // 1. Get the base address of the DLL (e.g., "user32.dll")
    // LoadLibrary returns the base address (HINSTANCE/HMODULE) if the DLL is already loaded.
    HMODULE dllBase = LoadLibraryA("user32.dll"); 
    if (dllBase == NULL) {
        printf("LoadLibrary failed\\n");
        return 1;
    }
    printf("DLL Base Address: 0x%p\\n", (void*)dllBase);

    // 2. Define a function pointer type for the target function
    // Example: MessageBoxA function prototype is: int MessageBoxA(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType);
    typedef int (__stdcall* MessageBoxFuncType)(HWND, LPCSTR, LPCSTR, UINT);

    // 3. Obtain the function's address using GetProcAddress (the standard, reliable method)
    MessageBoxFuncType messageBoxAddr = (MessageBoxFuncType)GetProcAddress(dllBase, "MessageBoxA");
    if (messageBoxAddr == NULL) {
        printf("GetProcAddress failed\\n");
        FreeLibrary(dllBase);
        return 1;
    }
    printf("MessageBoxA Address: 0x%p\\n", (void*)messageBoxAddr);

    // -- The "manual calculation" part (usually for advanced scenarios) --
    // You could simulate the result of GetProcAddress if you knew the RVA beforehand:
    // This RVA (0x54C3A for example) is illustrative and will likely be incorrect for your system/OS version.
    // int functionRVA = 0x54C3A; 
    // MessageBoxFuncType manualAddr = (MessageBoxFuncType)((DWORD_PTR)dllBase + functionRVA);
    // printf("Manual Address: 0x%p\\n", (void*)manualAddr);


    // 4. Call the function using the function pointer
    printf("Calling the function...\\n");
    // Parameters for MessageBoxA: HWND parent=NULL, LPCSTR text, LPCSTR caption, UINT type=MB_OK
    int result = messageBoxAddr(NULL, "Hello, from function pointer!", "Dynamic Call", MB_OK);

    printf("Function call complete. Result: %d\\n", result);

    // Unload the DLL when done (optional if process is exiting)
    FreeLibrary(dllBase);

    return 0;
}