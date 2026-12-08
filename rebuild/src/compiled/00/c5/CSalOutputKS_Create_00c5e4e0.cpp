// CSalOutputKS::Create(const GUID* pGuid, HWND hWnd, bool bMultithreaded) -- open the kernel-streaming filter of a DirectSound render device (the first one for a null GUID): find its PnP interface path through dsound.dll's private DirectSoundDevice property set, then open that path
// Leaf: ?Create@CSalOutputKS@@UAE_NPBU_GUID@@PAUHWND__@@_N@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5E4E0, 332 bytes, `ret 0Ch`; /GS frame 0x12C (cookie 0x0139C8A8, __security_check_cookie 0x00BFE9F9).
// Source: GameCODA 2.10 CODAApi.lib Release/SalOutputKS.obj ?Create@CSalOutputKS@@... -- the same instructions without /GS (registers,
//   order, frame slots); CODAApiDbg.lib's CodeView gives the locals (dwLen, result, pfnGetClassObject, hDsoundLibrary, dsed,
//   pKsPropertySet, pIClassFactory, desc), the context type DeviceDescription {GUID DeviceId; char Interface[260]} (276 bytes), the
//   static callback ?dsEnumDevices@@YGHPAU_DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA@@PAX@Z (retail 0x00C5E220), the null-GUID
//   default __GUID_00000000_0000_0000_0000_000000000000 (__uuidof(0); retail 0x012B8FF4) and the CSalFile::Create call; its salTrace
//   lines compile out of the release build.
// Header opt-in (touches A-area header engine/CSalOutputKS.h): new add-only FABLE_RETAIL_CSALFILE_CREATE -- the SDK's inline
//   CSalFile::Create / IsOpen and the CreateFileA import. Name note: the SDK binds 0x012B8FF4 as __uuidof(0)'s
//   __GUID_00000000_0000_0000_0000_000000000000; the landed 0x00C5DB40 binds it as ?g_anyDeviceGuid@@3U_GUID@@B (NAME_FIXES.tsv).
// Grade: RELOCATION_MATCH (b1208 run 19, first grade)
#define FABLE_RETAIL_CSALFILE_CREATE
#include "engine/CSalOutputKS.h"

extern "C" const GUID CLSID_DirectSoundPrivate;         // 0x012BEEC0
extern "C" const GUID IID_IClassFactory;                // 0x012C06A4
extern "C" const GUID IID_IKsPropertySet;               // 0x012A9714
extern "C" const GUID DSPROPSETID_DirectSoundDevice;    // 0x012BEEB0

struct IUnknown {
    virtual long __stdcall QueryInterface(const GUID& riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};
struct IClassFactory : public IUnknown {
    virtual long __stdcall CreateInstance(IUnknown* pUnkOuter, const GUID& riid, void** ppvObject) = 0;
    virtual long __stdcall LockServer(BOOL fLock) = 0;
};
struct IKsPropertySet : public IUnknown {
    virtual long __stdcall Get(const GUID& rguidPropSet, unsigned long ulId, void* pInstanceData, unsigned long ulInstanceLength,
                               void* pPropertyData, unsigned long ulDataLength, unsigned long* pulBytesReturned) = 0;
    virtual long __stdcall Set(const GUID& rguidPropSet, unsigned long ulId, void* pInstanceData, unsigned long ulInstanceLength,
                               void* pPropertyData, unsigned long ulDataLength) = 0;
    virtual long __stdcall QuerySupport(const GUID& rguidPropSet, unsigned long ulId, unsigned long* pulTypeSupport) = 0;
};
typedef long (__stdcall* LPFNGETCLASSOBJECT)(const GUID& rclsid, const GUID& riid, void** ppv);

enum { DSPROPERTY_DIRECTSOUNDDEVICE_ENUMERATE_A = 7 };
struct _DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA;
typedef BOOL (__stdcall* LPFNDIRECTSOUNDDEVICEENUMERATECALLBACKA)(_DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA*, void*);
typedef struct _DSPROPERTY_DIRECTSOUNDDEVICE_ENUMERATE_A_DATA {
    LPFNDIRECTSOUNDDEVICEENUMERATECALLBACKA Callback;
    void*                                   Context;
} DSPROPERTY_DIRECTSOUNDDEVICE_ENUMERATE_A_DATA;

struct DeviceDescription {
    GUID DeviceId;                                      // +0x00
    char Interface[260];                                // +0x10
};
BOOL __stdcall dsEnumDevices(_DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA* pDsdd, void* lpContext);   // 0x00C5E220 (static in the SDK TU)

bool CSalOutputKS::Create(const GUID* pGuid, HWND hWnd, bool bMultithreaded)
{
    HMODULE hDsoundLibrary = LoadLibraryA("dsound.dll");
    if (!hDsoundLibrary)
        return false;
    LPFNGETCLASSOBJECT pfnGetClassObject = (LPFNGETCLASSOBJECT)GetProcAddress(hDsoundLibrary, "DllGetClassObject");
    if (!pfnGetClassObject) {
        FreeLibrary(hDsoundLibrary);
        return false;
    }
    IClassFactory* pIClassFactory;
    pfnGetClassObject(CLSID_DirectSoundPrivate, IID_IClassFactory, (void**)&pIClassFactory);
    IKsPropertySet* pKsPropertySet;
    long result = pIClassFactory->CreateInstance(0, IID_IKsPropertySet, (void**)&pKsPropertySet);
    if (result != 0) {
        pIClassFactory->Release();
        FreeLibrary(hDsoundLibrary);
        return false;
    }
    if (!pGuid)
        pGuid = &__uuidof(0);
    DeviceDescription desc;
    desc.DeviceId = *pGuid;
    DSPROPERTY_DIRECTSOUNDDEVICE_ENUMERATE_A_DATA dsed;
    dsed.Callback = dsEnumDevices;
    dsed.Context = &desc;
    unsigned long dwLen;
    result = pKsPropertySet->Get(DSPROPSETID_DirectSoundDevice, DSPROPERTY_DIRECTSOUNDDEVICE_ENUMERATE_A, 0, 0, &dsed, sizeof(dsed), &dwLen);
    pKsPropertySet->Release();
    pIClassFactory->Release();
    FreeLibrary(hDsoundLibrary);
    if (result != 0)
        return false;
    if (!m_filter.Create(desc.Interface, 0xc0000000, 0, 0, 3, 0x40000080, 0))
        return false;
    return true;
}