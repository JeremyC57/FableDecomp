#ifndef FABLE_ENGINE_CREACTIONFREQUENCYTRAITSARRAY_H
#define FABLE_ENGINE_CREACTIONFREQUENCYTRAITSARRAY_H
#ifdef FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#include "engine/CReactionFrequencyTraits.h"
#include "engine/CPersistTraits.h"
class CReactionFrequencyTraitsArray {
public:
    CReactionFrequencyTraits* LowHigh[2][79];
#ifdef FABLE_RETAIL_CREACTIONFREQUENCYTRAITSARRAY_CTOR
    // Opt-in (agent DEF12, 2026-12-06, row 0x00679560 COpinionReactionManagerDef::COpinionReactionManagerDef): declarations only, no layout change.
    // Both PDBs (Ego_r + FableWin) mark the default ctor and the dtor user-declared (public). The ctor is inline: retail 0x00679560 expands it as
    // `lea ecx,[esi+0ACh] ; xor eax,eax ; mov [ecx+eax*4],ebx ; mov [ecx+eax*4+13Ch],ebx ; inc eax ; cmp eax,4Fh ; jb` (unsigned index). The dtor
    // is out of line: ??1CReactionFrequencyTraitsArray@@QAE@XZ 0x00677810 (Ego_r line records: opinion_reaction_manager_def.cpp 24-30; LF17_RFTRAITS_1:
    // 0x0067A520 is ~CPersistTraits<CReactionFrequencyTraitsArray>, below).
    // (Header granted to agent DEF13, BRIEF_DEF13; the size assert below is pinned at its pre-opt-in line 15.)
    CReactionFrequencyTraitsArray() { for (unsigned long i = 0; i < 79; ++i) { LowHigh[0][i] = 0; LowHigh[1][i] = 0; } }
    ~CReactionFrequencyTraitsArray();                                    // 0x00677810
#endif
};
template<> class CPersistTraits<CReactionFrequencyTraitsArray> {
public:
    CReactionFrequencyTraitsArray DefaultVal;
#ifdef FABLE_RETAIL_CPERSISTTRAITS_REACTIONFREQUENCYTRAITSARRAY_DTOR
    // Opt-in (LF17_RFTRAITS_1, rows 0x00677810 / 0x0067A520 / 0x0067B820): Ego_r.pdb / FableWin.pdb ??1?$CPersistTraits@VCReactionFrequencyTraitsArray@@@@QAE@XZ,
    // user-declared (TPI compgen=0 in both PDBs, as for all 200 CPersistTraits<T> in Ego_r: the family's empty in-class destructor, cf. the primary
    // template's FABLE_RETAIL_CPERSISTTRAITS_EMPTY_DTOR). Ego_r proc 38 of opinion_reaction_manager_def.obj, line record opinion_reaction_manager_def.hpp
    // line 81: a header body, so a pick-any COMDAT (retail 0x0067A520, emitted by the 0x00677810 unit). No layout change.
    // Nested DECL_ONLY (caller 0x0067B820 only; recorded divergence): retail's Transfer calls this destructor out of line on both exit paths, but
    // VC7.1 inlines every header form of it that was tried (in-class, out-of-class inline, after the instantiation, /Ob1, with the array destructor
    // inline or same-unit), so the caller sees a declaration (as FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY does for STLport's map).
#ifdef FABLE_RETAIL_CPERSISTTRAITS_REACTIONFREQUENCYTRAITSARRAY_DTOR_DECL_ONLY
    ~CPersistTraits();                                                   // 0x0067A520 (caller 0x0067B820: declaration, called out of line)
#else
    ~CPersistTraits() {}                                                 // 0x0067A520
#endif
#endif
    void TransferIn(CPersistContext& persist_context, CStringParser& parser, CReactionFrequencyTraitsArray& val);
#ifdef FABLE_RETAIL_CPERSISTTRAITS_REACTIONFREQUENCYTRAITSARRAY_BINARY
    // Opt-in (agent DEF16, 2026-12-06, row 0x0067B820 CPersistContext::Transfer<CReactionFrequencyTraitsArray>): declarations only, no layout
    // change. Ego_r.pdb + FableWin.pdb ?TransferBinaryIn@?$CPersistTraits@VCReactionFrequencyTraitsArray@@@@QAEXAAVCMemoryDataInputStream@@AAV..@Z
    // (0x006778A0) and ?TransferBinaryOut@..@@QAEXAAVCDataOutputStream@@ABV..@Z (0x00677840), both called out of line by retail 0x0067B820.
    void TransferBinaryIn(CMemoryDataInputStream& stream, CReactionFrequencyTraitsArray& val);
    void TransferBinaryOut(CDataOutputStream& stream, const CReactionFrequencyTraitsArray& val);
#endif
};
FABLE_STATIC_ASSERT_AT(15, sizeof(CReactionFrequencyTraitsArray) == 0x278);
#endif
#endif
