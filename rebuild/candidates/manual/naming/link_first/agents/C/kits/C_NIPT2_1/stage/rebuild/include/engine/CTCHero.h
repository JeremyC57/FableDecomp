#ifndef FABLE_ENGINE_CTCHERO_H
#define FABLE_ENGINE_CTCHERO_H
// CTCHero (new, chunk 765): RTTI .?AVCTCHero@@, base CTCBase at +0; retail vtable 0x0125EB54. Ego_r.pdb members
// (struct_layouts_egor.tsv, sizeof 0x38): WeaponsUsable +0x0C .. WillUseOverriddenByScripts +0x0F, Title +0x10,
// HeroTitleObjectDef +0x14, PHeroTitleSubDef +0x18, OnBoastingPodium +0x1C, LastWeaponEquipped +0x20,
// LastWeaponEquippedID +0x28, PTeleportParticle +0x30. Only the methods rows use are modelled (no members yet).
// Ego_r.pdb order: ?ProcessPendingTutorials@CTCHero@@QAEXXZ 0x00700980 then ?FrameUpdate@CTCHero@@UAEXXZ 0x00700990;
// retail 0x006C9FC0 / 0x006C9FD0 (vtable slot 9) carry the same `call Get ; mov ecx,eax ; jmp` body.
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#ifdef FABLE_RETAIL_CTCHERO_TITLE
#include <stddef.h>
#include "engine/ETCInterfaceType.h"
#endif
#include "engine/CTCBase.h"
#ifdef FABLE_RETAIL_CTCHERO_TUTORIAL
#include "engine/fable_nscript_forward.h"
#endif
#ifdef FABLE_RETAIL_CTCHERO_GETTITLE
enum EHeroTitle;                                                         // MS forward enum (the row defines the enumerators it uses)
#endif
#ifdef FABLE_RETAIL_CTCHERO_TELEPORTPARTICLE_MEMBER
#include "engine/CIntelligentPointer.h"
#endif
class CTCHero : public CTCBase {
#ifdef FABLE_RETAIL_CDRAWABILITYBUTTONS_TEST_CTORS_PASS27
public:
    CTCHero(CThing&);
private:
#endif

#ifdef FABLE_RETAIL_GREETING_PASS23
public:
    // Both original PDB constructors: public CThing&; normal fixture lifetimes.
    CTCHero(CThing&);
private:
#endif
public:
    void ProcessPendingTutorials();                                      // 0x006C9FC0
#ifdef FABLE_RETAIL_CTCHERO_TITLEGUITEXT
    // Opt-in (chunk 4006, rows 0x005D1F0C / 0x005CE0E6): Ego_r.pdb / FableWin.pdb ?GetTitleGuiText@CTCHero@@QBE?AVCWideString@@XZ,
    // out of line at 0x006CA0A0 (landed; hidden result). Declaration only.
    CWideString GetTitleGuiText() const;                                 // 0x006CA0A0
#endif
    virtual void FrameUpdate();                                          // slot 9 0x006C9FD0
#ifdef FABLE_RETAIL_CTCHERO_TUTORIAL
    // Opt-in (chunk 1010, row 0x00896390 CGameScriptInterface::OpenChest): FableWin.pdb ?GiveTutorialForCategory@CTCHero@@QAE_NW4ETutorialCategory@@_N@Z,
    // out of line in retail at 0x006C9FA0 (`push 0 ; push 21h ; mov ecx,eax ; call 0x006C9FA0`). The enum comes from
    // engine/fable_nscript_forward.h (included here). Declaration only: no layout change.
    bool GiveTutorialForCategory(ETutorialCategory category, bool force);   // 0x006C9FA0
#endif
#ifdef FABLE_RETAIL_GREETING_PASS23
    // Both original PDBs, donor01f481ed..01f4820a, native00683e7c..00683e88.
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_HERO; }
    bool HasHeroTitleSubDef() const { return !PHeroTitleSubDef.IsNull(); }
    const CHeroTitleDef& PeekHeroTitleSubDef() const { return *PHeroTitleSubDef; }
#ifdef FABLE_RETAIL_CTCHERO_GETTITLE
    // Nested opt-in (agent T1B2, 2026-12-08, rows 0x009856C0 / 0x00985890 CAIStateGroup_OpinionReactionRoot::HeroTitle*IsRunnable; with
    // FABLE_RETAIL_GREETING_PASS23): Ego_r.pdb + FableWin.pdb ?GetTitle@CTCHero@@QBE?AW4EHeroTitle@@XZ, inline in retail (0x009856D0
    // `mov ecx,[eax+10h] ; test ecx,ecx`), over Ego_r.pdb Title +0x10 (EHeroTitle) and HeroTitleObjectDef +0x14 split out of the opaque
    // bytes before PHeroTitleSubDef. Same layout.
    EHeroTitle GetTitle() const { return Title; }
#ifdef FABLE_RETAIL_HERO_TITLE_ASSIGN_PASS33
    void SetTitle(long titleDefIndex);  // 006ca400, as in the CTCHERO_TITLE view
#endif
private:
    unsigned char _before_title[0x10-sizeof(CTCBase)];
    EHeroTitle Title;                                                    // +0x10
    long HeroTitleObjectDef;                                             // +0x14
#else
private:
    unsigned char _before_title[0x18-sizeof(CTCBase)];
#endif
    CDefPointer<const CHeroTitleDef> PHeroTitleSubDef;
    unsigned char _after_title[0x38-0x1c];
public:
#elif defined(FABLE_RETAIL_CTCHERO_TITLE)
    // Retail opt-in (chunk 867, row 0x005AF64E CTCInventoryTrade::BuyItem): the hero component as the trade screen reaches it.
    // Ego_r.pdb ?StatGetInterfaceType@CTCHero@@SI?AW4ETCInterfaceType@@XZ (inline: TCI_HERO = 41, the `push 29h` of the inline
    // CThing::GetTC), ?SetTitle@CTCHero@@QAEXJ@Z 0x006CA400 (FableWin.pdb 0x024742B0; the bought title's def index), and the
    // Ego_r.pdb members at their retail offsets (struct_layouts_egor.tsv, sizeof 0x38): the row reads WeaponsUsable +0x0C
    // (`cmp byte ptr [eax+0Ch],0`) to raise the weapon-unusable warning after buying a weapon. Only the first word of members is
    // typed; the rest keep opaque storage (Title +0x10 EHeroTitle, HeroTitleObjectDef +0x14, PHeroTitleSubDef +0x18,
    // OnBoastingPodium +0x1C, LastWeaponEquipped +0x1D.., LastWeaponEquippedID +0x28, PTeleportParticle +0x30).
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_HERO; }
    void SetTitle(long titleDefIndex);                                   // 0x006CA400
    bool WeaponsUsable;                                                  // +0x0c
    bool WillUsable;                                                     // +0x0d
    bool WeaponUseOverriddenByScripts;                                   // +0x0e
    bool WillUseOverriddenByScripts;                                     // +0x0f
#ifdef FABLE_RETAIL_CTCHERO_TITLEOBJECT
    // Nested opt-in (chunk 1009b, row 0x0059FC17 CTCInventoryTrade::AlreadyHaveSpecial): Ego_r.pdb Title +0x10 (EHeroTitle) and
    // HeroTitleObjectDef +0x14 (the worn title's def index; `cmp [eax+14h],ecx` 0x0059FE29) typed, the rest opaque.
    long          Title;                                                 // +0x10 EHeroTitle
    long          HeroTitleObjectDef;                                    // +0x14
#ifdef FABLE_RETAIL_INVENTORY_TRADE_TITLE_ACCESSOR_PASS32
    // FableWin 02307305, called by AlreadyHaveSpecial at 0230715E.
    long GetHeroTitleDefIndex() const { return HeroTitleObjectDef; }
#endif
    unsigned char _tail[0x20];                                           // +0x18 PHeroTitleSubDef .. PTeleportParticle (opaque)
#else
    unsigned char _tail[0x28];                                           // +0x10 Title .. PTeleportParticle (opaque)
#endif
#ifdef FABLE_RETAIL_CTCHERO_WEAPONUSE
    // Nested opt-in (chunk 1004, row 0x005CA68E CTCInventoryWeapons::SetupActiveWeaponsOnCarrier): FableWin.pdb
    // ?IsWeaponUseAllowed@CTCHero@@QBE_NXZ (a 5-byte body there), inline in retail (`cmp byte ptr [eax+0Ch],0`, 0x005CA6D5).
    bool IsWeaponUseAllowed() const { return WeaponsUsable; }
#endif
#endif
#ifdef FABLE_RETAIL_CTCHERO_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual bool HasFrameUpdate() const;  // slot 8, 0x006CA720
public:
    virtual bool IsComponentSerialisable() const;  // slot 23, 0x006CA730
public:
#endif
#ifdef FABLE_RETAIL_CTCHERO_USEOVERRIDES
public:
    // Opt-in (wfE11, row 0x004A3740 CWorld::UpdateRegionLoad): FableWin.pdb ?SetWeaponsAsUsable@CTCHero@@QAEX_N@Z (out of line 0x006CA380, called
    // 0x004A52B6), and the inline ?IsWeaponUseOverridden@CTCHero@@QBE_NXZ (+0x0E), ?IsWillUseOverridden@CTCHero@@QBE_NXZ (+0x0F) and
    // ?SetWillAsUsable@CTCHero@@QAEX_N@Z (store to +0x0D) read / written in place at 0x004A52A2..0x004A52CA. Needs FABLE_RETAIL_CTCHERO_TITLE (typed bytes).
    void SetWeaponsAsUsable(bool usable);                                // 0x006CA380
    bool IsWeaponUseOverridden() const { return WeaponUseOverriddenByScripts; }
    bool IsWillUseOverridden() const { return WillUseOverriddenByScripts; }
    void SetWillAsUsable(bool usable) { WillUsable = usable; }
#endif // FABLE_RETAIL_CTCHERO_USEOVERRIDES
#ifdef FABLE_RETAIL_CTCHERO_TELEPORTPARTICLE
public:
    // Opt-in (wfE11, row 0x004A3740 CWorld::UpdateRegionLoad): Ego_r.pdb ?SetTeleportParticle@CTCHero@@QAEXAAVCThing@@@Z (0x004AB270, `push edi ;
    // mov ecx,hero_tc ; call`, 0x004A3C83). Declaration only.
    void SetTeleportParticle(CThing&);                                   // 0x004AB270
#endif // FABLE_RETAIL_CTCHERO_TELEPORTPARTICLE
#ifdef FABLE_RETAIL_CTCHERO_TELEPORTPARTICLE_MEMBER
public:
    // Opt-in (row 0x004AB270, which defines the function): ?SetTeleportParticle@CTCHero@@QAEXAAVCThing@@@Z of Ego_r.pdb and FableWin.pdb, and the
    // member that it sets at its retail place. Not together with the options that lay out the members before +0x30.
    void SetTeleportParticle(CThing& particle);                          // 0x004AB270
private:
    unsigned char _before_teleport_particle[0x30 - sizeof(CTCBase)];     // +0x0C WeaponsUsable .. LastWeaponEquippedID
    CIntelligentPointer<CThing> PTeleportParticle;                       // +0x30
#endif
};
#ifdef FABLE_RETAIL_CTCHERO_TITLE
FABLE_STATIC_ASSERT_AT(70, sizeof(CTCHero) == 0x38);
FABLE_STATIC_ASSERT_AT(71, offsetof(CTCHero, WeaponsUsable) == 0x0c);
#endif
#endif
