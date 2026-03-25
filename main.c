#include <windows.h>
#include <initguid.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <stdio.h>

int main() {
    HRESULT hr;
    IMMDeviceEnumerator *pEnumerator = NULL;
    IMMDeviceCollection *pCollection = NULL;
    IMMDevice *pDevice = NULL;
    IAudioEndpointVolume *pAudioEndpointVolume = NULL;
    UINT count;

    hr = CoInitialize(NULL);
    if (FAILED(hr)) {
        return 1;
    }

    hr = CoCreateInstance(&CLSID_MMDeviceEnumerator, NULL, CLSCTX_ALL, &IID_IMMDeviceEnumerator, (void**)&pEnumerator);
    if (FAILED(hr)) {
        CoUninitialize();
        return 1;
    }


    while (1) {
        hr = pEnumerator->lpVtbl->EnumAudioEndpoints(pEnumerator, eCapture, DEVICE_STATE_ACTIVE, &pCollection);
        if (SUCCEEDED(hr)) {
            hr = pCollection->lpVtbl->GetCount(pCollection, &count);
            if (SUCCEEDED(hr)) {
                for (UINT i = 0; i < count; i++) {
                    hr = pCollection->lpVtbl->Item(pCollection, i, &pDevice);
                    if (SUCCEEDED(hr)) {
                        hr = pDevice->lpVtbl->Activate(pDevice, &IID_IAudioEndpointVolume, CLSCTX_ALL, NULL, (void**)&pAudioEndpointVolume);
                        if (SUCCEEDED(hr)) {
                            pAudioEndpointVolume->lpVtbl->SetMasterVolumeLevelScalar(pAudioEndpointVolume, 1.0f, NULL);
                            pAudioEndpointVolume->lpVtbl->SetMute(pAudioEndpointVolume, FALSE, NULL);
                            pAudioEndpointVolume->lpVtbl->Release(pAudioEndpointVolume);
                        }
                        pDevice->lpVtbl->Release(pDevice);
                    }
                }
            }
            pCollection->lpVtbl->Release(pCollection);
        }
        Sleep(10); 
    }

    pEnumerator->lpVtbl->Release(pEnumerator);
    CoUninitialize();

    return 0;
}
