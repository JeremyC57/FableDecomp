# DEF round three: 53 tier-1 rows (2026-12-06, Account A)

Agent DEF b7-b10: 53 rows landed, MATCH 24 / RELOCATION_MATCH 29, strict headers + strict leaf, tests passing.
- **b7:** 0x0045E7B9 COpinionPersonalityDef::Alloc on the new `FABLE_RETAIL_COPINIONPERSONALITYDEF_RETAIL_SIZE` opt-in (R4: retail puts
  ToleranceToBeingHit at +0x50 and sizeof is 0x54; default branch unchanged) and the 5 no-header Allocs (CHeroMorphDef models its three
  morph classes in the row: no header models them).
- **b8:** 11 DeleteData instantiations (names in Ego_r + FableWin; 6 also in Ego_d's carved set), 4 CConsole colour setters, 5 empty bodies.
- **b9:** 11 CPlayer Init/UninitMode*, 9 CWorld EA* handlers. **b10:** 7 single rows (0x004FB260 is the file-local
  `CThingPhysical_SetAsMoving`, `?A0x` prefix leaf; 0x00401BC0's jump table checked by hand; IsSlotEmpty uses a COMDAT-forcing helper,
  the 0x005C1537 precedent).
- **Headers:** 7 add-only (CGameCameraManager, COpinionPersonalityDef, CPlayer, CConsole, ImeUi, CWorld, CGenericVar), unchanged since the
  agent's base. CAIScratchpadDef.h is not copied: it belongs to the u1 respell unit.
- **Includers:** 1,494 regraded: 1,493 PASS (MATCH 178, RELOCATION_MATCH 1,315). The one DIFFER, 0x007E2A60 GlobalUpdate (707v707),
  also DIFFERs with HEAD's headers and with the 2026-12-06 session-start include tree (839c0050e6): pre-existing, not this landing.
- **Checks:** objects carry only their leaf + scaffolding/COMDAT helpers; bindings_multi_check unchanged; no address gains a second
  spelling in reloc_bindings.tsv (before/after diff: 10 new-binding addresses, all first bindings).

## Not landed
- **u1** 0x004D4E07 + 0x007ABB30 respell (AAE): goes through the naming lane (land_check) with the CAIScratchpadDef.h opt-in.
- **u2** 0x006295A0 EACentreCamera: waits on 0x006978C0 -> `?RecentreCamera@CGameCameraManager@@QAEXXZ`.
- **u3** 0x00629D60 EACloseInGameMenu: waits on 0x0066E73D -> `?Close@CManager@NHeroInformationScreens@@QAEXXZ` (queue land1116gn).
- **Held:** 0x009D8690 MicroThreadReturn (TU static global 0x013CA894 has no settled name / model).
- 26 tier-1 rows in BEH's header set are left for BEH (`$A/t1/beh.tsv` in the agent workspace).
