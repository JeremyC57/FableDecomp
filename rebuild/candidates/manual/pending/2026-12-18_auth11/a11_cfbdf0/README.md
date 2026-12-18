# auth11 kit a11_cfbdf0: new row 0x00CFBDF0 CNecropolisGhost::Main (2026-12-18)

One new row: `?Main@CNecropolisGhost@CQ_AwakeningTheOracleScript@NScript@@EAEXXZ` (named in Ego_r and FableWin PUBLIC32).
- 2317 bytes, RELOCATION_MATCH, test PASS.
- Gate base: origin/FullDecomp 383b20734b, run with the shared `kit/land_check.sh` (`logs/land_check.log`).

## Text
Source: the Codex pass 32 unit `pending/2026-12-11_codex_pass32_return/t1b/00cfbdf0`, read as text, plus a header comment.
- **Helpers.** It uses no scaffolding helper and no factory address.
- **Inline depth.** It has one `inline_depth(1)` region around the row-local `FABLE_FORCEINLINE CScriptThing::operator=`.
  - This is an accepted device under the 2026-12-08 ruling.
  - The source carries the `// Revisit: inline-depth` and `// Inline-budget:` lines.
- **Constant-false prefix.** It keeps the constant-false for-loop prefix that FableWin's line records show at +0x203 and +0x957.

## Pick-any debt (EXTRA_RULES 2026-11-24)
- **The copy.** `??_GCIsThingAlive@NScript@@UAEPAXI@Z` is 46 bytes, against 45 at retail 0x00CDF160.
  - It is comdat_cmp IDENTICAL to the copy landed 0x00DA71E0 emits.
  - 0x00DA7D30's copy is DIFFERENT.
- **Records.**
  - PK_DEBT names emitter 00da71e0.
  - T3_ADD adds the 0x00CDF160 line.
  - TABLE_CHANGES adds `??_GCPredicateBase` -> 0x00CDDB40, which now grades EQ.
  - The `??_GCIsThingAlive` -> 0x00CDF160 binding was already added by a11_eb55d0.

## `??1CPredicateBase@NScript@@UAE@XZ` (7 bytes): booked under EXTRA_RULES 2026-12-18
- **Retail has no out-of-line body** (byte search: 0 hits).
- **How it is reached.** Only through the debt copy above, so step 5 grades it `debt-only`.
- **Same copy already landed.** It is comdat_cmp IDENTICAL to 0x00E799F0, 0x00DB3FA0 and 0x00DA71E0.
- **Booking.**
  - NOHOME_BOOK.tsv books it as `emitter:00e799f0`. That is the same shape as the a11_db1f00 booking, so either kit can land first.
  - T3_ADD carries a `pick-any debt (copy)` line tied to the 0x00CDF160 debt.

## vtgate2
vtgate2 finds no RTTI locator for CIsThingAlive / CPredicateBase. VT_ACCEPT records a hand check against retail:
- `??_7CIsThingAlive` 0x012C32F0: 00cdf120 ??R, 00cdf130 Clone, 00cdf160 ??_G.
- `??_7CPredicateBase` 0x012C2FF4: _purecall x2, 00cddb40 ??_G.

a11_eb55d0 recorded the same verdict.

## Landing
- Queue subject: `land: 0x00CFBDF0 CNecropolisGhost::Main on its PDB name, with the CIsThingAlive scalar copy as pick-any debt (auth11 kit a11_cfbdf0)`
- Body: `New row 0x00CFBDF0 ?Main@CNecropolisGhost@CQ_AwakeningTheOracleScript@NScript@@EAEXXZ (Ego_r + FableWin), 2317 bytes RELOCATION_MATCH, test PASS, from the Codex pass 32 text with no scaffolding helper (one accepted inline_depth(1) region). Its 46-byte ??_GCIsThingAlive copy is identical to the one 0x00DA71E0 emits (2026-11-24 debt, T3 0x00CDF160); binding ??_GCPredicateBase -> 0x00CDDB40 added; the 7-byte ??1CPredicateBase copy reached only through that debt copy is booked emitter:00e799f0 (EXTRA_RULES 2026-12-18).`
