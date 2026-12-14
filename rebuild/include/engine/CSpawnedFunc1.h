#ifndef FABLE_ENGINE_CSPAWNEDFUNC1_H
#define FABLE_ENGINE_CSPAWNEDFUNC1_H
// Retail model (hand-written 2026-10-30, class-model migration wave 5; opt-in FABLE_RETAIL_SUSPENDABLE_PROCESS):
// template <class T, class P1> CSpawnedFunc1 : CSpawnedFuncBase, the thread object for a `void (T::*)(P1)` member with one
// stored argument. No RTTI; one vtable per instantiation, the same 7-slot shape as CSpawnedFunc<T> (slot 4
// SuspendableProcess `(PClass->*Func)(Par1)`). Layout (Ego_r.pdb CSpawnedFunc1<NScript::CQ_BountyHuntScript,CScriptThing>,
// 0x48): Func +0x34, PClass +0x38, Par1 +0x3C (by value). Spellings: Ego_r.pdb / FableWin.pdb ??0?$CSpawnedFunc1@V<T>@V<P1>@@
// QAE@ABVCCharString@@KPAV<T>@P8<T>@AEXV<P1>@Z<P1>@Z (ctor: name, id, class, func, by-value argument); the template's own
// class key is V. The ctor is __forceinline, as CSpawnedFunc<T>'s (engine/CSpawnedFunc.h: why, and what is unproven).
// The dtor is the implicit one.
#ifndef FABLE_RETAIL_SUSPENDABLE_PROCESS
#error engine/CSpawnedFunc1.h is the retail model: define FABLE_RETAIL_SUSPENDABLE_PROCESS before including it
#else
#include "fable_compiler.h"                      // FABLE_FORCEINLINE (FABLE_SPAWNEDFUNC_INLINE below)
#include "engine/CSpawnedFuncBase.h"
#if defined(_MSC_VER)
#define FABLE_SPAWNEDFUNC_INLINE FABLE_FORCEINLINE
#else
#define FABLE_SPAWNEDFUNC_INLINE inline
#endif
template <class T, class P1> class CSpawnedFunc1 : public CSpawnedFuncBase {
public:
#ifdef FABLE_RETAIL_CSPAWNEDFUNC1_ORIGINAL_ACCESS
    typedef void (T::*TSpawnedFunction)(P1);
#endif
    FABLE_SPAWNEDFUNC_INLINE CSpawnedFunc1(const CCharString& name, unsigned long id, T* pclass, void (T::*func)(P1), P1 par1)
        : CSpawnedFuncBase(name, id), Func(func), PClass(pclass), Par1(par1) { }
#ifdef FABLE_RETAIL_CSPAWNEDFUNC1_CALL_PROCESS_PASS33
    // Shared slot 4 has its own 00DA77F0 owner. It expands the argument copy.
    virtual void SuspendableProcess();
#else
    virtual void SuspendableProcess() { (PClass->*Func)(Par1); StopRunning = true; }   // slot 4 (retail: the call, then StopRunning)
#endif
#ifdef FABLE_RETAIL_CSPAWNEDFUNC1_ORIGINAL_ACCESS
protected:
#endif
    void (T::*Func)(P1);                                                 // +0x34
    T* PClass;                                                           // +0x38
    P1 Par1;                                                             // +0x3C
};
#ifdef FABLE_RETAIL_GRAVEYARD_SKELETON_SPAWN_PASS31
// Inline-budget: the nested Par1 copy is called in retail, while the outgoing argument copy expands.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CQ_OpeningGraveyardSecretPassageScript,CScriptThing>::CSpawnedFunc1(const CCharString& name, unsigned long id, NScript::CQ_OpeningGraveyardSecretPassageScript* pclass, void (NScript::CQ_OpeningGraveyardSecretPassageScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name,id), Func(func), PClass(pclass), Par1(par1) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#endif
#endif // FABLE_RETAIL_SUSPENDABLE_PROCESS
#ifdef FABLE_RETAIL_BATTLE_MINION_MEMBERS
// Inline-budget: the constructor copies its script-thing argument at one level of expansion.
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
template<>
FABLE_FORCEINLINE CSpawnedFunc1<NScript::CQ_EndGameFocalSitesScript,CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CQ_EndGameFocalSitesScript* pclass,
    void (NScript::CQ_EndGameFocalSitesScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name,id), Func(func), PClass(pclass), Par1(par1) {}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#endif

#endif // FABLE_ENGINE_CSPAWNEDFUNC1_H
