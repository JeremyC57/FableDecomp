#ifndef FABLE_ENGINE_CSKYDEF_H
#define FABLE_ENGINE_CSKYDEF_H
// New header (chunk 2048, row 0x00B64550 CEngineSkyRenderer::RenderSunFlare): the retail CSkyDef members RenderSunFlare reads. Ego_r.pdb
// layout (struct_layouts_egor.tsv) less 4 (the retail CDefClassBase is 0x25 packed, so CParentDefClassBase-derived members start at 0x3C, as
// CLensFlareElementDef's Radius): SunRadius +0x3C .. TwinkleMax +0x70, FlareElements (STLport vector, 12 bytes) +0x74. Retail evidence:
// RenderSunFlare reads FlareElements' start / finish +0x74 / +0x78 (stride 0x4C = sizeof CLensFlareElementDef), SunFlareRadius +0x4C,
// SunFlareTexture +0x50.
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#error engine/CSkyDef.h is the retail def model: define FABLE_RETAIL_DEF_CLASS_BASE before including it
#else
#include "stlport/fable_containers.h"
#include "rebuild_abi.h"
#include "engine/CParentDefClassBase.h"
#include "engine/CLensFlareElementDef.h"
class CSkyDef : public CParentDefClassBase {
public:
    long  SunRadius;                                                     // +0x3C
    long  SunTexture;                                                    // +0x40
    long  MoonRadius;                                                    // +0x44
    long  MoonTexture;                                                   // +0x48
    long  SunFlareRadius;                                                // +0x4C
    long  SunFlareTexture;                                               // +0x50
    long  StarTexture;                                                   // +0x54
    long  StarChartTextureSize;                                          // +0x58
    float StarSize;                                                      // +0x5C
    long  StarChartFilter;                                               // +0x60
    long  TwinkleInterval;                                               // +0x64
    float TwinkleSpeed;                                                  // +0x68
    float TwinkleMin;                                                    // +0x6C
    float TwinkleMax;                                                    // +0x70
    std::vector<CLensFlareElementDef> FlareElements;                     // +0x74
#ifdef FABLE_RETAIL_CSKYDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CSkyDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CSKYDEF_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x00455893: ?GetSizeofClass@CSkyDef@@UAEKXZ (FableWin.pdb)
public:
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CSKYDEF_COPY_DECLS
    // Opt-in (NF337, 2026-11-24): declarations only, no layout change, for CSkyDef::Copy 0x0046F4EB, which tail-calls the out-of-line
    // operator= (retail `jmp` 0x0046F4F0). ?Copy@CSkyDef@@UAEXPBVCDefClassBase@@@Z is the member the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at 0x0046F4EB (slot 19; it overrides CDefClassBase::Copy: clang override probe, made-up-name
    // control fails); ??4CSkyDef@@QAEAAV0@ABV0@@Z (Ego_r.pdb + FableWin.pdb) is the operator= at 0x0046F4F0.
public:
    virtual void Copy(const CDefClassBase*);
    CSkyDef& operator=(const CSkyDef&);
#endif
#ifdef FABLE_RETAIL_CSKYDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x0045BE0D CSkyDef::Alloc): declarations only, no layout change.
    // ??0CSkyDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x00455876; Alloc reaches it by a tail `jmp` after operator new.
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CSkyDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CSkyDef@@UAEXAAVCPersistContext@@@Z 0x0047691E (Ego_r.pdb + FableWin.pdb)
public:
    CSkyDef();
    virtual void Transfer(CPersistContext&);
#endif
};
#endif
#endif
