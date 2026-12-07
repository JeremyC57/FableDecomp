# runs/uUA (agent BEH32, 2026-12-06): the UpdateAction access rename (R522-7) with its binders, 0x00834760 ported, 0x006A4D10 respelt -- READY (stands on HEAD alone)

Worktree HEAD ab10da5cb4. One unit: 0x006643C0's self and every retail caller move from the public spelling to the PDB's protected one together.

| address | change | grade (overlay = HEADERS/) |
|---|---|---|
| 0x006643C0 | self `?UpdateAction@CThingCreatureBase@@QAEXXZ` -> `?UpdateAction@CThingCreatureBase@@IAEXXZ` (Ego_r 0x00542720 + FableWin 0x01D93650): row-local declaration moved to `protected:`, `// Leaf:` line added | RELOCATION_MATCH PASS non-strict = HEAD (HEAD test) |
| 0x0082FD90 | callee rebind in place (`protected: void UpdateAction(); public:` in the row-local model) | RELOCATION_MATCH PASS non-strict = HEAD |
| 0x006AD9D0 | the same | RELOCATION_MATCH PASS non-strict = HEAD |
| 0x006644F0 | the same (holds call site 0x006645CF) | RELOCATION_MATCH PASS non-strict = HEAD |
| 0x00834760 | full port onto the shared headers; binds 0x004C7AA0 as GetWorld + CWorld slot 8 GetGameLODCentre, 0x006643C0 as IAE | RELOCATION_MATCH PASS strict headers + strict leaf (HEAD test) |
| 0x006A4D10 | stand-in `?M@C006a4d10@@QAEJXZ` -> `?PeekLastPos@CThingPhysical@@QBEABVC3DVector@@XZ` (Ego_r 0x00683D50 + FableWin 0x01F20580; the PeekPos 0x006A4D00 twin) | MATCH PASS strict (new test, registered PassPattern `OK_006a4d10` kept) |

Caller completeness: retail has exactly four rel32 calls to 0x006643C0 (0x006645CF, 0x006AD9D8, 0x0082FD98, 0x0083478F; no absolute
reference, no jmp; logs/callers_006643c0.txt), held by 0x006644F0 / 0x006AD9D0 / 0x0082FD90 / 0x00834760: all four are in this run. HEAD-vs-run objects (llvm-objdump -dr) of
the four in-place rows differ only in the UpdateAction relocation spelling (and the anonymous-namespace hash, which is path dependent); those objects were deleted after the compare (disk). Grade logs: in-place rows
logs/vland_n0.log (its 0x00834760 line is the superseded in-place variant), the port logs/vland_p2.log, 0x006A4D10 logs/vland_q1.log.
0x006A4D10 is outside the brief and separable: dropping it removes its row, test, relabel line and the 0x006A4D10 move; the CThingPhysical.h
opt-in stays (the 0x00834760 port needs PeekLastPos).

R522-7 conditions (landing_beh28_uTF ruling): the in-place diffs touch only the callee's / self's access qualifier (no layout, member, base or
virtual change); each grade equals HEAD's (RELOCATION_MATCH PASS non-strict); the ports of these local-model rows are not started (0x00834760 is
ported here).

Headers (add-only, declarations only; all three in BEH's `engine/CThing*.h` set; none in BRIEF_DEF26's set):
- CThingCreatureBase.h `FABLE_RETAIL_CTHINGCREATUREBASE_UPDATEACTION` (protected UpdateAction 0x006643C0).
- CThingAICreature.h `FABLE_RETAIL_CTHINGAICREATURE_WORLDUPDATE` (WorldUpdate UAE_NXZ, protected UpdateMovement IAEXM@Z 0x008326A0).
- CThingPhysical.h `FABLE_RETAIL_CTHINGPHYSICAL_PEEKLASTPOS` (PeekLastPos 0x006A4D10).
Reused read-only: CTCWeaponTrail.h `_UPDATEWEAPONTRAILS` (not `_UPDATE`, which switches CThing.h HasTC to the materialised form:
`shr ; and cl,1 ; mov [esp+..],cl`; retail tests `test ah,10h` in place), CThing.h `_GETTC_EXPANDED` / `_MANAGERACCESS`, CWorld.h, CTCPhysicsBase.h `_LASTPOSITION`.
hdrcheck2: default and all 187 pre-existing macro checks `=same` (logs/hdrcheck2.txt). Includer proof: 2,100 includers, 2,100 SAME / 0 DIFF / 0 ERR
(logs/ppid_pp.txt). Diffs: logs/*.h.diff.

Checks: pk 0 NEQ gained (0x006643C0's one NEQ, ?IsPerformingAnyAction@CThingCreatureBase@@QBE_NXZ, is HEAD's own: HEAD objects give the same
EQ/NEQ/NOADDR); GATE2 OK 6/6; relocation symbols (logs/relocs.txt): every PDB-set symbol of the port is DEF at its landed row or is this run's
0x006643C0 / 0x006A4D10 self. land_check pre (no-claim, `T3PORT=006644f0:nf310`, see below): PASS.
T3: 0x006644F0 is named by T3 nf310 (line 1016: binder 0x008C2810's const CCombatActionBase& model). This run does not port that line and does
not touch 0x008C2810; it only rebinds 0x006644F0's UpdateAction call. The line stays open. land_check holds 0x006644F0 on it: the lander needs
the same acknowledgement (`T3PORT=006644f0:nf310` or a skip), not a close.
Tables: TABLE_CHANGES deletes `?UpdateAction@CThingCreatureBase@@QAEXXZ 006643c0 0082fd90` and `?GetCamera@CThingCreatureBase@@QBEPAVCCamera@@XZ
004c7aa0 00834760` (both witnesses in this run). DERIVED (NF501, would apply): add `?UpdateAction@CThingCreatureBase@@IAEXXZ 006643c0 006644f0`.
relabel.tsv: 0x006A4D10 CThing GetLastPosition -> CThingPhysical PeekLastPos. EXPECTED_MOVES (trksim2 after relabel + tables + derived):
0x004C7AA0 split_fixable -> agree_pdb, 0x006643C0 agree_unverified -> agree_pdb, 0x006A4D10 split_fixable -> agree_pdb.
