// CSystemManager::Uninitialise() -- tears the system layer down: releases the manager counted pointers, the global
// drive manager and the global registered-entry table, unhooks the mesh bank from the display's reset callbacks,
// shuts the scratch buffer, destroys the owned window, deletes the critical section and drops the init count.
// Leaf: ?Uninitialise@CSystemManager@@QAEXXZ
// Retail 0x009A60D0, 0x29B bytes. Callees: CInitBaseClass::IsValid 0x0099A330 (`return Valid;`, the
// manifest label CTCInventoryBase::GetCanItemBeQuickAssigned is propagated), CInitBaseClass::Uninitialise 0x0099A360
// (tail jump), CDisplayManager::RemoveDeviceResetCallback 0x009BF5A0 (label LSocketServer::CloseSocket is
// propagated; the landed 0x00B25D80 names it), CScratchBuffer::Uninitialise 0x009F4950, operator delete 0x00BFE9BC,
// DestroyWindow [0x01440340], DeleteCriticalSection [0x0143FDE4].
// Shape: every CCountedPointer release is the inline `--count; if (count == 0) { destroy(object); delete block; }`
// with the block re-read through the member, then `Info = 0; Data = 0;`.
// Layout: engine/CSystemManager.h: the counted pointer at +0x7C has no name in the PDBs (header: RetailSoundManager007C), PFontManager is at +0x84.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_SINGLETON_SET
#define FABLE_RETAIL_CINITBASECLASS
#define FABLE_RETAIL_CINITBASECLASS_UNINITIALISE
#define FABLE_RETAIL_CMESHBANKMANAGER_CTOR_DTOR
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER_FONTMANAGER
#define FABLE_RETAIL_MOVIE_PARSE_PASS29
#define FABLE_RETAIL_CSYSTEMMANAGER_UNINITIALISE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYMANAGER_REMOVEDEVICERESETCALLBACK
#include "engine/CMeshBankManager.h"
#include "engine/CSystemManager.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"

class CDriveManager; class CBankFileAsyncData;
class CScratchBuffer : public CInitBaseClass { public:
    void Uninitialise();                        // 0x009F4950
};

struct SRegisteredEntry {                      // 16-byte entries of the global table
    CCountedPointer<CBankFileAsyncData> Object; // +0  FableWin.exe calls ?reset@?$CCountedPointer@VCBankFileAsyncData@@@@ here
    long Key;                                   // +8
    long Flags;                                 // +0xc
};

extern "C" __declspec(dllimport) int __stdcall DestroyWindow(HWND window);                        // [0x01440340]
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION* cs);  // [0x0143FDE4]

extern SRegisteredEntry* g_RegisteredEntries;          // 0x0138E074
extern unsigned long g_RegisteredEntryCount;           // 0x0129AB30
namespace NStreamingFontBankGlobals {
extern unsigned long g_HeadPendingLoadedGlyphs;        // 0x013C5A74
extern unsigned long g_TailPendingLoadedGlyphs;        // 0x013C5A78
}
extern CScratchBuffer GScratchBuffer;                 // 0x013CB498
extern unsigned char g_SystemInitialiseCount;          // 0x013CA608

void CSystemManager::Uninitialise()
{
    if (IsValid() == true)
    {
        PInputManager.Reset(0);
        RetailSoundManager007C.Reset(0);
        CTBaseSingletonNoDefaultAlloc<CDriveManager>::Set(0);
        for (unsigned long i = 0; i != g_RegisteredEntryCount; ++i)
        {
            SRegisteredEntry& entry = g_RegisteredEntries[i];
            entry.Object.Reset(0);
            entry.Flags = 0;
        }
        NStreamingFontBankGlobals::g_HeadPendingLoadedGlyphs = 0;
        NStreamingFontBankGlobals::g_TailPendingLoadedGlyphs = 0;
        PFontManager.Reset(0);
        PGraphicBankManager.Reset(0);
        if (PDisplayManager.Get())
            PDisplayManager->RemoveDeviceResetCallback(PMeshBankManager.Get());
        PMeshBankManager.Reset(0);
        if (GScratchBuffer.IsValid())
            GScratchBuffer.Uninitialise();
        LibDebugManager.Reset(0);
        PDisplayManager.Reset(0);
        if (AttachedToExternalWindow)
            ApplicationWinHandle = 0;
        else if (WindowValid == true)
        {
            DestroyWindow(ApplicationWinHandle);
            WindowValid = false;
            ApplicationWinHandle = 0;
        }
        ProfileManager.Reset(0);
        DeleteCriticalSection(&CriticalSection);
        --g_SystemInitialiseCount;
        CInitBaseClass::Uninitialise();
    }
}