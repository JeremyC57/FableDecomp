// CSalOpenAL::Create(const _CRESOURCEDESC* resource, const CPLATFORMDESC* desc) -- slot 1 of 0x012B8C18: only for the default device; loads OpenAL when it is not loaded yet, sets the start parameters, opens the device's mixer and counts one reference
// Leaf: ?Create@CSalOpenAL@@UAEHPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C56A40.
// Name: GameCODA SDK 2.10 CODAApi.lib SalOpenAL.obj ??_7CSalOpenAL@@6B@ slot 1.
// Shape: LoadDLL is the body of 0x00C565F0, expanded at this one call. The two -9 exits share one block only in the nested form.
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE   // CPLATFORMDESC of engine/CodaPlatformDesc.h
#define FABLE_RETAIL_CSALOPENAL_LOAD_DLL
#define FABLE_RETAIL_CSALOPENAL_DEVICE_API
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#include "engine/CSalOpenAL.h"
#include "engine/CodaPlatformDesc.h"
#include <string.h>
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentDirectoryA(unsigned long length, char* buffer);   // IAT 0x0143FD78
extern "C" __declspec(dllimport) unsigned int __stdcall GetSystemDirectoryA(char* buffer, unsigned int size);       // IAT 0x0143FEBC
struct WIN32_FIND_DATAA {                               // winbase.h, 0x140 bytes
    unsigned long dwFileAttributes;
    unsigned long ftCreationTime[2];
    unsigned long ftLastAccessTime[2];
    unsigned long ftLastWriteTime[2];
    unsigned long nFileSizeHigh;
    unsigned long nFileSizeLow;
    unsigned long dwReserved0;
    unsigned long dwReserved1;
    char          cFileName[260];
    char          cAlternateFileName[14];
};
extern "C" __declspec(dllimport) void* __stdcall FindFirstFileA(const char* name, WIN32_FIND_DATAA* data);          // IAT 0x0143FEB8
extern "C" __declspec(dllimport) int __stdcall FindClose(void* find);                                               // IAT 0x0143FEB4
#define INVALID_HANDLE_VALUE ((void*)-1)
#define MAX_PATH 260
#define STRSAFE_MAX_CCH 2147483647
extern "C" long __stdcall StringCatWorkerA(char* pszDest, unsigned int cchDest, const char* pszSrc);               // 0x00C56090
__inline long StringCchCatA(char* pszDest, unsigned int cchDest, const char* pszSrc)   // strsafe.h
{
    long hr;
    if (cchDest > STRSAFE_MAX_CCH)
        hr = 0x80070057L;
    else
        hr = StringCatWorkerA(pszDest, cchDest, pszSrc);
    return hr;
}
extern "C" const GUID GUID_NULL;                    // 0x012C0694 (uuid.lib)

inline bool CSalOpenAL::LoadDLL(bool force)
{
    char path[MAX_PATH + 1];
    char deviceName[MAX_PATH];
    WIN32_FIND_DATAA findData;
    if (m_bTriedToLoad && !force)
        return false;
    m_bTriedToLoad = true;
    if (GetCurrentDirectoryA(MAX_PATH + 1, path)) {
        StringCchCatA(path, MAX_PATH, "/OpenAL32.dll");
        m_hModule = LoadLibraryA(path);
        if (!m_hModule && GetCurrentDirectoryA(MAX_PATH + 1, path)) {
            StringCchCatA(path, MAX_PATH, "/wrap_oal.dll");
            m_hModule = LoadLibraryA(path);
        }
        if (m_hModule) {
            if (CheckDLL() && OpenDevice("DirectSound3D")) {
                if (CreateAndMakeContext()) {
                    if (IsCreativeHW())
                        return true;
                    DestroyContext();
                }
                CloseDevice();
            }
            FreeLibrary(m_hModule);
            m_hModule = 0;
        }
        ClearFunctionPointers();
    }
    if (GetSystemDirectoryA(path, MAX_PATH + 1)) {
        StringCchCatA(path, MAX_PATH, "/OpenAL32.dll");
        void* find = FindFirstFileA(path, &findData);
        if (find != INVALID_HANDLE_VALUE) {
            FindClose(find);
            m_hModule = LoadLibraryA(path);
            if (m_hModule) {
                if (CheckDLL() && OpenDevice(0)) {
                    bool found = FindDefaultAudioDevice(deviceName);
                    CloseDevice();
                    if (found && OpenDevice(deviceName)) {
                        if (CreateAndMakeContext()) {
                            if (IsCreativeHW())
                                return true;
                            DestroyContext();
                        }
                        CloseDevice();
                    }
                }
                FreeLibrary(m_hModule);
                m_hModule = 0;
            }
        }
    }
    return false;
}

int CSalOpenAL::Create(const _CRESOURCEDESC* resource, const CPLATFORMDESC* desc)
{
    if (!desc->pGuid || memcmp(desc->pGuid, &GUID_NULL, sizeof(GUID)) == 0) {
        if (!m_hModule)
            LoadDLL(false);
        if (m_hModule) {
            InitializeParameters();
            SetHeadroom(1);
            m_ffUpdate = 0;
            if (m_strDevice && m_SysMixer.Create(m_strDevice))
                m_SysMixer.SetWaveOutVolume(1.0f);
            ++g_OpenAL.m_nRefCount;   // through the global, as in the buffer's Create 0x00C4DC40
            return 0;
        }
    }
    return -9;
}
