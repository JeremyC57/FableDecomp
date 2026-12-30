#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTHITBASE_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTHITBASE_H
// NEntityEvents::CEventHitBase (new, chunk 767): RTTI .?AVCEventHitBase@NEntityEvents@@, vtable 0x01272344 (slot 3 GetLifeTime
// 0x00810E50, landed). Ego_r.pdb struct_layouts_egor.tsv: CEventBase { vptr +0, WorldFrame +4 } (8 bytes), CEventHitBase adds
// CCountedPointer<CHitParameters> PHitParams at +8 (16 bytes). Only what rows use is modelled; no virtual overrides beyond the dtor.
// Name set (Ego_r.pdb, donor order IsFlourish .. GetHitParams .. GetPHitBy / GetPWeaponUsed = retail 0x00810FC0 / 0x00810FD0):
//   ?GetPHitBy@CEventHitBase@NEntityEvents@@QBEPAVCThing@@XZ, ?GetPWeaponUsed@CEventHitBase@NEntityEvents@@QBEPAVCThing@@XZ.
#include "rebuild_abi.h"
#include "engine/CCountedPointer.h"
#include "engine/CHitParameters.h"
#ifdef FABLE_RETAIL_NENTITYEVENTS_BASE_ORIGINAL_PASS26
#include "engine/NEntityEvents_EEventType.h"
class CTCEntityEvents;
#endif
class CThing;
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#include "engine/NEntityEvents_EEventType.h"
class CTCEntityEvents;
#endif
#ifdef FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_VSLOTS
class CTCEntityEvents;
#endif
namespace NEntityEvents {
#if defined(FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_VSLOTS3) && !defined(FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION)
// agentFAM05 (2026-11-11): the event type GetType returns (mangled W4EEventType@NEntityEvents@@; the enumerators are not in the name sets, so the
// rows write the retail values as casts). Under the Codex pass 21 opt-in the full enum comes from engine/NEntityEvents_EEventType.h instead.
enum EEventType { };
#endif // FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_VSLOTS3
#ifdef FABLE_RETAIL_CEVENTHITBASE_CANONICAL_BASE
// LF12 opt-in (link-first, kit LF12_GETEVENT_2; rows 0x008D47A0 / 0x008D4840 / 0x008D0FB0): NEntityEvents::CEventBase from the canonical
// event header engine/NEntityEvents_CEventCreatureCharging.h (Ego_r.pdb: vptr +0, WorldFrame +4 public; slots 0..4 of retail vtable
// 0x0124F2C4), in place of the CEventBase models below, so the CTCEntityEvents::GetEvent body (GetType, slot 1) and the frame filters
// (WorldFrame) compile on one CEventBase. It comes before the Codex pass 26 branch, so a unit that sets both takes this one. Declares
// no out-of-line member; no layout change to CEventHitBase.
}
#include "engine/NEntityEvents_CEventCreatureCharging.h"
namespace NEntityEvents {
#elif defined(FABLE_RETAIL_NENTITYEVENTS_BASE_ORIGINAL_PASS26)
#ifdef FABLE_RETAIL_COMBAT_DIALOGUE_EVENTS_PASS32
 // The expression and hit events share the original CEventBase in this translation unit.
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED
#endif
class CEventBase {public:
#ifdef FABLE_RETAIL_VILLAGER_INTERACTION_EVENT
 // Original constructor initializes WorldFrame. Frame reads in 00981410 address +4.
 CEventBase() : WorldFrame(0) {}
 long GetWorldFrame() const { return WorldFrame; }
#else
 CEventBase();
#endif
#ifdef FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_INLINE_DTOR // retail opt-in: 0x00811BE0 and 0x009825C0 have the empty destructor expanded (class table 0x0124F2C4)
 virtual ~CEventBase() {}
#else
 virtual ~CEventBase();
#endif
 virtual EEventType GetType()const=0;
 virtual void OnAdd(const ::CTCEntityEvents&);
 virtual long GetLifeTime()const;virtual bool IsReadyToDie()const;
protected:long WorldFrame;
};
#elif defined(FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION)
class CEventBase {public:
 CEventBase():WorldFrame(0){} virtual ~CEventBase(){}
 virtual EEventType GetType()const=0;
 virtual void OnAdd(const CTCEntityEvents&);
 virtual long GetLifeTime()const;virtual bool IsReadyToDie()const;
protected:long WorldFrame;
};
#else
class CEventBase {
public:
    virtual ~CEventBase();                               // slot 0
    long WorldFrame;                                     // +0x04
#ifdef FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_VSLOTS
    // agentFAM03 fix14 (2026-11-11): retail virtuals of CEventBase, declaration only (no layout change; the vtable exists). Slots
    // from the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings from the Ego_r / FableWin name sets.
    virtual void OnAdd(const ::CTCEntityEvents&);        // slot 2, 0x0057A4FC
    virtual bool IsReadyToDie() const;                   // slot 4, 0x0057A4FF
#endif
#ifdef FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_VSLOTS3
// agentFAM05 (2026-11-11): retail virtuals of CEventBase the declarations above lack, declaration only (no layout change; the vtable exists). Slots
// from the TLC vtable 0x0124F2C4 (agentFAM03 proof, re-verified by agentFAM05): slot 1 is _purecall (each event's GetType),
// slot 3 0x00810E60; spellings from the Ego_r / FableWin name sets.
    virtual EEventType GetType() const = 0;              // slot 1, _purecall
    virtual long GetLifeTime() const;                    // slot 3, 0x00810E60
#endif // FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_VSLOTS3
};
#endif
class CEventHitBase : public CEventBase {
public:
    virtual ~CEventHitBase();                            // slot 0
#ifdef FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_CTOR
    // Opt-in (row 0x00811830): Ego_r.pdb / FableWin.pdb ??0CEventHitBase@NEntityEvents@@QAE@ABVCHitParameters@@@Z, out of line in retail.
    CEventHitBase(const CHitParameters& hit_params);     // 0x00811760
#endif
    CThing* GetPHitBy() const;                           // 0x00810FC0 PHitParams->PThingHitting
    CThing* GetPWeaponUsed() const;                      // 0x00810FD0 PHitParams->PWeapon
#ifdef FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_HITFLAGS
    // LF5 opt-in (link-first, rows 0x00810F00 / 0x00810F10): Ego_r.pdb 0x00807020 / 0x00807030 + FableWin.pdb 0x025A7CE0 / 0x025A7D10
    // ?IsKnockDown@ / ?IsDecapitate@CEventHitBase@NEntityEvents@@QBE_NXZ, out of line in retail (`mov eax,[ecx+8] ; mov al,[eax+1Ah|1Bh] ;
    // ret`: the hit parameters' KnockDown / Decapitate). The landed callers 0x0094E480 / 0x00970190 bind IsKnockDown. Declarations only.
    bool IsKnockDown() const;                            // 0x00810F00
    bool IsDecapitate() const;                           // 0x00810F10
#endif
#ifdef FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_GETHITPARAMS
    // wf18 row 0x0094F180: Ego_r ?GetHitParams@CEventHitBase@NEntityEvents@@QBEABVCHitParameters@@XZ, out of line in retail (0x00810F40).
    const CHitParameters& GetHitParams() const;                    // 0x00810F40
#endif
#ifdef FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_VSLOTS3
// agentFAM05 (2026-11-11): the retail virtual of CEventHitBase this declaration lacks, declaration only (no layout change). Slot 5 of the TLC vtable
// 0x01272344 (agentFAM03 proof, re-verified by agentFAM05); spelling from the Ego_r / FableWin name sets.
    virtual bool IsFlourish() const;                     // slot 5, 0x00810EF0
#endif // FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_VSLOTS3
#ifdef FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_GETLIFETIME
    // Add-only opt-in (row 0x00811830): the class's own GetLifeTime, ?GetLifeTime@CEventHitBase@NEntityEvents@@UBEJXZ in both PDBs, slot 3 of the class
    // table 0x01272344. Declaration only. It takes slot 3 where CEventBase declares its five virtual functions in order (FABLE_RETAIL_NENTITYEVENTS_BASE_ORIGINAL_PASS26).
    virtual long GetLifeTime() const;                    // 0x00810E50
#endif
#if defined(FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_ISFLOURISH) && !defined(FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_VSLOTS3)
    // Add-only opt-in (row 0x00811830): the declaration of IsFlourish without the CEventBase of the opt-in above; both PDBs. Declaration only.
    virtual bool IsFlourish() const;                     // slot 5, 0x00810EF0
#endif
    CCountedPointer<CHitParameters> PHitParams;          // +0x08
#ifdef FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_GETBUILDUPTIME_ONE
    float GetBuildupTime() const;        // opt-in (row 0x00810F30): both PDBs, 0x00810F30. Declaration only.
#endif
};
} // namespace NEntityEvents
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTHITBASE_H
