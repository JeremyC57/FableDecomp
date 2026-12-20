// NUISystem::CRedefinerList::FindRedefinerForAlias(EGameAction, std::list<CKeyRedefiner*>&, CKeyRedefiner::EGameActionSubType) const -- walk the
//   redefiner list and return the first key redefiner whose first action (Actions.front(), +0x19C) is `action` and whose SubType (+0x1A0) is
//   `subType`; null otherwise
// Leaf: ?FindRedefinerForAlias@CRedefinerList@NUISystem@@IBEPAVCKeyRedefiner@2@W4EGameAction@@AAV?$list@PAVCKeyRedefiner@NUISystem@@V?$allocator@PAVCKeyRedefiner@NUISystem@@@std@@@std@@W4EGameActionSubType@32@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00556930, 79 bytes (+1 int3 padding).
// Callees: none (the list walk and both accessors are expanded). Shape: `this` unused (thiscall, `ret 0Ch`); the empty-list test before the
//   registers are saved; action and subType kept in esi / edi; the found redefiner re-read from the node at the exit.
// Names (CX1 CX1_REDEF_1, link-first group 1): Ego_r.pdb + FableWin.pdb ?FindRedefinerForAlias@CRedefinerList@NUISystem@@IBEPAVCKeyRedefiner@2@W4EGameAction@@AAV?$list@PAVCKeyRedefiner@NUISystem@@V?$allocator@PAVCKeyRedefiner@NUISystem@@@std@@@std@@W4EGameActionSubType@32@@Z
//   (protected const member, declared by engine/NUISystem_CRedefinerList.h under FABLE_RETAIL_REDEFINER_LIST_GENERATE_PASS29); its retail
//   caller NUISystem::CRedefinerList::GenerateListItems 0x00556A40 calls 0x00556930 (through the expanded AddAlias). Was the stand-in
//   FindScriptThingByUid_00556930 (static __stdcall on local identity / node / thing views; the chunk label CGameScriptThingManager::HasScriptThing
//   was a propagated label). Layout: engine/NUISystem_CKeyRedefiner.h (retail Actions +0x19C, STLport's 4-byte list; SubType +0x1A0).
// Home form (rule 3 approved shape, the inline + address-of scaffolding pick-any home, r16 / ET_1 form): retail compiled this member in the
//   GenerateListItems TU, which expands it at its AddAlias sites, so that row keeps the body visible; both rows define it `inline` and this
//   home emits its pick-any COMDAT through the scaffolding helper below. GenerateListItems 0x00556A40's copy is comdat_cmp IDENTICAL.
#define FABLE_RETAIL_REDEFINER_LIST_GENERATE_PASS29
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CONST_FRONT
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/NUISystem_CKeyRedefiner.h"
#include "engine/NUISystem_CRedefinerList.h"
namespace NUISystem {
inline CKeyRedefiner* CRedefinerList::FindRedefinerForAlias(EGameAction action, std::list<CKeyRedefiner*>& rList, CKeyRedefiner::EGameActionSubType subType) const
{
    for(std::list<CKeyRedefiner*>::iterator it=rList.begin(); it!=rList.end(); ++it)
        if((*it)->GetAction()==action && (*it)->GetSubType()==subType)
            return *it;
    return 0;
}
}
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its caller's copy; never called; r16's form;
              // the member is protected, so the address is taken inside a derived helper class that is never instantiated)
typedef NUISystem::CKeyRedefiner* (NUISystem::CRedefinerList::*FindRedefinerForAliasPtr)(EGameAction, std::list<NUISystem::CKeyRedefiner*>&, NUISystem::CKeyRedefiner::EGameActionSubType) const;
struct CFindRedefinerForAliasAddress : NUISystem::CRedefinerList {
    static FindRedefinerForAliasPtr Get();
};
FindRedefinerForAliasPtr CFindRedefinerForAliasAddress::Get() { return &CFindRedefinerForAliasAddress::FindRedefinerForAlias; }
}
