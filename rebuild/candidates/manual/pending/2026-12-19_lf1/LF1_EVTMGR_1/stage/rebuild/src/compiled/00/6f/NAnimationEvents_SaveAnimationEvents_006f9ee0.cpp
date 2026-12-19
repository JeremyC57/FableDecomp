// NAnimationEvents::SaveAnimationEvents() -- save the game and sound animation-event managers to Data\Misc\game_animation_events.txt / sound_animation_events.txt
// Leaf: ?SaveAnimationEvents@NAnimationEvents@@YIXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F9EE0, 161 bytes, plain `ret` (__fastcall, no arguments).
// Callees: CWideString(const wchar_t*) 0x0099B6B0, NResourceDirectoryNames::GetMiscDir() 0x0041A0A0 (__fastcall,
//   hidden result in ecx), operator+(const CWideString&, const CWideString&) 0x0099BE70 (__fastcall), CManager::Save
//   0x006F9BE0, ~CWideString 0x0099B510.
// Data: the two counted manager pointers PGameEventManager 0x013BABB4 / PSoundEventManager 0x013BABBC (Ego_r.pdb 0x01010F40 / 0x01010F50 and FableWin.pdb 0x03FF2FD0 / 0x03FF3000 name their dynamic initializers; Ego_d carves the ?P...EventManager@NAnimationEvents@@3V?$CCountedPointer@VCManager@NAnimationEvents@@@@A spellings);
//   the inline accessors 0x006F90B0 / 0x006F90C0 return `*pointer`.
// Shape: one statement per manager, `GetXManager().Save(GetMiscDir() + CWideString(L"..."))`: VC builds the literal
//   string first, then the directory, then the sum, and destroys the three temporaries in reverse.
// Lane note: wchar_t is not a built-in type in the lane's VC7.1 build, so the literal constructor takes `const unsigned
//   short*` (same mangling-independent code).
class CWideString {                                       // 4 bytes
public:
    void* PStringData;                                    // +0x00
    CWideString(const unsigned short* text);              // 0x0099B6B0
    ~CWideString();                                       // 0x0099B510
};
CWideString __fastcall operator+(const CWideString& left, const CWideString& right);   // 0x0099BE70

namespace NResourceDirectoryNames {
CWideString __fastcall GetMiscDir();                      // 0x0041A0A0 (L"Data\\Misc\\")
}

#include "engine/CCountedPointer.h"

namespace NAnimationEvents {
class CManager {
public:
    void Save(const CWideString& fileName);               // 0x006F9BE0
};

extern CCountedPointer<CManager> PGameEventManager;        // 0x013BABB4 (Ego_r / FableWin dynamic initializer, Ego_d ?PGameEventManager@NAnimationEvents@@3V...)
extern CCountedPointer<CManager> PSoundEventManager;       // 0x013BABBC (Ego_r / FableWin dynamic initializer, Ego_d ?PSoundEventManager@NAnimationEvents@@3V...)

inline CManager& __fastcall GetGameEventManager() { return *PGameEventManager; }     // 0x006F90B0 (inlined here)
inline CManager& __fastcall GetSoundEventManager() { return *PSoundEventManager; }   // 0x006F90C0 (inlined here)

void __fastcall SaveAnimationEvents()
{
    GetGameEventManager().Save(NResourceDirectoryNames::GetMiscDir() + CWideString(L"game_animation_events.txt"));
    GetSoundEventManager().Save(NResourceDirectoryNames::GetMiscDir() + CWideString(L"sound_animation_events.txt"));
}
}