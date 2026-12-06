# DEF round five, new rows: b14, 10 tier-1b rows (2026-12-06, Account A)

Agent DEF b14: 10 of 11 graded rows land, RELOCATION_MATCH strict headers + strict leaf, tests passing: NGlobalConsole::ConsoleActivateQuest
0x00419CE0; CWorld::EAOpenPCWantedTradingMenu 0x0062C890 / EAClosePhotoCapture 0x0062B4D0 / EAExpressionFollow 0x00629930; CPlayer
Init/UninitMode* 0x006362D0, 0x00634B80, 0x006361A0, 0x00634AB0, 0x006368D0, 0x00635FC0.
- Landed after this round's runs (`2026-12-06_landing_def5_wanted`): 0x0062C890 references the respelt 0x005AC0FE, the CWorld rows
  0x0049D850. The CPlayer rows reference `?RemoveFromInterface@CAInputProcess@@QAEXXZ` 0x00A0D2D0, which the table already binds; that
  address's landed self is still a stand-in until the deferred removefrominterface run lands (T3 nf303).
- Headers: the round's eight overlay headers, landed with the runs (499 includers PASS); new macros only (hdrcheck2 `default=same`).
- Object check: leaves in the PDB name sets; every external a PDB spelling, already bound, or the `// Leaf:` / self of the landed row at
  its address (0x0058F649 OpenPCInventory has the Leaf but no self_symbols line). New bindings 0x0047D78B CloseInGameMenu, 0x0055D6C0
  DestroyScreen, 0x0058F649 OpenPCInventory, 0x005AC0FE each equal that row's self; no address gains a second spelling.
- **Held:** 0x00636A80 CPlayer::InitModeTakePhotojournalScreenshot: its callee 0x0055DDF0 is landed under a stand-in (CEditInputProcess
  scope); queued in NAME_FIXES.
