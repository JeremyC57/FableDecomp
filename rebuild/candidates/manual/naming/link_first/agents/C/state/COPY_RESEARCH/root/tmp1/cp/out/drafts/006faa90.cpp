// NAnimationEvents::InitialiseManagers(const CMeshDataBank& bank) -- create the game and sound animation-event managers over the mesh bank, each loading its event symbols from Data\Defs\game_animation_events.h / sound_animation_events.h
// Leaf: ?InitialiseManagers@NAnimationEvents@@YIXABVCMeshDataBank@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FAA90, 346 bytes, __fastcall (bank in ecx), plain `ret`.
// PDB: ?InitialiseManagers@NAnimationEvents@@YIXABVCMeshDataBank@@@Z.
// Callees: operator new 0x00BFEA1A (0x40 bytes), NResourceDirectoryNames::GetDefDir() 0x0041A080 (hidden result in ecx),
//   operator+(const CWideString&, const wchar_t*) 0x0099BF30, CSymbolMap::CSymbolMap 0x009E5200, CSymbolMap::LoadFromFile
//   0x009E5C90, CCountedPointer<CManager>::Reset(CManager*) 0x006FD460, ~CWideString 0x0099B510.
// Data: the counted manager pointers PGameEventManager 0x013BABB4 / PSoundEventManager 0x013BABBC (Ego_r.pdb 0x01010F40 / 0x01010F50 and FableWin.pdb 0x03FF2FD0 / 0x03FF3000 name their dynamic initializers; Ego_d carves the ?P...EventManager@NAnimationEvents@@3V?$CCountedPointer@VCManager@NAnimationEvents@@@@A spellings), as in
//   the landed Save/LoadAnimationEvents; CManager vtable 0x01264974.
// Layout: retail NAnimationEvents::CManager (0x40 bytes): vptr, the mesh bank +4, EventSymbolMap +8 (CSymbolMap, 0x24),
//   AnimToExtraEventsMap +0x2c (CVectorMap: 12-byte vector, comparator +0x38, Dirty +0x39), DifferentToSavedCopy +0x3c,
//   UseEmbeddedEvents +0x3d (the landed EventExists / AddEventToAnim models).
// Shape: `GetXManager.Reset(new CManager(bank, GetDefDir() + L"...", flag))` twice with the constructor inlined; the two
//   string temporaries of each new-expression are destroyed under VC's conditional-temporary flag word (bits 1/2, 4/8).
// Lane note: wchar_t is not a built-in type in the lane's VC7.1 build, so the literal operand is `const unsigned short*`.
void* __cdecl operator new(unsigned int size);            // 0x00BFEA1A

class CWideString {                                       // 4 bytes
public:
    void* PStringData;                                    // +0x00
    ~CWideString();                                       // 0x0099B510
};
CWideString __fastcall operator+(const CWideString& left, const unsigned short* right);   // 0x0099BF30

namespace NResourceDirectoryNames {
CWideString __fastcall GetDefDir();                       // 0x0041A080
}

class CMeshDataBank;

class CSymbolMap {
public:
    CSymbolMap();                                         // 0x009E5200
    bool LoadFromFile(const CWideString& fileName);       // 0x009E5C90
    unsigned char _body[0x24];
};

#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY   // only declared: Reset<NAnimationEvents::CManager> is 0x006FD460
#include "engine/CCountedPointer.h"

class CCharString;
namespace std {
template <class _T1, class _T2> struct pair;
template <class _Tp> class allocator;
template <class _Tp, class _Alloc> class vector;
}

namespace NAnimationEvents {
struct SExtraEventEntry;
struct CExtraEventMap {                                   // CVectorMap<unsigned long, CSmallVector<CEvent,32> > (16 bytes)
    SExtraEventEntry* First;                              // +0x00
    SExtraEventEntry* Last;                               // +0x04
    SExtraEventEntry* EndStorage;                         // +0x08
    unsigned char Compare;                                // +0x0c (empty comparator)
    bool Dirty;                                           // +0x0d
    CExtraEventMap() : First(0), Last(0), EndStorage(0), Dirty(false) {}
};

class CManager {
public:
    CManager(const CMeshDataBank& bank, const CWideString& fileName, bool useEmbeddedEvents)
        : MeshBank(&bank), DifferentToSavedCopy(false), UseEmbeddedEvents(useEmbeddedEvents)
    {
        EventSymbolMap.LoadFromFile(fileName);
    }
    virtual void GetEvents(unsigned long anim, std::vector<std::pair<CCharString, float>, std::allocator<std::pair<CCharString, float> > >& events) const;   // slot 0 of vtable 0x01264974 = 0x006F9BB0; the destructor is not virtual
    const CMeshDataBank* MeshBank;                        // +0x04
    CSymbolMap EventSymbolMap;                            // +0x08
    CExtraEventMap AnimToExtraEventsMap;                  // +0x2c
    bool DifferentToSavedCopy;                            // +0x3c
    bool UseEmbeddedEvents;                               // +0x3d
};

extern CCountedPointer<CManager> PGameEventManager;        // 0x013BABB4 (Ego_r / FableWin dynamic initializer, Ego_d ?PGameEventManager@NAnimationEvents@@3V...)
extern CCountedPointer<CManager> PSoundEventManager;       // 0x013BABBC (Ego_r / FableWin dynamic initializer, Ego_d ?PSoundEventManager@NAnimationEvents@@3V...)

void __fastcall InitialiseManagers(const CMeshDataBank& bank)
{
    PGameEventManager.Reset(new CManager(bank, NResourceDirectoryNames::GetDefDir() + L"game_animation_events.h", true));
    PSoundEventManager.Reset(new CManager(bank, NResourceDirectoryNames::GetDefDir() + L"sound_animation_events.h", false));
}
}