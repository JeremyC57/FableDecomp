# NF531 landing (2026-11-30): CResource / CMeleeCombatAbilityDef / CAbilityTrackLevelDef slot selves (I1, I1b), nine script-base slot forwarders (P6a), CTexture::Unlock (P4m)

The hand-back is in `pending/2026-11-30_nf531_handback/`, and rulings NF531-1..3 are in BRIEF_NF_BATCH.md.
`../2026-11-30_landing_nf531_{i1b,p6a,p4m}/` are the same landing.
- **Result:** 14 rows. agree_pdb 32,134 -> 32,148. Landed with `land_all.sh`. Every name is in Ego_r and FableWin.

## The rows
- **I1 (3 rows):** 0x009FBEF0 `?GetUnloadableMemory@CResource@@UBEKXZ`, 0x009FBF00 `?GetDebugMemoryInUse@CResource@@UBEKXZ` (on
  `engine/CResource.h`, the landed 0x009FBF10 form) and 0x00458C46 `?GetSizeofClass@CMeleeCombatAbilityDef@@UAEKXZ`.
  - HAND: 3 slot adds, witnessed by the emitters 0x00456851 / 0x00458C4A.
  - **Identity, read from the retail image:**
    - 0x009FBEF0 / 0x009FBF00 sit at slots 3 / 8 of CResource's own vftable and of all 297 CResource-family vftables: 285 RTTI'd
      subclasses, plus 12 vftables with no RTTI but the same layout. That is inheritance, not a fold.
    - The two bodies are byte-identical (`mov eax,[ecx+0x14]; ret`), so the gates cannot catch a swapped pair. The second source is
      CGraphicInfoFrame::CFrameData's own vftable 0x0129C89C, which overrides both: slot 3 is 0x009FD830 (labelled GetUnloadableMemory)
      and slot 8 is 0x009FDCB0 (GetDebugMemoryInUse).
    - 0x00458C46 is pointed at only by CMeleeCombatAbilityDef's vftable (slot 20).
- **I1b (1 row):** 0x00478827 `?Transfer@CAbilityTrackLevelDef@@UAEXAAVCPersistContext@@@Z` (only CAbilityTrackLevelDef's vftable,
  slot 18).
  - TABLE: the stand-in `?Transfer_00452e01@CPersistContext@@QAEXAAH@Z` line is deleted. Census: the spelling was only in this row.
  - HAND: 1 slot add, witnessed by 0x00478855.
  - `.drectve` gains the compiler's `/alternatename:??$Transfer@W4EHeroAbility@@...=?Transfer@CPersistContext@@QAEXAAW4EHeroAbility@@@Z`
    line (NF531-1). Its right-hand side is defined and bound nowhere, and no `drectve unit` T3 line names 0x00452E01.
  - 0x00452E01 keeps two spellings: the template instance (0x00469AB3) and the non-template stand-in `?Accept@CTransferData@@QAEXPAX@Z`
    witnessed by 0x00452DF1.
- **P6a (9 rows):** CScriptGameResourceObjectScriptedThingBase slot forwarders 0x007E72D0, 7300, 7320, 7330, 7340, 73C0, 73E0, 73F0 and
  7420.
  - Each moves from QAE int-parameter spellings to the header's UAE virtuals, in the form of the landed 0x007E72F0 / 0x007E7390.
  - Each address is pointed at only by the class's own vftable 0x0127094C (checked: 0x007E72D0 slot 2, 0x007E7300 slot 5, 0x007E7420
    slot 23).
  - Layout: HEAD's 12-byte row-local view becomes the 16-byte header class. The header asserts 0x10, +0x08 is equal, and no row uses
    `sizeof` (NF531-2).
  - No table change.
- **P4m (1 row):** 0x009F9DE0 `?Unlock@CTexture@@QAEXK@Z`: the `CTexture_Methods` view goes, and the row uses the existing
  `FABLE_RETAIL_CTEXTURE` + `_LOCK` opt-ins. name_gate FAIL(3) -> FAIL(1): the LOCAL_CLASS IDirect3DTexture9 was HEAD's too (R489-2,
  DEBT).
- **Answered outside T3:** NAME_FIXES_QUEUE entry 570 (0x007E7300 MoveToThing UAE) and the mig5 STB-slots line for 0x007E7300 / 7320 /
  73F0. That line's other rows (0x007E7360, 7390, 7410, 72F0, 7310, 73D0) stay open. The queue is append-only, so this README is the
  record.
- **Held:** 0x009F2EC0 / 0x009F2F10 (CSurface, NF531-3); 0x0046244C (F531-1); 0x0045324F (F531-2); 0x008FCEC0 is a fold (F531-3). All are
  in HOLDS / HEADER_QUEUE.

## Checks
- **T3:** nf324 lines for 0x00458C46, 0x00478827, 0x009FBEF0 and 0x009FBF00 were pulled before pre. Each closes on its own text
  (`T3_CLOSED.tsv`).
- **Tests:** HEAD tests are self-contained models and pass unchanged; DEBT line.
- **land_all.sh:** pre OK on all four runs; land 3 + 1 + 9 + 1, 0 held; multi-target 21 -> 21; HAND 3 + 1 slot adds, misses 0.
- **Tracker:** against NF529's post rec dump. Exactly the 14 expected moves, giving agree_pdb 32,148.
- **pk:** 0 leaf-referenced NEQ in all 14 objects.
- **Re-witness (slot reader):** 0 missing pairs in every run. I1 control 12 of 12 (11 through a slot), I1b 3 of 3; P6a and P4m have no
  table line to reproduce. I1's derive has 1 not-applied other-spelling slot add (RHP25-5).
