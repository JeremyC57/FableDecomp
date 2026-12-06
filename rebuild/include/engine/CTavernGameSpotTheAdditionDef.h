#ifndef FABLE_ENGINE_CTAVERNGAMESPOTTHEADDITIONDEF_H
#define FABLE_ENGINE_CTAVERNGAMESPOTTHEADDITIONDEF_H
// New shared header (w22 agent2002, row 0x007D8570 CTCTavernGameSpotTheAddition::ProcessInput): the spot-the-addition tavern-game
// definition. RTTI .?AVCTavernGameSpotTheAdditionDef@@ : CSubDefClassBase. Members: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) in
// order; Knicknacks / ItemsPerRound are STLport 4.6 vectors (12 bytes in retail, 16 in Ego_r), so every member after the first one
// sits 4 (then 8) bytes below its PDB offset. The same model as the landed FrameUpdate 0x007D8E20's local class (TimeToMoveCover +0x6c,
// KnickKnackRadius +0x5c, CoverWidth +0x30 ...); ProcessInput 0x007D8570 reads ItemsPerRound +0x44/+0x48, ImpulseScale +0x60,
// HighlightWidth +0x84, HighlightColour +0x88, HighlightColourError +0x8c. StatGetTypeName is inline (GetSubDef<CTavernGameSpotTheAdditionDef>
// 0x007D9A80 builds the literal in place). Needs the retail def model (FABLE_RETAIL_DEF_CLASS_BASE) and stlport/fable_containers.h.
#include <stddef.h>
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CRGBColour.h"

class CTavernGameSpotTheAdditionDef : public CSubDefClassBase {
public:
    static CCharString __fastcall StatGetTypeName() { return CCharString("CTavernGameSpotTheAdditionDef", -1); }   // (inline)
    long  Pointer;                      // +0x28
    long  Cover;                        // +0x2c
    float CoverWidth;                   // +0x30
    float CoverLength;                  // +0x34
    std::vector<long> Knicknacks;       // +0x38
    std::vector<long> ItemsPerRound;    // +0x44
    float JoystickScale;                // +0x50
    float TimeToThink;                  // +0x54
    float MaxCursorHeight;              // +0x58
    float KnickKnackRadius;             // +0x5c
    float ImpulseScale;                 // +0x60
    long  PointerModel;                 // +0x64
    float PointerHeightOffset;          // +0x68
    float TimeToMoveCover;              // +0x6c
    float TimeToPauseCover;             // +0x70
    float MaxCoverHeight;               // +0x74
    float MinimumKnickKnackGap;         // +0x78
    float LengthMovementScale;          // +0x7c
    float HeightMovementScale;          // +0x80
    float HighlightWidth;               // +0x84
    CRGBColour HighlightColour;         // +0x88
    CRGBColour HighlightColourError;    // +0x8c
#ifdef FABLE_RETAIL_CTAVERNGAMESPOTTHEADDITIONDEF_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x004DED48: ?GetSizeofClass@CTavernGameSpotTheAdditionDef@@UAEKXZ (Ego_r.pdb + FableWin.pdb)
public:
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CTAVERNGAMESPOTTHEADDITIONDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x004E11C3 CTavernGameSpotTheAdditionDef::Alloc): the static allocator ?Alloc@CTavernGameSpotTheAdditionDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CTAVERNGAMESPOTTHEADDITIONDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x004E11C3 CTavernGameSpotTheAdditionDef::Alloc): declarations only, no layout change.
    // ??0CTavernGameSpotTheAdditionDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x004DED22; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CTavernGameSpotTheAdditionDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CTavernGameSpotTheAdditionDef@@UAEXAAVCPersistContext@@@Z 0x004E7FD8 (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CTavernGameSpotTheAdditionDef@@UAEXPBVCDefClassBase@@@Z 0x004E2E08 (Ego_r.pdb + FableWin.pdb)
public:
    CTavernGameSpotTheAdditionDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
#endif
};
FABLE_STATIC_ASSERT_AT(43, offsetof(CTavernGameSpotTheAdditionDef, ItemsPerRound) == 0x44);
FABLE_STATIC_ASSERT_AT(44, offsetof(CTavernGameSpotTheAdditionDef, ImpulseScale) == 0x60);
FABLE_STATIC_ASSERT_AT(45, offsetof(CTavernGameSpotTheAdditionDef, HighlightColourError) == 0x8c);
#endif
