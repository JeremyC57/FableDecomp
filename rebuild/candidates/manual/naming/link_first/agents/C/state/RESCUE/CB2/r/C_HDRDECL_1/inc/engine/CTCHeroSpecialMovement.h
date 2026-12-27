#ifndef FABLE_ENGINE_CTCHEROSPECIALMOVEMENT_H
#define FABLE_ENGINE_CTCHEROSPECIALMOVEMENT_H
// NEW (agentNF10, row 0x007E0910 CTCHeroSpecialMovement::OnCreate): the hero's sprint / run component. RTTI .?AVCTCHeroSpecialMovement@@ :
// CTCBase (ghidra_out/rtti_bases.tsv), vtable 0x0126FE3C (slot 4 OnCreate 0x007E0910). Members: Ego_r.pdb CTCHeroSpecialMovement
// (struct_layouts_egor.tsv, 0x1C, no STL member: the same offsets in retail; OnCreate stores Sprinting `[esi+0Ch]`, SprintFramesRemaining
// `[esi+10h]` and reads PHeroSpecialMovementDef `[esi+18h]`). Methods: the Ego_r.pdb / FableWin.pdb spellings the rows define.
// Needs FABLE_RETAIL_CTCBASE and FABLE_RETAIL_DEF_CLASS_BASE.
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
class CHeroSpecialMovementDef;
class CTCHeroSpecialMovement : public CTCBase {
public:
    virtual void OnCreate();                                             // slot 4 0x007E0910 ?OnCreate@CTCHeroSpecialMovement@@UAEXXZ
#ifdef FABLE_RETAIL_CTCHEROSPECIALMOVEMENT_ISRUNNING
    // Retail opt-in (chunk Q9, row 0x006AB430): FableWin.pdb ?IsRunning@CTCHeroSpecialMovement@@QBE_NXZ (absent from Ego_r.pdb, the
    // release build: inline), expanded in retail as `mov cl,[eax+0Dh] ; test cl,cl` (0x006AB507). Body only, no layout change.
    bool IsRunning() const { return Running; }
#endif
#ifdef FABLE_RETAIL_CTCHEROSPECIALMOVEMENT_SETSPRINTING
    // Retail opt-in (LF4 link-first, row 0x007E0670): Ego_r.pdb 0x007DC1C0 + FableWin.pdb 0x02772CC0 ?SetSprinting@CTCHeroSpecialMovement@@QAEX_N@Z.
    // Declaration only: the row defines it `inline` (pick-any, as FrameUpdate 0x007E0750's identical copy). No layout change.
    void SetSprinting(bool sprinting);
#endif
#ifdef FABLE_RETAIL_CTCHEROSPECIALMOVEMENT_ISAVAILABLEFORSPRINT
    // Opt-in (row 0x007E0700, which defines it): Ego_r.pdb 0x007DC260 + FableWin.pdb 0x02772F20 ?IsAvailableForSprint@CTCHeroSpecialMovement@@QBE_NXZ.
    // Declaration only: no layout change.
    bool IsAvailableForSprint() const;                                   // 0x007E0700
#endif
private:
    bool  Sprinting;                                                     // +0x0c
    bool  Running;                                                       // +0x0d
    float SprintFramesRemaining;                                         // +0x10
    long  RunTimer;                                                      // +0x14
    CDefPointer<const CHeroSpecialMovementDef> PHeroSpecialMovementDef;  // +0x18
#ifdef FABLE_RETAIL_CTCHEROSPECIALMOVEMENT_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual bool HasFrameUpdate() const;  // slot 8, 0x007E0A30
public:
#endif
};
FABLE_STATIC_ASSERT_AT(40, sizeof(CTCHeroSpecialMovement) == 0x1c);
#endif
