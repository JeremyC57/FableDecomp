# Plan 3 kit S2_SIZE1: 24 GetSubDef<CCarryableDef> caller copies take the size-mode home's body

Staged and gated; nothing landed. Work item 1 of the N2 round 7 brief: family (a), size-mode opt-ins, starting with CCarryableDef. The home
0x005CC10E GetSubDef<CCarryableDef> is built size-mode (162 B), and its /O2 callers emitted their own 182 B pick-any copy. Those 25 pairs come from
S2_SELFIX2's `logs/DIFF_CAUSES.tsv`; this kit fixes 24 of them.
- 24 landed rows change, sources only. Their selves, graded bytes and relocations are unchanged (LEAFEQ 24 / 24).
- 8 of the rows are below 0x00840000 (0x00663990 .. 0x007EB1A0). They fall under the GetSubDef / GetDef template-copy family exception agreed with N1,
  and none is in `excl9.txt` (the K02 / K02b / N1 exclusion list).
- No shared header, table, catalog or tracker change (0 moves).
- Gated on origin/FullDecomp bd5a1182d9 (tools02g applied; `logs/GATED_AT.txt`). The run ends with `KIT_S2_SIZE1_GATES_PASS`.

## The change
The existing per-type opt-in `FABLE_RETAIL_CCARRYABLEDEF_OWNER_PASS33` of `engine/CDefClassBase_GetSubDef.h` (the size-mode `template<> inline
__declspec(noinline)` specialization, landed with 0x007EB110) is defined in each caller, right before its include of that header. None of the 24 rows
has an optimize pragma above the include, which is the block's precondition.
- 22 rows only add the define (they already used the shared header with the no-inline opt-in).
- 0x00663990 drops its row-local copy of the template body (under `auto_inline(off)`) for the shared header (S2_SIZE1-2).
- 0x00849F70 drops its row-local CCarryableDef model and template body for engine/CCarryableDef.h and the shared header (S2_SIZE1-3).
- `// Flags: none` is dropped from 0x00848500 and 0x00849F70: c32book's flags check read it as flag text against an empty catalog entry.

## comdat_cmp before -> after (`logs/COPIES_BEFORE_AFTER.tsv`)
The comparison object is the home 0x005CC10E compiled with the S2_SELFIX selection fix applied in scratch: `template <> inline` plus r16's
address-taking helper, which makes the home pick-any. That is the form the home takes once it is released. Its GetSubDef COMDAT has the same bytes and
relocations as the landed home's (sha1 c6579eb23e78, 162 B); only the selection differs (1 -> 2). The last column compares each new copy with the
landed (HEAD) home object: only `selection` differs.

| home | callers | cause | fix | after |
|---|---|---|---|---|
| 0x005CC10E GetSubDef<CCarryableDef> | 22 rows (FINDINGS -1) | /O2 body (182 B) v the size-mode home (162 B) | existing `FABLE_RETAIL_CCARRYABLEDEF_OWNER_PASS33` | IDENTICAL x22 |
| the same | 0x00663990 | the same, plus a row-local template body | header port + the same opt-in | IDENTICAL |
| the same | 0x00849F70 | the same, plus a row-local class and template body | header port + the same opt-in | IDENTICAL |

`logs/OBJ_DIFF.txt` (comdats.py, HEAD object v kit object): in every row the only COMDAT that changes is GetSubDef<CCarryableDef>, 182 B -> 162 B.

**The home stays held.** Census binders of the symbol: 31. After this kit: 27 IDENTICAL (3 already, 24 here), 1 with no copy (0x00705C30), and
3 DIFFERENT (S2_SIZE1-4): 0x00705CC0 and 0x00705D00 (stand-in bodies) and 0x00705D40 (public QAE manager model and another body shape). Those 3 go to
family (c). The home 0x005CC10E remains NODUPLICATES, so the LNK2005 against the copies stays and no selection fix follows this kit. The 7b owner link
shows the same LNK2005 count on both sides (26 lines HEAD, 26 kit, 0 symbols gained).

## Gates (`logs/land_check.log`)
- regrade 24 / 24 RELOCATION_MATCH with test PASS (strict headers + strict leaf; HDR_AS_HEAD for the 18 rows whose HEAD text has local models);
- 1e: 0 gained header-policy warnings;
- LEAFEQ 24 / 24; pk_all 0 NEQ gained; 6b 0 clashes, with 0 selection changes (tools02g);
- owner link 7b (24 rows + 0x005CC10E): 26 -> 26 LNK2005 lines, 0 symbols gained;
- tracker 0 moves, as `EXPECTED_MOVES.tsv`.

## Landing
Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SIZE1 \
      "fix: 24 GetSubDef<CCarryableDef> caller copies take the size-mode home's body through the existing PASS33 opt-in (PLAN3 kit S2_SIZE1)" \
      "PLAN3 N2 S2_SIZE1: 24 caller copies DIFFERENT -> IDENTICAL (v the selection-fixed home), LEAFEQ 24 / 24, 0 moves; home 0x005CC10E still held (3 copies left)."
