// _global::GFUninitialise() -- engine shutdown: tear the global services down in reverse start-up order, ending with a tail call into the engine-side manager's Uninitialise
// Leaf: ?GFUninitialise@@YAXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00401B80, 64 bytes. Callees: CGame::Uninitialise
// 0x00412F60 (on GGame 0x013B83D0; tail-jumps to CInitBaseClass::Uninitialise 0x0099A360), file-installer singleton Release 0x00406DF0,
// CBankFileManager::Close 0x009A7990 (global 0x013CA79C), GFGetSystemManager 0x009A4EC0 ->
// CSystemManager::Uninitialise 0x009A60D0, CThreadedFileManager::Uninitialise 0x0098E0D0 (global
// 0x013BC870), UninitializeStreamingFontTextureCache 0x009A1660, the static-instance accessor
// NUISystem::CIME::Get 0x00404A80 (`mov eax,0x013B7CD8 ; ret`) -> CIME::Shutdown 0x004051C0 (tail `jmp`).
//
// Retail bytes:  mov ecx,g_init ; call ; call Release ; mov ecx,g_banks ; call Close ;
//   call GFGetSystemManager ; mov ecx,eax ; call Uninitialise ; mov ecx,g_threadedFiles ; call ;
//   call UninitializeStreamingFontTextureCache ; call Get ; mov ecx,eax ; jmp Uninitialise
// Every callee is a plain call on a global object or an accessor result; the last void member
// call is sibling-call optimised to `jmp`. 0x00404A80 = Ego_r ?Get@CIME@NUISystem@@SIAAV12@XZ (the manifest's
// CEngineInternalPrimitiveBase::AddChildPrimitive label was propagated). An earlier lane landed this body as
// Global_GFUninitialise_00401b80.cpp (fable_gfuninitialise.h); this TU is self-contained.
class CGame { public:
    void Uninitialise();                          // 0x00412F60 (Ego_r / FableWin ?Uninitialise@CGame@@QAEXXZ)
};

class CBankFileManager { public:
    void Close();                                 // 0x009A7990
};

class CSystemManager { public:
    void Uninitialise();                          // 0x009A60D0
};

class CThreadedFileManager { public:
    void Uninitialise();                          // 0x0098E0D0
};

namespace NUISystem {
class CIME { public:
    static CIME& __fastcall Get();                // 0x00404A80 ?Get@CIME@NUISystem@@SIAAV12@XZ (Ego_r / FableWin)
    void Shutdown();                              // 0x004051C0 ?Shutdown@CIME@NUISystem@@QAEXXZ (Ego_r / FableWin)
};
}

extern CGame GGame;                               // 0x013B83D0 (Ego_r / FableWin dynamic initializer 'GGame')
namespace NBankFileManager { extern CBankFileManager GBankFileManager; }   // 0x013CA79C (Ego_r.pdb, FableWin.pdb)
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_GETMANAGER            // CThreadedFile::Manager 0x013BC870
#include "fable_threaded_file.h"

#define FABLE_RETAIL_CUSERPROFILEMANAGER_RELEASE
#include "engine/CUserProfileManager.h"                     // CX1: 0x00406DF0 is Ego_r.pdb / FableWin.pdb ?Release@CUserProfileManager@@SIXXZ
CSystemManager* __fastcall GFGetSystemManager();             // 0x009A4EC0
void __fastcall UninitializeStreamingFontTextureCache();     // 0x009A1660

void __cdecl GFUninitialise()
{
    GGame.Uninitialise();
    CUserProfileManager::Release();
    NBankFileManager::GBankFileManager.Close();
    GFGetSystemManager()->Uninitialise();
    CThreadedFile::GetManager()->Uninitialise();
    UninitializeStreamingFontTextureCache();
    NUISystem::CIME::Get().Shutdown();
}
