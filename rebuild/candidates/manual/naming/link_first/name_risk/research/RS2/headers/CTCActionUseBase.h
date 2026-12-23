#ifndef FABLE_ENGINE_CTCACTIONUSEBASE_H
#define FABLE_ENGINE_CTCACTIONUSEBASE_H
// CTCActionUseBase (new, chunk 867, row 0x0064BFBA NPlayerGui::CDrawHighlightingTargetingCursor::Draw): the base of the
// action-use components (TCI_ON_ACTION_USE 13: FableWin.pdb ?StatGetInterfaceType@CTCActionUseBase@@SI?AW4ETCInterfaceType@@XZ).
// Ego_r.pdb (struct_layouts_egor.tsv, 20 bytes, no STL member): PActionUseDef CDefPointer<const CActionUseDef> +0x0C, Usable +0x10
// (the row tests `[eax+10h]`: an unusable action-use thing gets no "use" cursor).
// Needs FABLE_RETAIL_CTCBASE and FABLE_RETAIL_DEF_CLASS_BASE.
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/ETCInterfaceType.h"
class CActionUseDef;
#ifdef FABLE_RETAIL_CTCACTIONUSEBASE_TUTORIAL_PASS24
#include "engine/fable_nscript_forward.h"
#endif
#ifdef FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS3
// agentFAM05 (2026-11-11): the return type of GetWhenToActivate (mangled W4EWhenToActivate@@, a global enum; the enumerators are not in the name
// sets, so the rows write the retail values as casts).
enum EWhenToActivate { };
#endif // FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS3
#if defined(FABLE_RETAIL_CTCACTIONUSEBASE_VSLOT29) && !defined(FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS3)
// Opt-in (agent DEF9, 2026-12-06; row 0x0062B5B0 CWorld::EACreatureUseObject): the enum of the slot-29 declaration below (as VSLOTS3 above).
enum EWhenToActivate { };
#endif
#pragma pack(push, 1)
class CThing; enum ETCInterfaceType; enum EWhenToActivate;
class CTCActionUseBase : public CTCBase {
#ifndef FABLE_RETAIL_CTCACTIONUSEBASE_SNAPSTOACTIONPOINT   // that row stands on the flattened CTCBase
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnCreate();
    virtual void OnInitialActivate();
    virtual void OnActionUse(CThing &);
    virtual EWhenToActivate GetWhenToActivate() const;
    virtual bool IsUsableWhileThingPerformingAction() const;
    virtual bool IsToActuallyUseActionUseAsIntendedGoddammitWeReallyHaveGotOurselvesInAMess() const;
#endif

public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_ON_ACTION_USE; }
#ifdef FABLE_RETAIL_CTCACTIONUSEBASE_TUTORIAL_PASS24
    // Both original PDBs and native 0x0068E050 / 0x0068E0B7.
    ETutorialCategory GetTutorialCategory() const;                    // 0x007EAC00
#endif
    bool IsUsable() const { return Usable; }                             // PLACEHOLDER accessor name (inline member read in the row)
#ifdef FABLE_RETAIL_CTCACTIONUSEBASE_ANIMGROUPNAME
    // Retail opt-in (wf7, row 0x00847DF0 CCreatureAction_UseLamp::Initialise): Ego_r.pdb / FableWin.pdb
    // ?GetActionUseAnimationGroupName@CTCActionUseBase@@QBE?AVCCharString@@XZ (public const, by-value CCharString), out of line in
    // retail at 0x007EABA0 (landed). Declaration only; needs fable_string.h (FABLE_RETAIL_CCHARSTRING) first.
    CCharString GetActionUseAnimationGroupName() const;                  // 0x007EABA0
#endif
#ifdef FABLE_RETAIL_CTCACTIONUSEBASE_DTOR
    // Retail opt-in (agentNF20, 2026-11-11, the CTCActionUse* / CTCCarriedActionUse* scalar deleting destructors 0x004DBF76..0x004DCF8B):
    // Ego_r.pdb ??0CTCActionUseBase@@QAE@AAVCThing@@@Z and FableWin.pdb ??1CTCActionUseBase@@UAE@XZ. The destructor is 0x004DA967 (it
    // releases PActionUseDef +0x0C, then tail-jumps ~CTCBase 0x00686830); every derived class's implicit destructor reaches it directly.
    // Declarations only: no layout change.
    CTCActionUseBase(CThing& thing);
    virtual ~CTCActionUseBase();                                         // slot 0 0x004DA967
#endif
#ifdef FABLE_RETAIL_CTCACTIONUSEBASE_SNAPSTOACTIONPOINT
    // CX1 link-first opt-in (2026-12-19, row 0x007EABE0): Ego_r.pdb 0x007E4B50 + FableWin.pdb 0x02540030
    // ?SnapsToActionPoint@CTCActionUseBase@@QBE_NXZ, out of line in retail at 0x007EABE0 (`mov eax,[ecx+0Ch] ; mov al,[eax+2Ch]`:
    // PActionUseDef->SnapToActionPoint; called by 0x0069FCE0). Declaration only.
public:
    bool SnapsToActionPoint() const;                                     // 0x007EABE0
#endif
private:
    CDefPointer<const CActionUseDef> PActionUseDef;                      // +0x0c
    bool Usable;                                                         // +0x10
    unsigned char _pad_0x11[3];                                          // +0x11
#ifdef FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
#ifdef FABLE_RETAIL_CTCACTIONUSEBASE_ISTHISTHEFT
    // wf18 (row 0x007EB6A0 CTCActionUseSearch::OnActionUse): Ego_r.pdb / FableWin.pdb ?IsThisTheft@CTCActionUseBase@@QBE_NXZ, out of line
    // in retail at 0x007EACB0 (landed). Declaration only.
    bool IsThisTheft() const;  // 0x007EACB0
#endif
public:
public:
public:
#endif
};
#pragma pack(pop)
FABLE_STATIC_ASSERT_AT(75, sizeof(CTCActionUseBase) == 0x14);
#ifdef FABLE_RETAIL_CTCACTIONUSEPICKUP_PASS33
// RTTI CTCActionUsePickUp derives directly from CTCActionUseBase. Ego_r gives size 20.
class CTCActionUsePickUp : public CTCActionUseBase {
public:
    virtual void OnActionUse(CThing& user);
};
FABLE_STATIC_ASSERT(sizeof(CTCActionUsePickUp)==0x14);
#endif
#endif
