#ifndef FABLE_ENGINE_COPINIONPERSONALITYDEF_H
#define FABLE_ENGINE_COPINIONPERSONALITYDEF_H
// COpinionPersonalityDef / COpinionPersonalityTraits (acctC wfA1, row 0x00682810; new shared header). RTTI
// .?AVCOpinionPersonalityDef@@ single base CParentDefClassBase (ghidra_out/rtti_bases.tsv). Ego_r.pdb members (struct_layouts_egor.tsv,
// 92 bytes there): PersonalityTraits (COpinionPersonalityTraits*, an array indexed by EOpinion), AttitudeEnabledDefaultForNotNone,
// AttitudeEnabled (map<EOpinionAttitudeType,bool>), ToleranceToBeingHit. Retail offsets are 4 lower than Ego_r's (CParentDefClassBase is
// 0x39 bytes here): PersonalityTraits +0x3C (retail `mov edx,[edx+3Ch]`, 0x006833EA; landed TransformForcedOpinion 0x00681790 reads
// the same), ToleranceToBeingHit +0x54 (Ego_r +88). COpinionPersonalityTraits: Ego_r.pdb, nine floats, 36 bytes (landed 0x00681790
// model). The map is kept opaque (16 bytes, as Ego_r).
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CParentDefClassBase.h"
#ifdef FABLE_RETAIL_COPINIONPERSONALITYDEF_ATTITUDEMAP
// Opt-in (egod e07, row 0x00681E60 CTCCreatureOpinionOfHero::SetPersonalityOverride(long, bool)): AttitudeEnabled typed as the Ego_r / Ego_d
// std::map<EOpinionAttitudeType,bool> (retail STLport map, 12 bytes: the row reads its header node at +0x44 and walks it, 0x00681F4B) and
// EOpinionAttitudeType from the shared engine/EOpinionAttitudeType.h. The 4 bytes at +0x50 stay unmodelled (ToleranceToBeingHit +0x54 is retail-proven).
#include "stlport/fable_map.h"
#include "engine/EOpinionAttitudeType.h"                               // the shared full enum (Ego_r / Ego_d enumerators)
#endif
class COpinionPersonalityTraits {
public:
#ifdef FABLE_RETAIL_OPINION_TRAITS_CTOR
    COpinionPersonalityTraits();
#endif
    float BaseOffset;                                                    // +0x00
    float HeroStatScaling;                                               // +0x04
    float VillageOpinionScaling;                                         // +0x08
    float TimeScalingRunIn;                                              // +0x0c
    float TimeScalingRunOut;                                             // +0x10
    float PeakScalingIfPos;                                              // +0x14
    float PeakScalingIfNeg;                                              // +0x18
    float PersistScalingIfPos;                                           // +0x1c
    float PersistScalingIfNeg;                                           // +0x20
};
FABLE_STATIC_ASSERT_AT(25, sizeof(COpinionPersonalityTraits) == 0x24);
class COpinionPersonalityDef : public CParentDefClassBase {
public:
    COpinionPersonalityTraits* PersonalityTraits;                        // +0x3c
    bool          AttitudeEnabledDefaultForNotNone;                      // +0x40
#ifdef FABLE_RETAIL_COPINIONPERSONALITYDEF_RETAIL_SIZE
    // Opt-in (agent DEF, 2026-12-06, row 0x0045E7B9 COpinionPersonalityDef::Alloc): the retail size, 0x54 (Alloc `push 54h`; GetSizeofClass
    // 0x00456FB8 `push 54h ; pop eax`). AttitudeEnabled is the 12-byte retail STLport map (+0x44..+0x50, as FABLE_RETAIL_COPINIONPERSONALITYDEF_ATTITUDEMAP
    // says; Ego_r.pdb's map is 16 bytes, which the default branch copies) and ToleranceToBeingHit follows it at +0x50: operator= 0x0045E660 copies the
    // map at +0x44 (call 0x0045E694) then the dword `mov eax,[esi+50h] ; mov [ebx+50h],eax`; Transfer 0x0045E7CF transfers +0x3C, +0x40, +0x44
    // (the map, 0x0045EBFD) and last `add esi,50h` (CPersistContext::Transfer<float> 0x00431061, bound
    // ??$Transfer@M@CPersistContext@@QAEXAAM@Z in rebuild/oracles/reloc_bindings.tsv); CTCCreatureOpinionOfHero::GetToleranceToBeingHit 0x00681940 adds the
    // personality's `fadd dword ptr [esi+50h]` (the landed rows 0x00681940 / 0x00681980 / 0x00681E30 model it at +0x50). None of the
    // class's own functions (ctor 0x00456F71, dtor 0x00456FD8, operator=, Transfer) touches +0x54. Layout change behind this macro only; the default branches are unchanged. (Why the default gives 0x58: its opaque
    // AttitudeEnabled[0x10] is a byte array, so it starts at +0x41, not +0x44, and ToleranceToBeingHit lands at +0x54.)
#ifdef FABLE_RETAIL_COPINIONPERSONALITYDEF_ATTITUDEMAP
    std::map<EOpinionAttitudeType, bool> AttitudeEnabled;                // +0x44 (12 bytes)
#else
    unsigned char _pad_0x41[0x3];                                        // +0x41 (alignment of the map that follows)
    unsigned char AttitudeEnabled[0xc];                                  // +0x44 map<EOpinionAttitudeType,bool> (opaque, retail STLport 12 bytes)
#endif
    float         ToleranceToBeingHit;                                   // +0x50
#else
#ifdef FABLE_RETAIL_COPINIONPERSONALITYDEF_ATTITUDEMAP
    std::map<EOpinionAttitudeType, bool> AttitudeEnabled;                // +0x44
    unsigned char Unmodeled_0x50[0x4];                                   // +0x50 (not modelled)
#else
    unsigned char AttitudeEnabled[0x10];                                 // +0x44 map<EOpinionAttitudeType,bool> (opaque)
#endif
    float         ToleranceToBeingHit;                                   // +0x54
#endif
#ifdef FABLE_RETAIL_COPINIONPERSONALITYDEF_COPY_DECLS
    // Opt-in (NF337, 2026-11-24): declarations only, no layout change, for COpinionPersonalityDef::Copy 0x0045E65B, which tail-calls the out-of-line
    // operator= (retail `jmp` 0x0045E660). ?Copy@COpinionPersonalityDef@@UAEXPBVCDefClassBase@@@Z is the member the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at 0x0045E65B (slot 19; it overrides CDefClassBase::Copy: clang override probe, made-up-name
    // control fails); ??4COpinionPersonalityDef@@QAEABV0@ABV0@@Z (Ego_r.pdb + FableWin.pdb) is the operator= at 0x0045E660.
public:
    virtual void Copy(const CDefClassBase*);
    const COpinionPersonalityDef& operator=(const COpinionPersonalityDef&);
#endif
#ifdef FABLE_RETAIL_COPINIONPERSONALITYDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x0045E7B9 COpinionPersonalityDef::Alloc): the static allocator ?Alloc@COpinionPersonalityDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_COPINIONPERSONALITYDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x0045E7B9 COpinionPersonalityDef::Alloc): declarations only, no layout change. The out-of-line default
    // constructor 0x00456F71 (??0COpinionPersonalityDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; both PDBs' type records list it user-declared), and the
    // CDefClassBase pure-virtual overrides both PDBs' COpinionPersonalityDef records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names: ?Transfer@COpinionPersonalityDef@@UAEXAAVCPersistContext@@@Z 0x0045E7CF and
    // ?GetSizeofClass@COpinionPersonalityDef@@UAEKXZ 0x00456FB8. Copy is in FABLE_RETAIL_COPINIONPERSONALITYDEF_COPY_DECLS.
public:
    COpinionPersonalityDef();
    virtual void Transfer(CPersistContext&);
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_COPINIONPERSONALITYDEF_DTOR_DECL
    // Opt-in (rows 0x00456F71, 0x00456FD8): the written destructor ??1COpinionPersonalityDef@@UAE@XZ (Ego_r.pdb 0x0045F3D9, FableWin.pdb 0x0193E299), 0x00456FD8.
    // Declaration only; slot 0 is the base's.
public:
    virtual ~COpinionPersonalityDef();
#endif
};
FABLE_STATIC_ASSERT_AT(33, offsetof(COpinionPersonalityDef, PersonalityTraits) == 0x3c);
#ifdef FABLE_RETAIL_COPINIONPERSONALITYDEF_RETAIL_SIZE
FABLE_STATIC_ASSERT_AT(91, offsetof(COpinionPersonalityDef, AttitudeEnabled) == 0x44);
FABLE_STATIC_ASSERT_AT(92, offsetof(COpinionPersonalityDef, ToleranceToBeingHit) == 0x50);
FABLE_STATIC_ASSERT_AT(93, sizeof(COpinionPersonalityDef) == 0x54);
#else
FABLE_STATIC_ASSERT_AT(34, offsetof(COpinionPersonalityDef, ToleranceToBeingHit) == 0x54);
#endif
#endif
