# Landing nfb17_sndsys (2026-12-09): ~CSoundEventManager is non-virtual (R-NFB17-1)

Agent NFB17 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB17.md`, F-NFB16-8), coordinator account A. Agent README: AGENT_README.md.

## Rows (13)
- 0x00C13470 and its unwind funclets 0x0121180A / 0x01211815 / 0x01211823: `??1CSoundEventManager@@UAE@XZ` -> `??1CSoundEventManager@@QAE@XZ`.
- 0x00C09810: the __fastcall stand-in -> `??_GCSoundEventManager@@QAEPAXI@Z` (30 bytes, EQ to retail; tracker agree_unverified -> agree_std).
- 0x00C11D00 (ctor) and its six funclets: local model without a virtual dtor (its vftable COMDAT was the only other UAE reference); bodies
  and funclet blocks byte-identical to HEAD.
- 0x00C09380 ~CSoundSystem: ported onto libpk/CSoundEventManager.h (F-NFB16-8); object identical to HEAD.
- Table: the UAE line deleted, the QAE line added (same target 00c13470, same witness 00c09380). No object references the UAE spelling after.

## Header (add-only)
- libpk/CSoundEventManager.h: FABLE_RETAIL_CSOUNDEVENTMANAGER_DTOR (declares the non-virtual destructor). Coordinator ppid at HEAD:
  26 includers + 3 headers, differ_raw 0 (agent's: logs/ppid_agent.txt).

## Gates
- pre PASS; lander 13 landed; multi-target 21 -> 21; tracker exactly the 1 expected move.
- pk FAIL on 4 lines, accepted as R524-1: `__ehhandler$??1CSoundEventManager@@QAE@XZ` is HEAD's `__ehhandler$...UAE...` stub renamed (same
  NOADDR static, 10 bytes), nothing else gained. Witness run separately: 0 missing pairs, 26 of 26 table lines reproduced (logs/REPORT_witness.md).
- Follow-up F-NFB17-1: 0x00C10B30 is slot 0 of ??_7CSoundEventManager; its landed self `?Add@CEditControlCentre_00c10b30@@QAEXPAX@Z` is
  wrong (queued).
