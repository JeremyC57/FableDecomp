# Landing nfb20_nfb20 (2026-12-09): 0x00C10B30 is CSoundEventManager::SetHeadroomBits, slot 0 of the libpk engine vtable (R-NFB20-1)

Agent NFB20 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB20.md`, queue `PRIORITY nfb20`), coordinator account A. Agent README: AGENT_README.md.

- 0x00C10B30 and its funclet 0x01211452: `?Add@CEditControlCentre_00c10b30@@QAEXPAX@Z` (made up) -> `?SetHeadroomBits@CSoundEventManager@@UAEXI@Z`.
  - The new descriptive line is `style`, in the same form as sibling slots 0x00C10A90 / 0x00C10D40.
  - Evidence: Ego_r TPI 0x62cc0 and FableWin TPI 0x70bec put LHA::CEngine::SetHeadroomBits at vftable offset 0.
- 0x00C13470 / 0x00C11D00 (the only vftable emitters) and their funclets: binder ports whose local-model slot 0 now spells the new self.
- Header: libpk/CSoundEventManager.h gets the add-only opt-in FABLE_RETAIL_CSOUNDEVENTMANAGER_SETHEADROOMBITS, which swaps the slot-0
  declaration. ppid (coordinator): 28 files, differ_raw 0.
- No table changes. The only retail reference is the vtable dword 0x012B2748, and the slot reference resolves through the self.
- Gates:
  - pre PASS; lander 13 landed, 0 held; multi-target 21 -> 21.
  - tracker exactly the 2 expected moves: 00c10b30 standin -> agree_descriptive, 01211452 standin -> agree_std.
  - pk --leaf FAIL only on the renamed `__ehhandler$` stub of the new self. This is accepted as R524-1: the rename-only stub, the same bytes
    as HEAD's under its old name.
  - witness stage, run on its own: 14 of 14, 0 missing, PASS (logs/REPORT_post_witness_rerun.md).
- F-NFB17-2 (the local models of 0x00C13470 / 0x00C11D00 / 0x00C09380) stays open under R-NFB20-2. 0x00C09380 is queued as `PRIORITY nfb22`.
