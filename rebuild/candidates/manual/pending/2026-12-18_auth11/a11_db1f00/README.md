# auth11 kit a11_db1f00: new row 0x00DB1F00 CNOVI_AffairWoman::Main (2026-12-18)

One new row, `?Main@CNOVI_AffairWoman@CQ_NewOakValeIntroScript@NScript@@EAEXXZ` (Ego_r + FableWin PUBLIC32), 2714 bytes,
RELOCATION_MATCH, test PASS. Gate base: origin/FullDecomp 383b20734b (after a11_e7b60 landed), shared `kit/land_check.sh`
(`logs/land_check.log`).

## Text
The Codex pass 32 unit `pending/2026-12-11_codex_pass32_return/t1b/00db1f00`, read as text, with one change: the opt-in
`FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR` is dropped. Without it Main is unchanged, and the
`??_GCScriptGameResourceObjectScriptedThingBase` copy reads EQ at 0x007E7520 instead of NEQ.
- **Devices.** It uses no scaffolding helper. Like landed predicate rows, it keeps a row-local `FABLE_FORCEINLINE ~CIsThingConscious` inside
  an `inline_depth(1)` region. The source carries `// Revisit: inline-depth` and `// Inline-budget:` lines (2026-12-08 ruling).
- **Constant-false prefix.** It also keeps the `if (false) {} else for (;;...)` prefix that FableWin's line records show (pass 32 PROBES).
- **Test.** The test is the pass 32 statement-order model, with 5,024 cases.

## Pick-any debt (EXTRA_RULES 2026-11-24)
- **The copy.** `??_GCIsThingConscious@NScript@@UAEPAXI@Z` is 46 bytes, against 45 at retail 0x00CDDB10. It is comdat_cmp IDENTICAL to the
  copies landed 0x00E799F0 and 0x00DB3FA0 emit.
- **Probes.** No measured text gives 45 bytes with Main unchanged (`logs/PROBES_COPY.txt`).
- **Bookings.**
  - TABLE_CHANGES binds `??_GCIsThingConscious` -> 0x00CDDB10 and `??_GCPredicateBase` -> 0x00CDDB40. The second now grades EQ, 31 bytes.
  - PK_DEBT names emitter 00e799f0.
  - T3_ADD adds the 0x00CDDB10 debt line.

## `??1CPredicateBase@NScript@@UAE@XZ` (7 bytes, `mov [ecx],0x012C2FF4 ; ret`): booked under EXTRA_RULES 2026-12-18
- **No retail home.** Retail expands the CPredicateBase destructor everywhere, and the 7 bytes occur nowhere in Fable.exe (byte search 0 hits).
- **How it is reached.** The leaf does not reference it (leafref n). It is reached only through the debt copy `??_GCIsThingConscious`,
  which calls it where retail stores the vptr, so step 5 grades it `debt-only` (bfb99fba78).
- **Same copy already landed.** It is comdat_cmp IDENTICAL to the copies 0x00E799F0 and 0x00DB3FA0 already emit.
- **Booking.** NOHOME_BOOK.tsv books it `emitter:00e799f0` (the shape the 2026-12-18 rule requires), and T3_ADD carries a
  `pick-any debt (copy)` line tied to the 0x00CDDB10 debt. a11_cfbdf0 books the same symbol with the same shape.

## Landing
- Queue subject: `land: 0x00DB1F00 CNOVI_AffairWoman::Main on its PDB name, with the CIsThingConscious scalar copy as pick-any debt (auth11 kit a11_db1f00)`
- Body: `New row 0x00DB1F00 ?Main@CNOVI_AffairWoman@CQ_NewOakValeIntroScript@NScript@@EAEXXZ (Ego_r + FableWin), 2714 bytes RELOCATION_MATCH, test PASS, from the Codex pass 32 text without the ScriptedThingBase out-of-line-dtor opt-in and with no scaffolding helper. Its 46-byte ??_GCIsThingConscious copy is identical to the copies 0x00E799F0 and 0x00DB3FA0 emit (2026-11-24 debt, T3 0x00CDDB10); two bindings added (0x00CDDB10, 0x00CDDB40). The 7-byte ??1CPredicateBase copy, reached only through that debt copy, is booked emitter:00e799f0 (EXTRA_RULES 2026-12-18, NOHOME_BOOK + T3).`
