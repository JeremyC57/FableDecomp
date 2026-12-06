// CThing::Create(long defIndex, long player, long map, bool levelPersistent) -- allocate and construct a bare CThing (class type 15) and initialise it from the parameters; null when the allocation is refused or the initialisation fails
// Respell (agent BEH10, landing beh9_b3 ruling 2): the callee at 0x00A36F70 is CClassFactory::CanAllocateClassInfo(bool) const (CThingManager's
//   base), was the made-up ?CanAllocateThing@CThingManager@@QAE_N_N@Z (TABLE_CHANGES.tsv replaces that binding). Bytes unchanged.
//   R522-7 (agent BEH11): CClassFactory / CThingManager come from engine/CClassFactory.h (new add-only opt-in
//   FABLE_RETAIL_CCLASSFACTORY_CANALLOCATECLASSINFO) and engine/CThingManager.h's retail branch, not from local classes.
// Leaf: ?Create@CThing@@SIPAV1@JJJ_N@Z
// Naming wave 18: the global stand-in g_pThingManager (0x013B8A1C) is the private static CThing::PCurrentThingManager, read through the inline
//   static accessor GetPCurrentThingManager() as retail code outside CThing does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004CA1D0, length 96 bytes (95 + int3 padding), __fastcall (ecx = defIndex, edx = player), `ret 8`.
// Identity: Ego_r.pdb `?Create@CThing@@SIPAV1@JJJ_N@Z` (static __fastcall); 16 callers (0x006E08FE .. 0x00870BCF).
// Callees: the thing manager's bool(bool) query @ 0x00A36F70 (CThing::GetPCurrentThingManager() 0x013B8A1C; the body of
// CThing::operator new(size, bool) 0x004C7380, chunk 372, inlined here with flag false), the global operator new
// @ 0x00BFEB22 (0x98 bytes = sizeof retail CThing), CThing::CThing(unsigned long) @ 0x004C9030 (landed),
// CThing::ConstructFromParams(long, long, long, bool) @ 0x004CA010 (landed, protected).
// Shape: `new (false) CThing(15)` (the class operator new inlined, the null-checked construction), then
// `if (thing && thing->ConstructFromParams(...)) return thing; return 0;` -- the failure path does not delete the thing.
void* __cdecl operator new[](unsigned int size);  // 0x00BFEB22, the MSVCR71 operator new[] import (retail calls new[], not the scalar thunk 0x00BFEA1A)

#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_CANALLOCATECLASSINFO
#define FABLE_RETAIL_CTHINGMANAGER
#include "engine/CThingManager.h"                   // CThingManager : CClassFactory (RTTI, offset 0); CanAllocateClassInfo from the CClassFactory.h opt-in

class CThing {
private:
    static CThingManager* PCurrentThingManager;      // 0x013B8A1C ?PCurrentThingManager@CThing@@0PAVCThingManager@@A (private static)
public:
    static CThingManager* __fastcall GetPCurrentThingManager() { return PCurrentThingManager; }   // Ego_r / FableWin ?GetPCurrentThingManager@CThing@@SIPAVCThingManager@@XZ (inline)
private:
public:
    static CThing* __fastcall Create(long defIndex, long player, long map, bool levelPersistent);
protected:
    CThing(unsigned long classType);            // 0x004C9030
    bool ConstructFromParams(long defIndex, long player, long map, bool levelPersistent);   // 0x004CA010
    static void* __fastcall operator new(unsigned int size, bool flag)                      // 0x004C7380
    {
        if (CThing::GetPCurrentThingManager()->CanAllocateClassInfo(flag))
            return ::operator new[](size);
        return 0;
    }
    unsigned char _body[0x98];                  // retail CThing is 0x98 bytes (layout: landed 0x004C9030)
};

CThing* __fastcall CThing::Create(long defIndex, long player, long map, bool levelPersistent)
{
    CThing* thing = new (false) CThing(15);
    if (thing && thing->ConstructFromParams(defIndex, player, map, levelPersistent))
        return thing;
    return 0;
}