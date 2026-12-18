# auth11 kit a11_eb55d0: new row 0x00EB55D0 CMurderTwistAssassinGuard::Main (2026-12-18)

One new row, `?Main@CMurderTwistAssassinGuard@CV_MurderTwistFinalScript@NScript@@EAEXXZ` (Ego_r + FableWin PUBLIC32), 370 bytes,
RELOCATION_MATCH, test PASS. Gated on origin/FullDecomp 7d81a86893 by the shared `kit/land_check.sh` (`logs/land_check.log`, last line
`KIT_A11_EB55D0_GATES_PASS`). To gate: copy this folder into the tree, then `bash .../coordinator/kit/land_check.sh <kit> <out>`.

## Text
The Codex pass 32 unit `pending/2026-12-11_codex_pass32_return/t1b/00eb55d0` read as text, plus a header comment. It has **no scaffolding
helper, no pragma, no forced inline**. The pass 33 merged text took the factory addresses of CNecropolisGhost and CQ_HobbeToothContestScript,
which EXTRA_RULES 2026-12-08 forbids for new rows. That text is not used. RECONCILE's "held for object mode" listed this row on the nf88 form
(RELOCATION_MATCH, test LINK_FAIL). The pass 32 text matches without even the own-class helper, and its test passes.

Review points for main:
- `true ? (void)0 : (void)CIsThingAlive(Me);` is an **Inferred** dead conditional. Retail stores 0 to an unread word at 0x00EB55DF, which
  is the destroy flag of a conditional temporary. Without the line the body is 362 / 370 bytes. It is plain C++ with no effect. The original
  expression is unknown.
- The test (pass 32) is a statement-order model: the row's text runs against counting stand-ins, with 13 scenarios. It does not link the
  row object.

## Pick-any debt (EXTRA_RULES 2026-11-24)
- **The copy.** `??_GCIsThingAlive@NScript@@UAEPAXI@Z` is 30 bytes, against 45 at retail 0x00CDF160. It is reached through the row's own
  CIsThingAlive vftable. comdat_cmp finds it IDENTICAL to the copies that landed 0x00EBE620, 0x00E70460 and 0x00EED6B0 emit
  (`logs/PROBES_COPY.txt`, `logs/COMDAT_CMP_*`).
- **The fix probes all fail.** Three copy-EQ texts were tried: the header's forced destructor, a plain inline `~CIsThingAlive` and a forced
  one. Each gives the 45-byte copy but moves Main to 378 bytes.
- **Bookings.** `TABLE_CHANGES.tsv` binds the copy to its landed home 0x00CDF160 (no binding existed). `PK_DEBT.tsv` names emitter
  00ebe620. `T3_ADD.tsv` adds the 0x00CDF160 debt line, and the source carries a `// Pick-any:` note.

## Other gates
- **vtgate2 / VT_ACCEPT.** vtgate2 finds no RTTI vftable for CIsThingAlive or CPredicateBase, because neither has RTTI. Both tables were
  checked by hand against retail 0x012C32F0 and 0x012C2FF4; see VT_ACCEPT.tsv.
- **Link.** The row plus 5 definers (0x00E95380, 0x00CDF160, 0x00CDF120, 0x00E241B0, 0x00EBE620) give 0 LNK2005. The row does not define
  `??RCIsThingAlive`, so RECONCILE's LNK2005 against 0x00CDF120 is gone with this text.
- **Tracker.** One move: 0x00EB55D0 - -> agree_pdb.

## Landing
- Queue subject: `land: new row 0x00EB55D0 NScript::CV_MurderTwistFinalScript::CMurderTwistAssassinGuard::Main, 370 bytes RELOCATION_MATCH in clean C++ (auth11)`
- Body: `One of the 11 last unlanded functions. The Codex pass 32 text with no scaffolding helper, pragma or forced inline; the Inferred dead conditional is the GOTCHAS wf2 conditional-destruction pattern. One T3 pick-any debt copy (??_GCIsThingAlive, comdat-identical to the landed copies).`
