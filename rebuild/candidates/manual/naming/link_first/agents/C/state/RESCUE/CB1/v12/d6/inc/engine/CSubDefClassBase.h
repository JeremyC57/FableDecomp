#ifndef FABLE_ENGINE_CSUBDEFCLASSBASE_H
#define FABLE_ENGINE_CSUBDEFCLASSBASE_H
// Retail model (hand-written 2026-10-29, wave 1 class-model migration). RTTI .?AVCSubDefClassBase@@ : CDefClassBase
// (ghidra_out/rtti_bases.tsv); vtable 0x01231D54 = CDefClassBase's 25 slots with only slot 0 replaced (scalar deleting dtor
// 0x0044F620; slots 1..24 identical to 0x01230BCC, 18..20 _purecall). No members of its own: 0x25 bytes like its packed base
// (Ego_r.pdb 0x25; see engine/CDefClassBase.h for the pack(1) evidence). Ctor 0x0044C0C0
// (??0CSubDefClassBase@@QAE@XZ, bound in rebuild/oracles/reloc_bindings.tsv). Dtor: Ego_r.pdb and FableWin.pdb both mark
// ~CSubDefClassBase `public virtual compiler-generated` (TPI 0xB319 / 0xCA72 field lists), so by default the class declares none: the
// implicit one, virtual through CDefClassBase (owner R1; Q49-1 / Q50-1). The scalar deleting dtor is 0x0044F620.
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#error engine/CSubDefClassBase.h is the retail def model: define FABLE_RETAIL_DEF_CLASS_BASE before including it
#else
#include "rebuild_abi.h"
#include "engine/CDefClassBase.h"

class CSubDefClassBase : public CDefClassBase {
public:
#ifdef FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE
    // Opt-in (agentNF5, 2026-11-10, row 0x00F336F0 CConversation::CConversation): that TU expands this ctor (its vtable store is
    // dead under CConversation's and drops out) around an out-of-line CDefClassBase ctor call (0x0042D9E0; pair with
    // FABLE_RETAIL_DEF_CLASS_BASE_CTOR_DECL). The out-of-line copy is 0x0044C0C0.
    CSubDefClassBase() { }
#else
    CSubDefClassBase();                                                  // 0x0044C0C0
#endif
#ifdef FABLE_RETAIL_CSUBDEFCLASSBASE_COPY_FORCEINLINE
    // Inline-budget opt-in (rows 0x004EB864, 0x004EDC9B, 0x004663E7 and the _Construct rows 0x004EAC30, 0x004EAF7E, 0x004E9C39): the body of the compiler's own
    // copy constructor, forced. In a unit compiled for size VC7.1 calls it, where Fable.exe calls ??0CDefClassBase@@QAE@ABV0@@Z 0x0046644C in place.
    FABLE_FORCEINLINE CSubDefClassBase(const CSubDefClassBase& other) : CDefClassBase(other) { }
#endif
#if defined(FABLE_RETAIL_CSUBDEFCLASSBASE_DECLARED_DTOR) && !defined(FABLE_RETAIL_CSUBDEFCLASSBASE_IMPLICIT_DTOR)
    // Keep-declared opt-out (Q50-1): the old user-declared inline dtor. NOT the retail model (both PDBs: compiler-generated); listed debt.
    // Defined only in rows that match only with it (with the implicit dtor VC7.1 swaps two independent loads in their leaf), each to be
    // re-ported under the implicit dtor: 0x00682810, 0x00603000, 0x00680050, 0x007CCF50 (DEF51 includer census).
    virtual ~CSubDefClassBase() { }                                      // slot 0  0x0044F620 (scalar deleting; inline dtor)
#endif
    // FABLE_RETAIL_CSUBDEFCLASSBASE_IMPLICIT_DTOR (DEF49's opt-in, row 0x00454647) is the default now and has no effect.
};
FABLE_STATIC_ASSERT_AT(27, sizeof(CSubDefClassBase) == 0x25);

#endif // FABLE_RETAIL_DEF_CLASS_BASE
#endif // FABLE_ENGINE_CSUBDEFCLASSBASE_H
