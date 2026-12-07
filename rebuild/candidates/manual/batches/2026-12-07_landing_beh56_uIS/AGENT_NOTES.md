# Agent BEH56 (2026-12-07): behaviour lane after BEH55 (worktree wt_BEH56)

Tools: BEH55's tools/ copied and repointed. New: psadd.py (witness sim: build_candidates entries + catalog lines for new rows, CATADD from the
oracle file outside the run dir), witsim.sh patched for NEWFILES rows, vtnortti.py (EVIDENCE ONLY: vtgate2 with the vftable address taken from
reloc_bindings when retail has no RTTI). No git; every grade / compile / hdrcheck / pk / vtgate / land_check waited on $S/LANDING_IN_PROGRESS;
land_check ran with the git shim stripped. No background job left. Headers: CCompressorZlib.h (BEH set), CAFile.h (no BRIEF_DEF* names it;
grepped the whole chain), the script headers CQ_OrchardFarmRaidScript.h / CExpression_StealScript.h / CQ_EndGameFocalSitesScript.h /
CQ_OpeningGraveyardSecretPassageScript.h / CV_BeardyBaldyScript.h (BEH set: engine/CQ_*.h, NScript scripts); every change add-only.

Scope change (coordinator, 2026-12-07): after uIS / uHD were finished to the gates and 0x00B2C8E0 parked, naming stopped; tier-1 rows began.

## Runs ready (runs/<run>/; land_check pre: stock stops only at "no claim line starts with BEH56"; no-claim copy PASS for uIS / uHD)
| run | rows | what | table | moves |
|---|---:|---|---|---|
| uIS | 1 | R55-4: 0x00A3AB00 on the Ego_d private statics InflateStream / InflateInitialised (add-only CCompressorZlib.h `_INFLATE_STATICS`); data layout evidence | delete g_staticInflate, add 2; DESCRIPTIVE_REMOVE 013d27ec | 013d27ec agree_descriptive->agree_pdb; 013d2824 None->agree_pdb |
| uHD | 2 | 0x013BCA00 DebugMessage -> ?m_harddiskErrorCallback@CAFile@@0P6IXPBD@ZA (add-only CAFile.h `_HARDDISKCALLBACK_STATIC`, friend CDiskFileWin32); rows 0x0099AA90 + 0x00402510 (both definers of SETCALLBACKS), selves unchanged | delete 1, add 1; DESCRIPTIVE_REMOVE 013bca00 | 013bca00 agree_descriptive->agree_pdb |
| nS1 | 4 | NEW tier-1 rows 0x00DD1EF0 / 0x00E24C30 / 0x00ED0E00 / 0x00EE8BE0 (level-script Alloc, out-of-line ctor; add-only CQ_OrchardFarmRaidScript.h `_CTOR_DECL`) | add 4 ctor bindings (= the landed ctor rows' own leaves) | none (new rows) |
Base check: CCompressorZlib.h, CAFile.h, CQ_OrchardFarmRaidScript.h (and CExpression_StealScript.h, held) are byte-identical between the
worktree and /home/user/FableDecomp (read-only cmp, at hand-back). nS1 tracker: no move, inferred (new rows; trksim registers no manifest row), as pP3.
DEBT.tsv: CAFile.h's default SETCALLBACKS branch keeps the dead DebugMessage extern (collapse after uHD).
Gates per run in each README: strict RELOCATION_MATCH + PASS, relocation-symbol check, pk_all 0 NEQ, vtgate2 OK, hdrcheck2 =same + includer
proof (43 / 2049 / 13 SAME), witness stage (2 / 59 / 4 table lines reproduced, control 0 NOT_REPRODUCED; uHD's 3 missing pairs are GFMain's HEAD ones).
No T3 line in any run. nS1 lands in batch form (new rows; RULINGS_NEEDED 2).

## Landing order
1. uIS, 2. uHD (independent: no shared rows or headers), 3. nS1 (batch form). Queue lines retired: 14256 (uIS), 13531 (uHD).

## Tier-1 count (of 58)
- landed-ready: 4 (nS1)
- held with reason: 23: 4 graded but blocked on made-up ctor selves (held/s1_ctorself); 1 graded, blocked on the no-RTTI vtgate (held/s2_nortti,
  RULINGS_NEEDED 1) + 8 siblings diagnosed by it; 9 NCreatureMode diagnosed (every callee ctor self takes CThing*, the PDBs CThing&);
  0x009D8690 (the 0x013CA894 spelling conflict, as DEF3). 00d84af0 / 00ea8690's ctors (00d83400 / 00ea76e0) carry the same made-up
  script-ctor self, so they join the ctor-respell group (RULINGS_NEEDED 3)
- not yet attempted: 31 (CModeNull / CModeBlock / CModeWalkInAllDirections, the 2 header-less scripts 00d84af0 / 00ea8690, CalextestData
  00cd4a60, the 25 CAIStateGroup rows)

## Findings (for GOTCHAS)
- A non-add-only header edit makes land_check pre's stale stage SRC_FAIL: it grades HEAD sources against the run's overlay (uHD's first form).
- Several level-script headers already declare `static Alloc(...)` out of line at class level; the nf88 in-class body then redeclares it
  (clang "class member cannot be redeclared"): define Alloc out of line in the row instead (mkscript / soptin assume no declaration).
- soptin.py can place the opt-in inside a branch-dependent class end (CQ_OpeningGraveyardSecretPassageScript.h): place it by hand after the ctor block.
- Most remaining tier-1 Allocs are blocked by their callee ctor rows' made-up selves (pointer CThing* / PAX signatures): respell the ctor rows first.
- NScript level-script vftables have no RTTI and sit back to back, so vtgate2 cannot locate them and an RTTI-free end check would read the next vftable.
