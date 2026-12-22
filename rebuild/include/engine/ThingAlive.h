#ifndef FABLE_ENGINE_THINGALIVE_H
#define FABLE_ENGINE_THINGALIVE_H
#include "fable_compiler.h"
// Retail opt-in (Codex pass 17): original IS_THING_ALIVE<T>(const T&),
// FableWin instantiation 01CCA150 called by the donor IsRunnable.
#ifdef FABLE_RETAIL_IS_THING_ALIVE
#ifdef FABLE_RETAIL_IS_THING_DEAD_DECL_ONLY
// Retail opt-in (Codex pass22,row00927F30): original externally provided instantiation.
template<class T> bool FABLE_FASTCALL IS_THING_DEAD(const T&);
#else
#ifdef FABLE_RETAIL_COOKING_POT_MEAL_PASS29
template<class T> inline bool FABLE_FASTCALL IS_THING_DEAD(const T& thing) {
    if (thing != 0) {
        if (!thing->IsDead()) return false;
    }
    return true;
}
#else
template<class T> inline bool FABLE_FASTCALL IS_THING_DEAD(const T& thing) {return thing==0||thing->IsDead();}
#endif
#endif
#if defined(FABLE_RETAIL_IS_THING_ALIVE_NOINLINE) && defined(_MSC_VER)
// Per-TU opt-in (chunk 1021, row 0x0076D2F0 CTCEnemy::AreThingsEnemies): the same body kept out of line, as that TU calls the
// IS_THING_ALIVE<const CThingPlayerCreature*> COMDAT 0x0043DBF0 (`lea ecx,[esp+1Ch] ; call 0x0043DBF0`, 0x0076D3C2). The visible
// body tells VC7.1 the callee keeps no reference to the caller's pointer local, so its frame word is shared, as retail does.
template<class T> __declspec(noinline) bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing) {
#else
template<class T> inline bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing) {
#endif
    if(thing!=0) {
        if(!thing->IsDead()) return true;
    }
    return false;
}
#ifdef FABLE_RETAIL_ACTION_EVENT_SHOT_PASS30
// Dispatch calls 0x0040DCE0 here and expands the const-pointer specialization.
template<> inline
#if defined(_MSC_VER)
__declspec(noinline)
#endif
bool FABLE_FASTCALL IS_THING_ALIVE(CThing* const& thing)
{
    if (thing != 0) {
        if (!thing->IsDead()) return true;
    }
    return false;
}
#endif
#ifdef FABLE_RETAIL_DUMMY_VILLAGER_CREATURE_ALIVE_PASS32
// The second creature check in FrameUpdate calls the specialization at 004AB8F0.
class CThingAICreature;
template<class T> class CIntelligentPointer;
template<> bool FABLE_FASTCALL IS_THING_ALIVE(const CIntelligentPointer<CThingAICreature>& thing);
#endif
#ifdef FABLE_RETAIL_AI_SPEECH_CONST_ALIVE_PASS29
// The caller expands this instantiation at every use. Its creature-speaker
// instantiation also has an out-of-line call at 0x0098106a.
template<> FABLE_FORCEINLINE bool FABLE_FASTCALL IS_THING_ALIVE(const CIntelligentPointer<const CThing>& thing) {
    if (thing != 0) {
        if (!thing->IsDead()) return true;
    }
    return false;
}
#endif

#if defined(FABLE_RETAIL_IS_THING_ALIVE_THING_SPEED_OWNER) \
    || defined(FABLE_RETAIL_IS_THING_ALIVE_CONSTTHING_SPEED_OWNER) \
    || defined(FABLE_RETAIL_IS_THING_ALIVE_CREATUREBASE_SPEED_OWNER) \
    || defined(FABLE_RETAIL_IS_THING_ALIVE_PLAYERCREATURE_SPEED_OWNER) \
    || defined(FABLE_RETAIL_IS_THING_ALIVE_THINGPTR_SPEED_OWNER)
// Fidelity: scaffolding, not retail (size-pragma rule 2026-11-20). For a size-optimised row that calls the landed speed-mode owners
// THING 0x0040DCE0, CONSTTHING 0x00436380, CREATUREBASE 0x005C05C0, PLAYERCREATURE 0x0043DBD0 (21 bytes each) and
// THINGPTR 0x004CC340 (36 bytes): VC7.1 takes the mode of a template instance at the end of the TU, so the template's own copy there has
// the size form. Here the same body is an inline explicit specialization in the owner's mode: the copy is pick-any and equals the owner.
// The argument's class must be complete (THINGPTR: engine/CIntelligentPointer.h with _DEREFERENCE, _GET_ORIGINAL_CHAIN, _COMPARE_NULL_INT).
// Ends with optimize("", on): the row's own optimize pragma comes after this include.
#ifdef _MSC_VER
#pragma optimize("s", off)
#pragma optimize("ty", on)
#endif
#ifdef FABLE_RETAIL_IS_THING_ALIVE_THING_SPEED_OWNER
template<> inline
#if defined(_MSC_VER)
__declspec(noinline)
#endif
bool FABLE_FASTCALL IS_THING_ALIVE(CThing* const& thing) {
    if(thing!=0) {
        if(!thing->IsDead()) return true;
    }
    return false;
}
#endif
#ifdef FABLE_RETAIL_IS_THING_ALIVE_CONSTTHING_SPEED_OWNER
template<> inline
#if defined(_MSC_VER)
__declspec(noinline)
#endif
bool FABLE_FASTCALL IS_THING_ALIVE(const CThing* const& thing) {
    if(thing!=0) {
        if(!thing->IsDead()) return true;
    }
    return false;
}
#endif
#ifdef FABLE_RETAIL_IS_THING_ALIVE_CREATUREBASE_SPEED_OWNER
template<> inline
#if defined(_MSC_VER)
__declspec(noinline)
#endif
bool FABLE_FASTCALL IS_THING_ALIVE(CThingCreatureBase* const& thing) {
    if(thing!=0) {
        if(!thing->IsDead()) return true;
    }
    return false;
}
#endif
#ifdef FABLE_RETAIL_IS_THING_ALIVE_PLAYERCREATURE_SPEED_OWNER
template<> inline
#if defined(_MSC_VER)
__declspec(noinline)
#endif
bool FABLE_FASTCALL IS_THING_ALIVE(CThingPlayerCreature* const& thing) {
    if(thing!=0) {
        if(!thing->IsDead()) return true;
    }
    return false;
}
#endif
#ifdef FABLE_RETAIL_IS_THING_ALIVE_THINGPTR_SPEED_OWNER
template<> inline
#if defined(_MSC_VER)
__declspec(noinline)
#endif
bool FABLE_FASTCALL IS_THING_ALIVE(const CIntelligentPointer<CThing>& thing) {
    if(thing!=0) {
        if(!thing->IsDead()) return true;
    }
    return false;
}
#endif
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
#endif
#endif
