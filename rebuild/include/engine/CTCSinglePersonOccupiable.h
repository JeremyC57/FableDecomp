#ifndef FABLE_ENGINE_CTCSINGLEPERSONOCCUPIABLE_H
#define FABLE_ENGINE_CTCSINGLEPERSONOCCUPIABLE_H
// CTCSinglePersonOccupiable (new, chunk 767): RTTI .?AVCTCSinglePersonOccupiable@@, single base CTCBase at +0 (ghidra_out/rtti_bases.tsv;
// vtable 0x0123ED54, interface type TCI_SINGLE_PERSON_OCCUPIABLE = 172). Ego_r.pdb struct_layouts_egor.tsv (20 bytes): POccupier
// (CIntelligentPointer<CThingCreatureBase>) +0x0C. Name set (Ego_r.pdb donor order SetOccupier, GetOccupier, IsOccupied, IsOfType =
// retail 0x0087C390, 0x0087C3E0, 0x0087C3F0, 0x0087C420). Only the members rows use; no virtual overrides.
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
class CThingCreatureBase;
#ifdef FABLE_RETAIL_CTCSINGLEPERSONOCCUPIABLE_ISOFTYPE
#include "engine/EOccupyType.h"
#endif
class CTCSinglePersonOccupiable : public CTCBase {
public:
    void SetOccupier(CThingCreatureBase* occupier);                      // 0x0087C390
    CThingCreatureBase* GetOccupier() const;                             // 0x0087C3E0
#ifdef FABLE_RETAIL_CTCSINGLEPERSONOCCUPIABLE_ISOCCUPIED
    // NF76 opt-in (row 0x00970CD0 CAIStateGroup_CreatureUseCoverBase::GetHiddenCoverPosAndSetUpCoverThing): Ego_r.pdb
    // ?IsOccupied@CTCSinglePersonOccupiable@@QBE_NXZ (donor order: retail 0x0087C3F0, called `mov ecx,esi ; call` at 0x00970D92 on the
    // interface-172 component) and the inline ?StatGetInterfaceType@..@@SI?AW4ETCInterfaceType@@XZ (the GetTC key 0xAC at 0x00970D6F).
    // Declarations only; no layout change.
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_SINGLE_PERSON_OCCUPIABLE; }
    bool IsOccupied() const;                                             // 0x0087C3F0
#endif
#ifdef FABLE_RETAIL_CTCSINGLEPERSONOCCUPIABLE_ISOFTYPE
    // Opt-in (agent BEH27, 2026-12-06, rows 0x0087C420 / 0x00703780 CThingObject::IsCover): Ego_r.pdb + FableWin.pdb
    // ?IsOfType@CTCSinglePersonOccupiable@@QBE_NW4EOccupyType@@@Z (public const; the only IsOfType spelling of this class in any PDB set;
    // Ego_r 0x00844870, FableWin 0x0280E0C0; retail 0x0087C420, `ret 4`). Declaration only: no layout change.
    bool IsOfType(EOccupyType type) const;                               // 0x0087C420
#endif
protected:
    CIntelligentPointer<CThingCreatureBase> POccupier;                   // +0x0c
};
#endif // FABLE_ENGINE_CTCSINGLEPERSONOCCUPIABLE_H
