#ifndef FABLE_ENGINE_NANIMATIONEVENTS_CMANAGER_H
#define FABLE_ENGINE_NANIMATIONEVENTS_CMANAGER_H
// NEW shared header (AUTH22, 2026-11-22; first user row 0x0066B370 CTCSoundPlayer::PlayAllSoundEvents).
// NAnimationEvents::CManager, Ego_d.pdb TPI: a polymorphic class (vfptr +0x00) with the private members MeshDataBank +0x04 and
// EventSymbolMap +0x08 (CSymbolMap), then AnimToExtraEventsMap, DifferentToSavedCopy, UseEmbeddedEvents (not modelled: their retail
// offsets are unproven; the debug class is 88 bytes with a Dinkumware map). Only what the first user needs:
//  - ?GetEventSymbolMap@CManager@NAnimationEvents@@QBEABVCSymbolMap@@XZ (FableWin.pdb), inline in retail (0x0066B73D `add ecx,8`);
//  - ?GetAnimEventsBetweenTimes@CManager@NAnimationEvents@@QBE_NKAAV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@MM@Z
//    (Ego_r.pdb / FableWin.pdb), out of line in retail at 0x006F99B0;
//  - the free ?GetSoundEventManager@NAnimationEvents@@YIAAVCManager@1@XZ (Ego_r 0x0071E740), retail 0x006F90C0.
// The vfptr is modelled as a data word (no virtual is called through this header yet). Needs FABLE_RETAIL_CSYMBOLMAP for the member's type.
#include "rebuild_abi.h"
#include "engine/CSymbolMap.h"
#include "engine/CSmallVector.h"
#include "engine/NAnimationEvents_CEvent.h"
#ifdef FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#include "engine/CVectorMap.h"
#endif
#ifdef FABLE_RETAIL_NANIMATIONEVENTS_EVENTMANAGERS_INLINE
#include "engine/CCountedPointer.h"
#endif
class CMeshDataBank;
namespace NAnimationEvents {
class CManager {
public:
#ifdef FABLE_RETAIL_NANIMATIONEVENTS_CMANAGER_CONSTRUCTOR
    // Opt-in (row 0x006FAA90 InitialiseManagers, which has it inline twice): FableWin.pdb ??0CManager@NAnimationEvents@@QAE@ABVCMeshDataBank@@ABVCWideString@@_N@Z.
    // Needs the full layout (FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29) and the virtual GetEvents (FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33).
    CManager(const CMeshDataBank& bank, const CWideString& event_symbols_path, bool use_embedded_events)
        : MeshDataBank(&bank), DifferentToSavedCopy(false), UseEmbeddedEvents(use_embedded_events)
    {
        EventSymbolMap.LoadFromFile(event_symbols_path);
    }
#endif
#ifdef FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29
    bool AnimHasEvent(unsigned long,const CCharString&) const;
    float GetEventTimeInSeconds(unsigned long,const CCharString&) const;
    void GetEventNames(unsigned long,std::vector<CCharString>&) const;
#endif
    const CSymbolMap& GetEventSymbolMap() const { return EventSymbolMap; }
#ifdef FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
    bool Load(const CWideString& animation_events_save_path);
    void AddEventToAnim(unsigned long,const CEvent&);
    bool EventExists(long,const CEvent&) const;
#endif
    bool GetAnimEventsBetweenTimes(unsigned long anim, CSmallVector<CEvent, 32>& events, float start_time, float end_time) const;   // 0x006F99B0
private:
#ifdef FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33
    // Ego_r 0071E860, 0071F6A0 and 0071F810. The virtual declaration
    // supplies the primary vptr that occupies word zero in the flat model.
    typedef std::vector<std::pair<CCharString,float> > Events;
    void GetEmbeddedEvents(unsigned long, Events&) const;
    void GetExtraEvents(unsigned long, Events&) const;
#ifdef FABLE_RETAIL_NANIMATIONEVENTS_CMANAGER_EVENT_NAMES
    // Nested opt-in (B6, rows 0x006F9B20, 0x006F9240 and 0x006F9AC0): Ego_r.pdb and FableWin.pdb, both private. Declarations only.
    void GetEmbeddedEventNames(unsigned long, std::vector<CCharString>&) const;   // 0x006F9240
    void GetExtraEventNames(unsigned long, std::vector<CCharString>&) const;      // 0x006F9AC0
#endif
    const CSmallVector<CEvent,32>* GetPExtraAnimEvents(unsigned long anim) const
    {
        CVectorMap<unsigned long,CSmallVector<CEvent,32> >::const_iterator it = AnimToExtraEventsMap.Find(anim);
        return it == AnimToExtraEventsMap.end() ? 0 : &it->second;
    }
public:
    virtual void GetEvents(unsigned long, Events&) const;
private:
#else
    void*                __vfptr;                                        // +0x00
#endif
    const CMeshDataBank* MeshDataBank;                                   // +0x04
#ifdef FABLE_RETAIL_NANIMATIONEVENTS_CMANAGER_ANIMHASEVENT_PARTS
    // Opt-in (rows 0x006F9720 AnimHasEvent, 0x006F9790 GetEventTimeInSeconds): both PDBs, private. Declarations only.
    bool AnimHasExtraEvent(unsigned long animation, const CCharString& event) const;      // 0x006F9640
    bool AnimHasEmbeddedEvent(unsigned long animation, const CCharString& event) const;   // 0x006F90D0
    float GetEmbeddedEventTime(unsigned long animation, const CCharString& event) const;  // 0x006F9130
    float GetExtraEventTime(unsigned long animation, const CCharString& event) const;     // 0x006F96C0
#endif
    CSymbolMap           EventSymbolMap;                                 // +0x08
#ifdef FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
    CVectorMap<unsigned long,CSmallVector<CEvent,32> > AnimToExtraEventsMap;
    bool DifferentToSavedCopy;
    bool UseEmbeddedEvents;
    void LoadBinary(const CWideString&);
    void SaveBinary(const CWideString&);
#endif
};
#ifdef FABLE_RETAIL_NANIMATIONEVENTS_EVENTMANAGERS_INLINE
// LF1 opt-in (link-first, rule 3 pilot homes 16 / 17 of 20, homes 0x006F90B0 / 0x006F90C0): Ego_r.pdb 0x0071E730 / 0x0071E740 + FableWin.pdb
// 0x023FAC20 / 0x023FAC40 ?Get{Game,Sound}EventManager@NAnimationEvents@@YIAAVCManager@1@XZ, inline in retail (SaveAnimationEvents
// 0x006F9EE0 and 0x006FABF0 read the counted pointers' object words in place) with one out-of-line copy each, which the homes emit as
// pick-any COMDATs. The counted-pointer globals: Ego_r.pdb 0x01010F40 / 0x01010F50 + FableWin.pdb 0x03FF2FD0 / 0x03FF3000 dynamic initializers
// for 'PGameEventManager' / 'PSoundEventManager', and Ego_d ?P{Game,Sound}EventManager@NAnimationEvents@@3V?$CCountedPointer@VCManager@NAnimationEvents@@@@A.
extern CCountedPointer<CManager> PGameEventManager;                      // 0x013BABB4
extern CCountedPointer<CManager> PSoundEventManager;                     // 0x013BABBC
inline CManager& FABLE_FASTCALL GetGameEventManager() { return *PGameEventManager; }     // 0x006F90B0
inline CManager& FABLE_FASTCALL GetSoundEventManager() { return *PSoundEventManager; }   // 0x006F90C0
#else
#ifdef FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29
CManager& FABLE_FASTCALL GetGameEventManager();
#endif
CManager& FABLE_FASTCALL GetSoundEventManager();                         // 0x006F90C0
#endif
}
#endif // FABLE_ENGINE_NANIMATIONEVENTS_CMANAGER_H
