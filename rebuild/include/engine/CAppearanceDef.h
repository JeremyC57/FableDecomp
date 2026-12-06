#ifndef FABLE_ENGINE_CAPPEARANCEDEF_H
#define FABLE_ENGINE_CAPPEARANCEDEF_H
// CAppearanceDef (new shared header, chunk 1006, row 0x005B3E4E CTCInventoryClothing::GlobalUpdate; the generated flat model is in
// engine/_quarantine/). Retail class: RTTI .?AVCAppearanceDef@@ : CSubDefClassBase (ghidra_out/rtti_bases.tsv). Ego_r.pdb members
// (packed after the 0x25-byte base): Graphic +0x25 (CEngineGraphic, opaque here), Animation +0x34 (CAnimationSet: the row adds 34h
// to the def pointer before GetAnim, 0x005B3EC0); the members after Animation are not modelled. Reached through
// CDefClassBase::GetSubDef<CAppearanceDef> (out of line in retail at 0x0042B0A2). Needs FABLE_RETAIL_DEF_CLASS_BASE.
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CAnimationSet.h"
#ifdef FABLE_RETAIL_CAPPEARANCEDEF_COMPLETE
#include "engine/CEngineGraphic.h"
enum ELightingChannel;
#endif
#pragma pack(push, 1)
class CAppearanceDef : public CSubDefClassBase {
public:
    // Ego_r.pdb / FableWin.pdb ?StatGetTypeName@CAppearanceDef@@SI?AVCCharString@@XZ (inline: the class-name key GetSubDef looks up).
    static CCharString __fastcall StatGetTypeName() { return CCharString("CAppearanceDef", -1); }
#ifdef FABLE_RETAIL_CAPPEARANCEDEF_COMPLETE
    CEngineGraphic Graphic;
    unsigned char _pad_0x33;
#else
    unsigned char Graphic[0xf];                              // +0x25 CEngineGraphic
#endif
    CAnimationSet Animation;                                 // +0x34
#ifdef FABLE_RETAIL_CAPPEARANCEDEF_COMPLETE
    unsigned char OutlineEffectAlphaRef,OutlineEffectAlphaBias;
    bool OverrideLightingChannel;
    unsigned char _pad_0x57;
    ELightingChannel LightingChannel;
    CEngineGraphic FadeOutWhenCloseGraphic;
    bool HasFadeOutWhenCloseGraphic;
    unsigned char _pad_0x6b;
    float FadeOutGraphicRenderFadeDistance;
    float FadeOutGraphicNearRenderFadeDistance;
    float FadeOutGraphicNearRenderClipDistance;
#endif
#ifdef FABLE_RETAIL_CAPPEARANCEDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CAppearanceDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CAPPEARANCEDEF_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x0046A174: ?GetSizeofClass@CAppearanceDef@@UAEKXZ (FableWin.pdb)
public:
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CAPPEARANCEDEF_COPY_DECLS
    // Opt-in (NF337, 2026-11-24): declarations only, no layout change, for CAppearanceDef::Copy 0x004717C2, which tail-calls the out-of-line
    // operator= (retail `jmp` 0x004717C7). ?Copy@CAppearanceDef@@UAEXPBVCDefClassBase@@@Z is the member the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at 0x004717C2 (slot 19; it overrides CDefClassBase::Copy: clang override probe, made-up-name
    // control fails); ??4CAppearanceDef@@QAEAAV0@ABV0@@Z (Ego_r.pdb + FableWin.pdb) is the operator= at 0x004717C7.
public:
    virtual void Copy(const CDefClassBase*);
    CAppearanceDef& operator=(const CAppearanceDef&);
#endif
#ifdef FABLE_RETAIL_CAPPEARANCEDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x0046CDE6 CAppearanceDef::Alloc): declarations only, no layout change.
    // ??0CAppearanceDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x0046A130; Alloc reaches it by a tail `jmp` after operator new.
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CAppearanceDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CAppearanceDef@@UAEXAAVCPersistContext@@@Z 0x00473504 (Ego_r.pdb + FableWin.pdb)
public:
    CAppearanceDef();
    virtual void Transfer(CPersistContext&);
#endif
};
#pragma pack(pop)
#ifdef FABLE_RETAIL_CAPPEARANCEDEF_COMPLETE
FABLE_STATIC_ASSERT_AT(43, sizeof(CAppearanceDef)==120);
#endif
#endif // FABLE_ENGINE_CAPPEARANCEDEF_H
