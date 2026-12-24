#ifndef FABLE_ENGINE_CHEROTITLEDEF_H
#define FABLE_ENGINE_CHEROTITLEDEF_H
#ifdef FABLE_RETAIL_CHEROTITLEDEF
// Retail opt-in (chunk 867, row 0x005AF64E CTCInventoryTrade::BuyItem): the hero-title sub-def on its RTTI bases
// (.?AVCHeroTitleDef@@ : CSubDefClassBase : CDefClassBase, ghidra_out/rtti_bases.tsv), so that CDefPointer<const CHeroTitleDef>
// (CDefClassBase::GetSubDef<CHeroTitleDef> 0x005B1E5A, out of line in that TU) converts its pointee. No member is read by the row;
// the generated size is kept (Ego_r.pdb sizeof 0x50, opaque past the 0x25-byte base, padded as the packed donor is).
// Needs FABLE_RETAIL_DEF_CLASS_BASE.
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CSubDefClassBase.h"
#pragma pack(push, 1)
class CHeroTitleDef : public CSubDefClassBase {
public:
#ifdef FABLE_RETAIL_CHEROTITLEDEF_TYPENAME
    // NF91 opt-in (round 7, q11199 row 0x005A30A1 CTCInventoryTrade::InitialiseBuyableItems): FableWin.pdb
    // ?StatGetTypeName@CHeroTitleDef@@SI?AVCCharString@@XZ (inline in Ego_r.pdb and retail: GetSubDef<CHeroTitleDef> 0x005B1E5A builds the
    // name in place from the retail literal 0x0123586C "CHeroTitleDef"), as CTattooDef / CHairCardDef _TYPENAME. Lets the row use the shared
    // GetSubDef body (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY). Needs fable_string.h. No layout change.
#ifdef FABLE_RETAIL_SHOP_TITLE_TYPENAME_PASS29
    // Inline-budget: the native sub-definition lookup builds its type name at 005b1e64.
    static FABLE_FORCEINLINE CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CHeroTitleDef", -1); }
#else
    static CCharString __fastcall StatGetTypeName() { return CCharString("CHeroTitleDef", -1); }
#endif
#endif
#ifdef FABLE_RETAIL_GREETING_PASS23
    // Both original PDBs and native00683e83: signed title-group tag at +30.
#ifdef FABLE_RETAIL_HERO_TITLE_ASSIGN_PASS33
    // Ego_r Title +28 read by CTCHero::SetTitle at 006ca438.
    unsigned char _before_title[0x28-0x25];
    EHeroTitle Title;
    unsigned char _before_greet[0x30-0x2c];
#else
    unsigned char _before_greet[0x30-0x25];
#endif
    long HeroTitleGreetToHeroTag;
#ifdef FABLE_RETAIL_CHEROTITLEDEF_COMMENTTAGS
    // Nested opt-in (agent T1B2 request, 2026-12-08, rows 0x009856C0 / 0x00985890 CAIStateGroup_OpinionReactionRoot::HeroTitle*IsRunnable):
    // Ego_r.pdb CHeroTitleDef HeroTitleCommentAtHeroTag +0x34 / HeroTitleCommentToSelfTag +0x38 (struct_layouts_egor.tsv), read at
    // 0x00985712 `mov eax,[ecx+34h]` / 0x009858E2 `mov eax,[ecx+38h]`. Same layout.
    long HeroTitleCommentAtHeroTag;                          // +0x34
    long HeroTitleCommentToSelfTag;                          // +0x38
    unsigned char _after_greet[0x50-0x3c];
#else
    unsigned char _after_greet[0x50-0x34];
#endif
#elif defined(FABLE_RETAIL_CHEROTITLEDEF_MEMBERS)
    // Opt-in (ED2, 2026-12-23, row 0x006D7960 CTCHeroExperience::GetFullHeroTitle): the Ego_r.pdb members (struct_layouts_egor.tsv), as in
    // the generated branch below. Same size.
    unsigned char _before_title[0x28-0x25];
    unsigned char Title[4];                                  // +0x28 EHeroTitle
    long HeroTitleGuiTag;                                    // +0x2c
    long HeroTitleGreetToHeroTag;                            // +0x30
    long HeroTitleCommentAtHeroTag;                          // +0x34
    long HeroTitleCommentToSelfTag;                          // +0x38
    long RequiredRenownLevel;                                // +0x3c
    long RequiredStrengthExpLevel;                           // +0x40
    long RequiredSkillExpLevel;                              // +0x44
    long RequiredWillExpLevel;                               // +0x48
    bool IsBuyable;                                          // +0x4c
    bool IsAutomatic;                                        // +0x4d
    unsigned char _pad_0x4e[2];
#else
    unsigned char _members[0x2b];                            // +0x25 .. +0x4f (Ego_r.pdb members, not modelled)
#endif
#ifdef FABLE_RETAIL_CHEROTITLEDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CHeroTitleDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CHEROTITLEDEF_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x0044C3A6: ?GetSizeofClass@CHeroTitleDef@@UAEKXZ (Ego_r.pdb + FableWin.pdb)
public:
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CHEROTITLEDEF_DEF_VIRTUALS
    // Opt-in (agent DEF5, 2026-12-06, row 0x0044F9F5 CHeroTitleDef::Alloc): declarations only, no layout change. R1 (owner 2026-12-06): no ctor is
    // declared: Ego_r.pdb and FableWin.pdb type records mark CHeroTitleDef's default ctor compiler-generated, so the class keeps the implicit one.
    // CDefClassBase pure-virtual overrides that both PDBs' CHeroTitleDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CHeroTitleDef@@UAEXAAVCPersistContext@@@Z 0x00452884 (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CHeroTitleDef@@UAEXPBVCDefClassBase@@@Z 0x00453CE5 (Ego_r.pdb + FableWin.pdb)
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
#endif
};
#pragma pack(pop)
FABLE_STATIC_ASSERT_AT(18, sizeof(CHeroTitleDef) == 0x50);
#else // generated flattened default (unchanged)
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CHeroTitleDef = 0x50.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

#pragma pack(push, 1)
class CHeroTitleDef {
public:
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char _pad_0x04[0x4];                            // +0x04
    unsigned char _pad_0x08[0x4];                            // +0x08
    unsigned char _pad_0x0c[0x4];                            // +0x0c
    unsigned char _pad_0x10[0x4];                            // +0x10
    unsigned char _pad_0x14[0x4];                            // +0x14
    unsigned char _pad_0x18[0x4];                            // +0x18
    unsigned char _pad_0x1c[0x4];                            // +0x1c
    unsigned char _pad_0x20[0x4];                            // +0x20
    unsigned char _pad_0x24[0x4];                            // +0x24
    unsigned char Title[0x4];                                // +0x28 EHeroTitle
    long          HeroTitleGuiTag;                           // +0x2c
    long          HeroTitleGreetToHeroTag;                   // +0x30
    long          HeroTitleCommentAtHeroTag;                 // +0x34
    long          HeroTitleCommentToSelfTag;                 // +0x38
    long          RequiredRenownLevel;                       // +0x3c
    long          RequiredStrengthExpLevel;                  // +0x40
    long          RequiredSkillExpLevel;                     // +0x44
    long          RequiredWillExpLevel;                      // +0x48
    bool          IsBuyable;                                 // +0x4c
    bool          IsAutomatic;                               // +0x4d
    unsigned char _pad_0x4e[0x2];                            // +0x4e
#ifdef FABLE_RETAIL_CHEROTITLEDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CHeroTitleDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(56, sizeof(CHeroTitleDef) == 0x50);
FABLE_STATIC_ASSERT_AT(57, offsetof(CHeroTitleDef, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(58, offsetof(CHeroTitleDef, Title) == 0x28);
FABLE_STATIC_ASSERT_AT(59, offsetof(CHeroTitleDef, HeroTitleGuiTag) == 0x2c);
FABLE_STATIC_ASSERT_AT(60, offsetof(CHeroTitleDef, HeroTitleGreetToHeroTag) == 0x30);
FABLE_STATIC_ASSERT_AT(61, offsetof(CHeroTitleDef, HeroTitleCommentAtHeroTag) == 0x34);
FABLE_STATIC_ASSERT_AT(62, offsetof(CHeroTitleDef, HeroTitleCommentToSelfTag) == 0x38);
FABLE_STATIC_ASSERT_AT(63, offsetof(CHeroTitleDef, RequiredRenownLevel) == 0x3c);
FABLE_STATIC_ASSERT_AT(64, offsetof(CHeroTitleDef, RequiredStrengthExpLevel) == 0x40);
FABLE_STATIC_ASSERT_AT(65, offsetof(CHeroTitleDef, RequiredSkillExpLevel) == 0x44);
FABLE_STATIC_ASSERT_AT(66, offsetof(CHeroTitleDef, RequiredWillExpLevel) == 0x48);
FABLE_STATIC_ASSERT_AT(67, offsetof(CHeroTitleDef, IsBuyable) == 0x4c);
FABLE_STATIC_ASSERT_AT(68, offsetof(CHeroTitleDef, IsAutomatic) == 0x4d);
#endif // FABLE_RETAIL_CHEROTITLEDEF
#endif // FABLE_ENGINE_CHEROTITLEDEF_H
