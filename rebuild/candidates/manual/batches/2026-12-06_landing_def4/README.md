# DEF round four: 33 rows (2026-12-06, Account A)

Agent DEF b11 / b12 / b13: 33 RELOCATION_MATCH strict with tests passing, landed after the three DEF respell runs
(batches/2026-12-06_landing_def_runs).
- **b11 (3):** 0x004D4E07 CAIScratchpadDef::Alloc (binds the now-landed private ctor), 0x006295A0 CWorld::EACentreCamera,
  0x00629D60 CWorld::EACloseInGameMenu (their RELOC_NAME warnings cleared once RecentreCamera / Close landed).
- **b12 (18) / b13 (12): tier 1b**, smallest first: CPlayer Init/UninitModeNavigateInventory*, CWorld EAOpenPC* / EA* handlers,
  EATakeTheBloodyScreenshot, CConsole::ConsoleAddStringBinding, minigame InitModes, UninitModeFirstPerson.
- **Headers:** DEF's 10 add-only opt-ins (committed with the runs); 482 includers regraded, all PASS (MATCH 85, RELOCATION_MATCH 397).
- **Checks:** leaves in PDB sets; the only externals outside the PDB function-name sets are three data symbols (CPlayerGui / CConsole
  singleton PClass, CMainGameComponent::PMainGameComponent), each already bound to one address by landed rows; no address gains a second
  spelling in reloc_bindings.tsv.
- **Held (tier 1b):** 0x0062C890 (callee 0x005AC0FE misnamed `?Dest_val@@YIXPAX@Z`, should be
  `?OpenActualWantedInventoryPC@CTCInventoryTrade@@QAEXXZ`, NAME_FIXES.tsv); 0x00432E00 / 0x00433080 (R1 inline-ctor Allocs).
  115 tier-1b rows in BEH's header set: `T1B_FOR_BEH.tsv`.
- Agent disclosures: its objcheck2 stopped at the first `$L` label (round-three object checks incomplete; the coordinator's whole-object
  checks and the reloc_bindings second-spelling check covered that landing); one internal `git rev-parse` by naming_status in its worktree.
