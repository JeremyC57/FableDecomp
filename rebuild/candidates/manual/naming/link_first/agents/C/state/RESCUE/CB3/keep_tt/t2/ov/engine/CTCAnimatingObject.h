#ifndef FABLE_ENGINE_CTCANIMATINGOBJECT_H
#define FABLE_ENGINE_CTCANIMATINGOBJECT_H
// NEW (agentNF11, row 0x007F8F30 CTCAnimatingObject::PlayDefaultAnimation): the animating-object component. RTTI
// .?AVCTCAnimatingObject@@ : CTCBase (ghidra_out/rtti_bases.tsv). Members: Ego_r.pdb CTCAnimatingObject (struct_layouts_egor.tsv):
// Animating +0x0c, CurrentAnimationPriority +0x10, QueuedAnims +0x14 (list<CAnimInit>; STLport in retail, one head-node word: the row
// clears it through `mov eax,[esi+14h]`, 0x007F8F94). Methods: the Ego_r.pdb / FableWin.pdb spellings the rows define or call
// (?PlayDefaultAnimation@CTCAnimatingObject@@QAEXXZ public; ?PlayAnimation@CTCAnimatingObject@@AAEXABVCAnimInit@@J@Z private, out of
// line at 0x007F8DC0, landed). Needs FABLE_RETAIL_CTCBASE, FABLE_RETAIL_STLP_LIST and engine/CAnimInit.h (FABLE_RETAIL_CANIMINIT_CTORS).
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CTCBase.h"
#include "engine/CAnimInit.h"
#include "stlport/fable_containers.h"
#ifdef FABLE_RETAIL_VT_CTCANIMATINGOBJECT
class CCharString; enum ETCInterfaceType;
#endif
class CTCAnimatingObject : public CTCBase {
#ifdef FABLE_RETAIL_VT_CTCANIMATINGOBJECT
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCAnimatingObject(CThing &);
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void BulletTimeFrameUpdate();
    virtual void OnInitialActivate();
#endif
public:
#ifdef FABLE_RETAIL_MISSILE_COMPONENT_LIFETIMES_PASS31
    // Matching CThing-reference constructors in Ego_r and FableWin.
#ifndef FABLE_RETAIL_VT_CTCANIMATINGOBJECT
    CTCAnimatingObject(CThing&);
#endif
#endif
#ifdef FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION
    // Opt-in (chunk 2053, row 0x0087F3A0): Ego_r.pdb / FableWin.pdb ?PlayAnimation@CTCAnimatingObject@@QAEXJJ_N@Z (public, out of line at
    // 0x007F9010) and ?StatGetInterfaceType@CTCAnimatingObject@@SI?AW4ETCInterfaceType@@XZ (TCI_ANIMATING_OBJECT 0x83: the row's GetTC
    // looks up 0x83). Declarations only: no layout change.
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_ANIMATING_OBJECT; }
    void PlayAnimation(long anim, long priority, bool loop);             // 0x007F9010
#endif
    void PlayDefaultAnimation();                                         // 0x007F8F30
#ifdef FABLE_RETAIL_CTCANIMATINGOBJECT_ADDQUEUEDANIMATION
    // Opt-in (hand3c, row 0x007F8C20): Ego_r.pdb / FableWin.pdb ?AddQueuedAnimation@CTCAnimatingObject@@QAEXABVCCharString@@_N@Z (public;
    // Ego_d parameter names anim_name / looping). Declaration only: no layout change.
    void AddQueuedAnimation(const CCharString& anim_name, bool looping);  // 0x007F8C20
#endif
#ifdef FABLE_RETAIL_CTCANIMATINGOBJECT_MANUAL_FRAME_PASS24
    void SetCurrentAnimAsManualUpdate();
    void SetFractionComplete(float fraction);
#endif
#ifdef FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION_NAME
    // wf22 row 0x007E1FC0 CTCAmbientBird::FrameUpdate: Ego_r.pdb ?PlayAnimation@CTCAnimatingObject@@QAEXABVCCharString@@J_N@Z (public).
    void PlayAnimation(const CCharString& name, long priority, bool looping);   // 0x007F90B0
#endif
private:
    void PlayAnimation(const CAnimInit& init, long priority);            // 0x007F8DC0
#ifdef FABLE_RETAIL_CTCANIMATINGOBJECT_CLEARQUEUEDANIMS
    // Opt-in (row 0x007F90B0): FableWin.pdb ?ClearQueuedAnims@CTCAnimatingObject@@AAEXXZ, out of line in retail at 0x007F8BE0. Declaration only.
    void ClearQueuedAnims();
#endif
    bool                 Animating;                                      // +0x0c
    long                 CurrentAnimationPriority;                       // +0x10
    std::list<CAnimInit> QueuedAnims;                                    // +0x14
#ifdef FABLE_RETAIL_CTCANIMATINGOBJECT_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
#ifndef FABLE_RETAIL_VT_CTCANIMATINGOBJECT
    virtual bool HasFrameUpdate() const;  // slot 8, 0x004DE87E
#endif
public:
#endif
#ifdef FABLE_RETAIL_CTCANIMATINGOBJECT_VSLOTS2
// agentFAM04 (2026-11-11): retail virtuals and the non-virtual they call (Ego_r.pdb / FableWin.pdb spellings; TLC vtable slots aligned with the Xbox 360 Test PDB order). Declarations only (no layout change).
public:
#ifndef FABLE_RETAIL_VT_CTCANIMATINGOBJECT
    virtual void OnInitialActivate();                                    // slot 6, 0x007F90A0 (tail call to PlayDefaultAnimation)
#endif
#ifndef FABLE_RETAIL_VT_CTCANIMATINGOBJECT
    virtual void BulletTimeFrameUpdate();                                // slot 10, 0x007F8BD0 (the slot-9 FrameUpdate)
#endif
#endif // FABLE_RETAIL_CTCANIMATINGOBJECT_VSLOTS2
};
#endif
