#ifndef FABLE_ENGINE_CTATTOODEF_H
#define FABLE_ENGINE_CTATTOODEF_H
#ifdef FABLE_RETAIL_CTATTOODEF
// Retail opt-in (chunk 867, row 0x005A8C66 CTCInventoryTrade::ConstructActualSpecialInventoryPC): the polymorphic def class
// (RTTI .?AVCTattooDef@@ : CDefClassBase), reached through CDefPointer<const CTattooDef> (CTCInventoryItem::GetTattooCardDef
// 0x005D9AA0), with Ego_r.pdb + FableWin.pdb ?IsInvalidCustomTattoo@CTattooDef@@QBE_NXZ, out of line in retail (0x00581765).
// Members are not modelled on this path (no row reads them yet). Needs FABLE_RETAIL_DEF_CLASS_BASE.
#include "engine/CDefClassBase.h"
#ifdef FABLE_RETAIL_CTATTOODEF_MEMBERS
#include <stddef.h>
#include "rebuild_abi.h"
#include "fable_string.h"
#endif
#ifdef FABLE_RETAIL_CTATTOODEF_TYPEBALANCED
#include "stlport/fable_containers.h"
class CAppearanceModifierScalingDef;
#endif
#ifdef FABLE_RETAIL_CTATTOODEF_SUBDEF_BASE
// Opt-in (row 0x0044C3AA): the base is CSubDefClassBase, as the class records of both PDBs and the call of its constructor 0x0044C0C0 show. No layout change.
#include "engine/CSubDefClassBase.h"
class CTattooDef : public CSubDefClassBase {
#else
class CTattooDef : public CDefClassBase {
#endif
public:
#ifdef FABLE_RETAIL_CTATTOODEF_TYPENAME
    // Nested opt-in (agentNF10, row 0x005D9AA0 CTCInventoryItem::GetTattooCardDef): FableWin.pdb ?StatGetTypeName@CTattooDef@@SI?AVCCharString@@XZ
    // (inline in Ego_r.pdb and retail: GetSubDef<CTattooDef> 0x005B1EFC builds the type name in place), the class-name literal every
    // def's StatGetTypeName returns. Lets the row use the shared GetSubDef body (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY). Needs fable_string.h.
    static CCharString __fastcall StatGetTypeName() { return CCharString("CTattooDef", -1); }
#endif
    bool IsInvalidCustomTattoo() const;                                  // 0x00581765
#ifdef FABLE_RETAIL_CTATTOODEF_MEMBERS
    // Nested opt-in (chunk 1009b, row 0x0059FC17 CTCInventoryTrade::AlreadyHaveSpecial): Ego_r.pdb CTattooDef members at their
    // retail offsets (struct_layouts_egor.tsv, sizeof 0x60; the row reads BankIndex +0x34 `mov eax,[ecx+34h]` 0x0059FD43,
    // RemovesAllTattoos +0x3C `cmp byte ptr [eax+3Ch],bl` 0x0059FCF6, Permanent +0x3D 0x0059FD82, CustomFileName +0x4C
    // 0x0059FD5E) and Ego_r.pdb / FableWin.pdb ?IsConflicting@CTattooDef@@QBE_NABV1@@Z, out of line at 0x0059B679 (landed).
    CCharString   TattooName;                                            // +0x28
    long          TextureLayer;                                          // +0x2c
    long          ReplacingTextureIndex;                                 // +0x30
    long          BankIndex;                                             // +0x34
    long          Blend;                                                 // +0x38 ECompositeBlendType
    bool          RemovesAllTattoos;                                     // +0x3c
    bool          Permanent;                                             // +0x3d
    long          CoversBodyAreaFlags;                                   // +0x40
    float         VisibilityMultiplier;                                  // +0x44
    long          SpecificCoversBodyAreaFlags;                           // +0x48
    CCharString   CustomFileName;                                        // +0x4c
    CCharString   CustomFileNameBase;                                    // +0x50
    float         Attractiveness;                                        // +0x54
    float         Scariness;                                             // +0x58
    float         Goodstrength;                                          // +0x5c
    bool IsConflicting(const CTattooDef& other) const;                   // 0x0059B679
#endif
#ifdef FABLE_RETAIL_CTATTOODEF_COPYCUSTOMTATTOO
    // Nested opt-in (row 0x0071C360 CTCHeroMorph::InitialiseCustomTattoos): ?CopyCustomTattooToUserDir@CTattooDef@@QBE_NXZ (the landed row
    // 0x0071B840). Declaration only; no layout change.
    bool CopyCustomTattooToUserDir() const;                              // 0x0071B840
#endif
#ifdef FABLE_RETAIL_CTATTOODEF_TYPEBALANCED
    // Nested opt-in (chunk 2036, row 0x005841F9 CTCInventory::GetItemDescription): Ego_r.pdb
    // ?GetTypeBalancedAttractiveness / Scariness / Goodstrength@CTattooDef@@QBEMABV?$vector@VCAppearanceModifierScalingDef@@..@Z,
    // out of line in retail at 0x0057FC46 / 0x0057FC71 / 0x0057FC9C (landed; the CAppearanceModifierDef twins 0x0057FB86 / BBB / BF0
    // sit right before them). Declaration only. Needs stlport/fable_containers.h.
    float GetTypeBalancedAttractiveness(const std::vector<CAppearanceModifierScalingDef>& scaling) const;   // 0x0057FC46
    float GetTypeBalancedScariness(const std::vector<CAppearanceModifierScalingDef>& scaling) const;        // 0x0057FC71
    float GetTypeBalancedGoodstrength(const std::vector<CAppearanceModifierScalingDef>& scaling) const;     // 0x0057FC9C
#endif
#ifdef FABLE_RETAIL_CTATTOODEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CTattooDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CTATTOODEF_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x0044C3D4: ?GetSizeofClass@CTattooDef@@UAEKXZ (FableWin.pdb)
public:
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CTATTOODEF_COPY_DECLS
    // Opt-in (NF386, 2026-11-24; NF337 form): declarations only, no layout change, for CTattooDef::Copy 0x00453D41, which tail-calls the
    // out-of-line operator= (retail `jmp` 0x00453D46). ?Copy@CTattooDef@@UAEXPBVCDefClassBase@@@Z is the member the retail RTTI vftable
    // placement (ghidra_out/labels_rtti_port.tsv) names at 0x00453D41 (it overrides CDefClassBase::Copy: clang override probe,
    // made-up-name control fails); ??4CTattooDef@@QAEAAV0@ABV0@@Z (PDB name sets) is the landed operator= row at 0x00453D46.
public:
    virtual void Copy(const CDefClassBase*);
    CTattooDef& operator=(const CTattooDef&);
#endif
#ifdef FABLE_RETAIL_CTATTOODEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x0044FA3B CTattooDef::Alloc): declarations only, no layout change.
    // ??0CTattooDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x0044C3AA; Alloc reaches it by a tail `jmp` after operator new.
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CTattooDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CTattooDef@@UAEXAAVCPersistContext@@@Z 0x004529AE (Ego_r.pdb + FableWin.pdb)
public:
    CTattooDef();
    virtual void Transfer(CPersistContext&);
#endif
};
#ifdef FABLE_RETAIL_CTATTOODEF_MEMBERS
FABLE_STATIC_ASSERT_AT(60, sizeof(CTattooDef) == 0x60);
FABLE_STATIC_ASSERT_AT(61, offsetof(CTattooDef, BankIndex) == 0x34);
FABLE_STATIC_ASSERT_AT(62, offsetof(CTattooDef, RemovesAllTattoos) == 0x3c);
FABLE_STATIC_ASSERT_AT(63, offsetof(CTattooDef, Permanent) == 0x3d);
FABLE_STATIC_ASSERT_AT(64, offsetof(CTattooDef, CustomFileName) == 0x4c);
#endif
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CTattooDef = 0x60.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CCharStringData;

#pragma pack(push, 1)
class CTattooDef {
public:
    void*            __vftable;                              // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char    _pad_0x04[0x4];                         // +0x04
    unsigned char    _pad_0x08[0x4];                         // +0x08
    unsigned char    _pad_0x0c[0x4];                         // +0x0c
    unsigned char    _pad_0x10[0x4];                         // +0x10
    unsigned char    _pad_0x14[0x4];                         // +0x14
    unsigned char    _pad_0x18[0x4];                         // +0x18
    unsigned char    _pad_0x1c[0x4];                         // +0x1c
    unsigned char    _pad_0x20[0x4];                         // +0x20
    unsigned char    _pad_0x24[0x4];                         // +0x24
    CCharStringData* TattooName_PStringData;                 // +0x28 CCharString::PStringData
    long             TextureLayer;                           // +0x2c
    long             ReplacingTextureIndex;                  // +0x30
    long             BankIndex;                              // +0x34
    unsigned char    Blend[0x4];                             // +0x38 ECompositeBlendType
    bool             RemovesAllTattoos;                      // +0x3c
    bool             Permanent;                              // +0x3d
    unsigned char    _pad_0x3e[0x2];                         // +0x3e
    long             CoversBodyAreaFlags;                    // +0x40
    float            VisibilityMultiplier;                   // +0x44
    long             SpecificCoversBodyAreaFlags;            // +0x48
    CCharStringData* CustomFileName_PStringData;             // +0x4c CCharString::PStringData
    CCharStringData* CustomFileNameBase_PStringData;         // +0x50 CCharString::PStringData
    float            Attractiveness;                         // +0x54
    float            Scariness;                              // +0x58
    float            Goodstrength;                           // +0x5c
#ifdef FABLE_RETAIL_CTATTOODEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CTattooDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(109, sizeof(CTattooDef) == 0x60);
FABLE_STATIC_ASSERT_AT(110, offsetof(CTattooDef, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(111, offsetof(CTattooDef, TattooName_PStringData) == 0x28);
FABLE_STATIC_ASSERT_AT(112, offsetof(CTattooDef, TextureLayer) == 0x2c);
FABLE_STATIC_ASSERT_AT(113, offsetof(CTattooDef, ReplacingTextureIndex) == 0x30);
FABLE_STATIC_ASSERT_AT(114, offsetof(CTattooDef, BankIndex) == 0x34);
FABLE_STATIC_ASSERT_AT(115, offsetof(CTattooDef, Blend) == 0x38);
FABLE_STATIC_ASSERT_AT(116, offsetof(CTattooDef, RemovesAllTattoos) == 0x3c);
FABLE_STATIC_ASSERT_AT(117, offsetof(CTattooDef, Permanent) == 0x3d);
FABLE_STATIC_ASSERT_AT(118, offsetof(CTattooDef, CoversBodyAreaFlags) == 0x40);
FABLE_STATIC_ASSERT_AT(119, offsetof(CTattooDef, VisibilityMultiplier) == 0x44);
FABLE_STATIC_ASSERT_AT(120, offsetof(CTattooDef, SpecificCoversBodyAreaFlags) == 0x48);
FABLE_STATIC_ASSERT_AT(121, offsetof(CTattooDef, CustomFileName_PStringData) == 0x4c);
FABLE_STATIC_ASSERT_AT(122, offsetof(CTattooDef, CustomFileNameBase_PStringData) == 0x50);
FABLE_STATIC_ASSERT_AT(123, offsetof(CTattooDef, Attractiveness) == 0x54);
FABLE_STATIC_ASSERT_AT(124, offsetof(CTattooDef, Scariness) == 0x58);
FABLE_STATIC_ASSERT_AT(125, offsetof(CTattooDef, Goodstrength) == 0x5c);

#endif // FABLE_RETAIL_CTATTOODEF
#endif // FABLE_ENGINE_CTATTOODEF_H
