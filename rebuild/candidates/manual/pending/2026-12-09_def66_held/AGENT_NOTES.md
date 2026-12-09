# DEF66 hand-back (2026-12-09)

Three runs, 18 rows, all gates passed (lcrest PASS; land_check pre stops only at "claim DEF66 is still claimed"). Each was messaged to main when it passed.

| run | rows | what | tables | header | moves |
|---|---|---|---|---|---|
| runs/stb7 | 9 | seven ScriptedThingBase forwarders 0x007E72E0..0x007E7480 respelt to the PDB virtual spellings and re-ported onto engine/CScriptGameResourceObjectScriptedThingBase.h; plus ??_G rows 0x007E7520 and 0x006E7BD0 (MovieBase) | TABLE_CHANGES 10 adds, HAND empty | none | 9 |
| runs/hover6 | 7 | hover STL/helper rows 0x008EC1A0 0x008EC070 0x008EBA90 0x008EBF30 0x008EBF90 0x008EBE90 0x0073D630 re-ported as explicit instantiations over the class header; no self respell; 2 leaf_given lines made full symbols | none | none | 0 |
| runs/hover7 | 2 | 0x008EBAE0 -> STLport __uninitialized_fill_n over CHoverState; 0x008EBDD0 -> ?DeleteData@?$CCountedPointer@VCHoverAnim@... | none | NCreatureMode_CModeHoverBase.h add-only opt-in FABLE_RETAIL_CMODEHOVERBASE_HOVERANIM (ppid 18 same; control 1 DIFF / 1 same) | 2 |

Landing order: the three runs are independent of one another. stb7 lands with `--release-t3 nf324` (T3_PULL.tsv holds the exact line for 0x007E7370). A later UpdateHoverAnim run stacks on hover7's header.

Held: 0x008EA9F0 UpdateHoverAnim (HELD_008ea9f0_notes.md: full mapping to shared headers; no compile was made).
Examined, not ported: 0x008FD010 IsStopping (beh60 line). Landed self `?IsStopping@CAIStateGroupBase@@QBEJXZ` on a row-local model; Ego_r + FableWin both give `?IsStopping@CAIStateGroupBase@@IBE_NXZ`, and main already binds that spelling at 008fd010 (witness 009542b0). engine/CAIStateGroupBase.h declares it; the port needs a named CAIBrain member at +0x05 (engine/CAIBrain.h has only `_pad_0x04[0x4]` there). No run dir.
F-DEF65-9: resolved in stb7 (??_E in the vftable slot is the weak alias of the ??_G body; evidence/ALIAS_E_G.txt).
0x008E3720: already landed (beh66_uJB); nothing done.

Not started: the other 37 open beh60..beh66 queue lines; scope 4 (CCrimeSet rows 0x00639590 0x0065C146 0x0065C2D0 0x0065CE56 and the out-of-run made-up lines at 00512da0 / 00639590 / 00638ee0); scope 5 (0x0055FC90 0x0070A570 0x00519F50). 0x00698840 stays held on T3 nf300.

Verified vs inferred: every row result, table line, ppid count and tracker move above comes from the run's gates. Inference only: the STANDIN_LEAF warning on stb7 goes away once the relabel is applied at the lander; the UpdateHoverAnim header needs and the IsStopping port path are read from disassembly and headers, not compiled.
