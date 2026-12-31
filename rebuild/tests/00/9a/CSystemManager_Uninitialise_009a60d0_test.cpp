// Behaviour test for 0x009A60D0 CSystemManager::Uninitialise(): let the managers go in order, clear the registry, close the window, count down, linked with the row object.
#include <cstdio>
#include <cstring>
// DestroyWindow and every callee of the row are stubs that write their number into a list.
static int g_n = 0, g_step[40]; static void* g_arg[40];
static void Step(int what, void* arg) { if (g_n < 40) { g_step[g_n] = what; g_arg[g_n] = arg; } ++g_n; }
extern "C" int __stdcall DestroyWindow(void* window) { Step(1, window); return 1; }
// DeleteCriticalSection is the one of the system: it leaves the section with lock count -1 and no owner.
struct _RTL_CRITICAL_SECTION { void* DebugInfo; long LockCount; long RecursionCount; void* OwningThread; void* LockSemaphore; unsigned long SpinCount; };
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* cs);
static _RTL_CRITICAL_SECTION* Section(); static bool Deleted() { return Section()->OwningThread == 0 && Section()->RecursionCount == 0; }
class CDebugManager; class CInputManager; class CGraphicBankManager; class CFontManager; class CASoundManager; class CDriveManager; class CProfileManager; class CMeshBankManager;
class CDisplayManager; class CBankFileAsyncData; class CDeviceResetCallback;
class CCPPointerInfo { public: unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
template <class T> class CCountedPointer { public: T* Data; CCPPointerInfo* Info; static void __fastcall DeleteData(void* data); };
template <class T> void __fastcall CCountedPointer<T>::DeleteData(void* data) { Step(99, data); }
template class CCountedPointer<CDebugManager>; template class CCountedPointer<CInputManager>; template class CCountedPointer<CGraphicBankManager>;
template class CCountedPointer<CFontManager>; template class CCountedPointer<CDriveManager>; template class CCountedPointer<CProfileManager>;
template class CCountedPointer<CASoundManager>; template class CCountedPointer<CMeshBankManager>; template class CCountedPointer<CDisplayManager>; template class CCountedPointer<CBankFileAsyncData>;
template <class T> class CTBaseSingletonNoDefaultAlloc {
    static CCountedPointer<T> PClass;
public:
    static CCountedPointer<T>& Pointer() { return PClass; }
};
template <class T> CCountedPointer<T> CTBaseSingletonNoDefaultAlloc<T>::PClass;
class CInitBaseClass { public: void* Table; bool Valid; bool IsValid() const; protected: void Uninitialise(); };
bool CInitBaseClass::IsValid() const { return Valid; }
void CInitBaseClass::Uninitialise() { Step(3, this); }
class CScratchBuffer : public CInitBaseClass { public: void Uninitialise(); };
void CScratchBuffer::Uninitialise() { Step(4, this); }
CScratchBuffer GScratchBuffer;
class CDisplayManager { public: void RemoveDeviceResetCallback(CDeviceResetCallback* callback); };
void CDisplayManager::RemoveDeviceResetCallback(CDeviceResetCallback* callback) { Step(5, this); Step(6, callback); }
struct PendingLoadedGlyph { CCountedPointer<CBankFileAsyncData> data; long big; unsigned long index; };
namespace NStreamingFontBankGlobals {
unsigned long g_HeadPendingLoadedGlyphs, g_TailPendingLoadedGlyphs;
PendingLoadedGlyph* g_PendingLoadedGlyphsHead; extern const unsigned long g_MaxPendingLoadedGlyphs = 2;
}
struct CSystemManagerState;
class CSystemManager { public: void Uninitialise(); private: friend struct CSystemManagerState; static unsigned char NoInstances; };   // the row
unsigned char CSystemManager::NoInstances;
struct CSystemManagerState { static unsigned char& NoInstances() { return CSystemManager::NoInstances; } };

static void __fastcall Gone(void* data) { Step(7, data); }
static int s_object[12]; static unsigned char s_system[0x100];
static _RTL_CRITICAL_SECTION* Section() { return (_RTL_CRITICAL_SECTION*)(s_system + 0x34); }
template <class T> static void Fill(CCountedPointer<T>& p, int which, unsigned long count)
{
    p.Data = (T*)&s_object[which]; p.Info = new CCPPointerInfo; p.Info->RefCount = count; p.Info->DeleteFunc = Gone; p.Info->Data = p.Data;
}
#define AT(T, offset) (*(CCountedPointer<T>*)(s_system + offset))
static bool Is(int i, int what, void* arg) { return i < g_n && g_step[i] == what && g_arg[i] == arg; }
static PendingLoadedGlyph s_entry[2];

static void Prepare(bool window, bool attached)
{
    memset(s_system, 0, sizeof(s_system)); g_n = 0; InitializeCriticalSection(Section()); Section()->RecursionCount = 1; Section()->OwningThread = s_object; CSystemManagerState::NoInstances() = 2;
    Fill(AT(CInputManager, 0x58), 0, 1); Fill(AT(CASoundManager, 0x7c), 1, 1); Fill(CTBaseSingletonNoDefaultAlloc<CDriveManager>::Pointer(), 2, 1);
    Fill(s_entry[0].data, 3, 1); s_entry[0].index = 5; s_entry[1].data.Data = 0; s_entry[1].data.Info = 0; s_entry[1].index = 7; s_entry[1].big = 8;
    NStreamingFontBankGlobals::g_PendingLoadedGlyphsHead = s_entry; NStreamingFontBankGlobals::g_HeadPendingLoadedGlyphs = NStreamingFontBankGlobals::g_TailPendingLoadedGlyphs = 9;
    Fill(AT(CFontManager, 0x84), 4, 1); Fill(AT(CGraphicBankManager, 0x6c), 5, 1); Fill(AT(CDisplayManager, 0x60), 6, 1); Fill(AT(CMeshBankManager, 0x74), 7, 1);
    Fill(AT(CDebugManager, 0x50), 8, 1); Fill(AT(CProfileManager, 0xf8), 9, 2);   // the profile manager has a second owner
    s_system[4] = 1; s_system[0xe8] = window; s_system[0xec] = attached; *(void**)(s_system + 0x94) = &s_object[10]; GScratchBuffer.Valid = true;
}

int main()
{
    CSystemManager* system = (CSystemManager*)s_system; int i;
    Prepare(true, false);
    CCPPointerInfo* profile = AT(CProfileManager, 0xf8).Info;
    system->Uninitialise();
    bool ok = g_n == 14 && Deleted() && Is(0, 7, &s_object[0]) && Is(1, 7, &s_object[1]) && Is(2, 7, &s_object[2]) && Is(3, 7, &s_object[3]) && Is(4, 7, &s_object[4])
        && Is(5, 7, &s_object[5]) && Is(6, 5, &s_object[6]) && Is(7, 6, (char*)&s_object[7] + 4) && Is(8, 7, &s_object[7]) && Is(9, 4, &GScratchBuffer)
        && Is(10, 7, &s_object[8]) && Is(11, 7, &s_object[6]) && Is(12, 1, &s_object[10]) && Is(13, 3, s_system);
    ok &= profile->RefCount == 1 && CSystemManagerState::NoInstances() == 1 && s_system[0xe8] == 0 && *(void**)(s_system + 0x94) == 0;
    for (i = 0x50; i < 0x68; ++i) ok &= s_system[i] == 0;
    for (i = 0x6c; i < 0x8c; ++i) ok &= s_system[i] == 0;
    for (i = 0xf8; i < 0x100; ++i) ok &= s_system[i] == 0;
    ok &= s_entry[0].data.Data == 0 && s_entry[0].data.Info == 0 && s_entry[0].index == 0 && s_entry[1].index == 0 && s_entry[1].big == 8;
    ok &= CTBaseSingletonNoDefaultAlloc<CDriveManager>::Pointer().Info == 0 && NStreamingFontBankGlobals::g_HeadPendingLoadedGlyphs == 0
        && NStreamingFontBankGlobals::g_TailPendingLoadedGlyphs == 0;
    Prepare(true, true); system->Uninitialise();                              // a window of somebody else is only forgotten
    ok &= g_n == 13 && Is(12, 3, s_system) && Deleted() && s_system[0xe8] == 1 && *(void**)(s_system + 0x94) == 0;
    Prepare(false, false); GScratchBuffer.Valid = false; system->Uninitialise();
    ok &= g_n == 12 && Is(9, 7, &s_object[8]) && *(void**)(s_system + 0x94) == &s_object[10];
    Prepare(true, false); s_system[4] = 0; system->Uninitialise();            // not initialised: nothing
    ok &= g_n == 0 && !Deleted() && CSystemManagerState::NoInstances() == 2 && AT(CInputManager, 0x58).Data != 0;
    std::printf(ok ? "009a60d0_TEST PASS\n" : "009a60d0_TEST FAIL\n");
    return ok ? 0 : 1;
}
