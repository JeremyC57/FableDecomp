# LF1_DISPFADE_1: CDisplayEngine::IsInitialFadeActive defines its PDB name instead of the T::Get stand-in (rule 3 pilot home 7), and both InitialiseIfUninitialised rows call it

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_DISPFADE_1.tsv`, `logs/edits.patch`). Built at aa0e429534. Gated at aa0e429534: `KIT_LF1_DISPFADE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x004349E0 `?IsInitialFadeActive@CDisplayEngine@@QBE_NXZ` (was `?Get@T@@QAEDXZ`).

**Headers.** engine/CDisplayEngine.h: guarded opt-in FABLE_RETAIL_CDISPLAYENGINE_ISINITIALFADEACTIVE_DECL (declaration for TUs without the DORENDER_BODY inline). The row emits the DORENDER_BODY inline as its pick-any COMDAT (rule 3 pilot home 7 of 20).

**Rule 3 home change.** Home 0x004349E0, CDisplayEngine::IsInitialFadeActive (`?IsInitialFadeActive@CDisplayEngine@@QBE_NXZ`). Form: the r16 / ET_1 inline + address-of scaffolding pick-any home (the body stays the header's inline; an unreferenced anonymous-namespace helper in the row takes its address, so the row object emits the out-of-line copy as a pick-any COMDAT). Copies retired into the home: the COMDAT copies emitted by 0x00435530; each reads IDENTICAL to the home copy under comdat_cmp.py (COMDAT selection 2, section bytes, relocation names), so none is collapsed by form. Retail calls the one out-of-line copy at 0x004349E0.
**Body.** `mov al,[ecx+0ECh] ; ret` (InitialFadeActive +0xEC); identical to the pick-any copy the landed DoRender 0x00435530 emits.
**Folded binders.** 0x00488A80 / 0x00488AB0 CPlayer::InitialiseIfUninitialised call it out of line, as retail.
Ownership (main ruling 1): link_first ownership; only codex and in-flight addresses are refused. Resumed by LF5 after the 2026-12-19 stop (kit sources from rebuild/candidates/manual/wip/2026-12-19).

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x004349E0 (`_global::GetMember_byte0xec_004349e0` -> `CDisplayEngine::IsInitialFadeActive`).

**Link items cleared (1).** 0x004349E0 (C_strong): it stops defining the shared made-up `?Get@T@@QAEDXZ` stand-in and becomes the pick-any home of the IsInitialFadeActive copies; 0x00488A80 / 0x00488AB0 bind it.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 004349e0 split_unknown -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CDisplayEngine::IsInitialFadeActive defines its PDB name instead of the T::Get stand-in (rule 3 pilot home 7), and both InitialiseIfUninitialised rows call it, 1 rows, 1 tracker moves (LF1 kit LF1_DISPFADE_1)`
- Body: `CDisplayEngine::IsInitialFadeActive 0x004349E0 takes its PDB name (rule 3 pilot home 7); 0x00488A80 / 0x00488AB0 bind it. Built at aa0e429534: 1 moves expected (split_unknown -> agree_pdb).`
