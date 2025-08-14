#include <stdio.h>
#include <stdlib.h>

#define UNICODE
#define WIN32_LEAN_AND_MEAN
#define _UNICODE

#include <DbgEng.h>
#include <Windows.h>
#include <tchar.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

struct DebugOutputCallbacks : IDebugOutputCallbacksWide {
    STDMETHODIMP QueryInterface(REFIID, void**) override { return S_OK; }
    STDMETHODIMP_(ULONG) AddRef() override { return 0; }
    STDMETHODIMP_(ULONG) Release() override { return 0; }

    STDMETHODIMP Output(ULONG, PCWSTR text) override {
        wprintf(L"%s", text);
        return S_OK;
    }
};

int wmain(int argc, wchar_t** argv) {
    if (argc < 2) {
        wprintf(L"%s <Exe>\n", argv[0]);
        return EXIT_FAILURE;
    }

    ComPtr<IDebugClient5> debugClient;
    if (FAILED(DebugCreate(IID_PPV_ARGS(&debugClient)))) {
        wprintf(L"Failed to create debug client\n");
        return EXIT_FAILURE;
    }

    DebugOutputCallbacks outputCallbacks;
    debugClient->SetOutputCallbacksWide(&outputCallbacks);
    debugClient->SetOutputMask(DEBUG_OUTPUT_DEBUGGEE);
    if (FAILED(debugClient->CreateProcessAndAttachWide(0, argv[1], DEBUG_ONLY_THIS_PROCESS, 0,
            DEBUG_ATTACH_INVASIVE_NO_INITIAL_BREAK))) {
        wprintf(L"Failed to create process\n");
        return EXIT_FAILURE;
    }

    ComPtr<IDebugControl> debugControl;
    if (SUCCEEDED(debugClient.As(&debugControl))) {
        for (;;) {
            debugControl->WaitForEvent(0, INFINITE);

            ULONG status = 0;
            if (FAILED(debugControl->GetExecutionStatus(&status)))
                break;
            if (status == DEBUG_STATUS_NO_DEBUGGEE || status == DEBUG_STATUS_BREAK)
                break;
        }
    }
}
