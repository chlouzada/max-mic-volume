#include <windows.h>
#include <initguid.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <stdio.h>

int main() {
    HRESULT hr;
    IMMDeviceEnumerator *pEnumerator = NULL;
    IMMDevice *pDevice = NULL;
    IAudioEndpointVolume *pAudioEndpointVolume = NULL;

    hr = CoInitialize(NULL);
    if (FAILED(hr)) {
        printf("CoInitialize failed\n");
        return 1;
    }

    hr = CoCreateInstance(&CLSID_MMDeviceEnumerator, NULL, CLSCTX_ALL, &IID_IMMDeviceEnumerator, (void**)&pEnumerator);
    if (FAILED(hr)) {
        printf("CoCreateInstance failed\n");
        CoUninitialize();
        return 1;
    }

    hr = pEnumerator->lpVtbl->GetDefaultAudioEndpoint(pEnumerator, eCapture, eConsole, &pDevice);
    if (FAILED(hr)) {
        printf("GetDefaultAudioEndpoint failed\n");
        pEnumerator->lpVtbl->Release(pEnumerator);
        CoUninitialize();
        return 1;
    }

    hr = pDevice->lpVtbl->Activate(pDevice, &IID_IAudioEndpointVolume, CLSCTX_ALL, NULL, (void**)&pAudioEndpointVolume);
    if (FAILED(hr)) {
        printf("Activate failed\n");
        pDevice->lpVtbl->Release(pDevice);
        pEnumerator->lpVtbl->Release(pEnumerator);
        CoUninitialize();
        return 1;
    }

    printf("Setting microphone volume to max indefinitely. Press Ctrl+C to stop.\n");

    while (1) {
        pAudioEndpointVolume->lpVtbl->SetMasterVolumeLevelScalar(pAudioEndpointVolume, 1.0f, NULL);
        pAudioEndpointVolume->lpVtbl->SetMute(pAudioEndpointVolume, FALSE, NULL);
        Sleep(100); 
    }

    pAudioEndpointVolume->lpVtbl->Release(pAudioEndpointVolume);
    pDevice->lpVtbl->Release(pDevice);
    pEnumerator->lpVtbl->Release(pEnumerator);
    CoUninitialize();

    return 0;
}
