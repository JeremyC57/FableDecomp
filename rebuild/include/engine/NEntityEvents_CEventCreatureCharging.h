#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTCREATURECHARGING_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTCREATURECHARGING_H
// NEntityEvents::CEventCreatureCharging (new, chunk 2034, row 0x0097BDA0 CAIStateGroup_ScorpionKing::UpdateCombat): RTTI
// .?AVCEventCreatureCharging@NEntityEvents@@ (vtable 0x012989D4) : NEntityEvents::CEventBase, no members of its own (Ego_r.pdb /
// FableWin.pdb list none; retail `push 8 ; call operator new`, 0x0097C2F6). Names: Ego_r.pdb / FableWin.pdb
// ??0CEventCreatureCharging@NEntityEvents@@QAE@XZ (inline: retail expands it after the null test, `mov [eax+4],0 ; mov [eax],012989D4h`,
// 0x0097C304, the CEventBase vtable store dead), ??1CEventCreatureCharging@NEntityEvents@@UAE@XZ and
// ?GetType@CEventCreatureCharging@NEntityEvents@@UBE?AW4EEventType@2@XZ. CEventBase (Ego_r.pdb: vptr +0, WorldFrame +4) with the inline
// ??0CEventBase@NEntityEvents@@QAE@XZ (FableWin.pdb) clearing WorldFrame (the same `mov [esi+4],0` in the out-of-line
// CEventTriggered ctor 0x0083CF29); slots 0..4 as engine/NEntityEvents_CEventExpressionPerformedTo.h (chunk 2015) declares them.
#include "rebuild_abi.h"
class CTCEntityEvents;
namespace NEntityEvents {
enum EEventType;                                                         // MS forward enum
#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED
#ifdef FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
// Fidelity: row device, not retail (kit LF2_CHARGING_1). VC7.1 compiles a class's implicit deleting destructor under the optimise state
// at the class definition. Retail's 0x0097BDA0 unit emitted a speed-form ??_GCEventBase that the linker dropped for the home 0x0057A502
// (29 bytes, `pop ecx`, a size-mode unit). This region makes our copy that home's body (comdat_cmp IDENTICAL), so the link-first gate
// holds. It covers CEventBase only: ??_GCEventCreatureCharging 0x0097C740 keeps the speed form (`add esp,4`), as retail has it.
#pragma optimize("s", on)
#endif
class CEventBase {
public:
    CEventBase() : WorldFrame(0) { }
    virtual ~CEventBase();                                               // slot 0
#ifdef FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
    virtual EEventType GetType() const = 0;                              // slot 1: retail vtable 0x0124F2C4 slot 1 is _purecall 0x00BFEA08
#else
    virtual EEventType GetType() const;                                  // slot 1
#endif
    virtual void OnAdd(const CTCEntityEvents& events);                   // slot 2
    virtual long GetLifeTime() const;                                    // slot 3
    virtual bool IsReadyToDie() const;                                   // slot 4
    long WorldFrame;                                                     // +0x04
};
#ifdef FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#pragma optimize("", on)
#endif
#endif
class CEventCreatureCharging : public CEventBase {
public:
    CEventCreatureCharging() { }
    virtual ~CEventCreatureCharging();
    virtual EEventType GetType() const;
};
} // namespace NEntityEvents
FABLE_STATIC_ASSERT_AT(35, sizeof(NEntityEvents::CEventCreatureCharging) == 8);   // pinned at its HEAD line (kit LF2_CHARGING_1)
#ifdef FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
// Opt-in (row 0x0097BDA0, kit LF2_CHARGING_1): both destructors inline and empty, as retail has them. The deleting destructor
// 0x0097C740 (??_GCEventCreatureCharging@NEntityEvents@@UAEPAXI@Z, 31 bytes) only stores the CEventBase vtable 0x0124F2C4 and frees the
// object; it calls no ~CEventCreatureCharging / ~CEventBase. These are inline definitions of the destructors the class declares. The
// includer must take CEventBase from this header (FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED not set before it), as 0x0097BDA0 and
// 0x0057A502 do. The includer's own optimize pragmas are reset by the region above (`optimize("", on)`), so a size-mode includer
// restates its pragma after the include.
inline NEntityEvents::CEventBase::~CEventBase() { }
inline NEntityEvents::CEventCreatureCharging::~CEventCreatureCharging() { }
#endif
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTCREATURECHARGING_H
