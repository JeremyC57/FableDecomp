# Agent DEF16 (2026-12-06): the def lane after DEF15 (worktree $S/w23/wt_DEF16, HEAD be10a8ecc9)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/d17 | 0x0067C020 / 0x0067C110 / 0x0067C200 GFSerialiseMapBinaryIn port, 0x0067B820 -> one-argument Transfer<CReactionFrequencyTraitsArray>, 0x004ECD6B -> GFSerialiseMapBinaryOut (PRIORITY def17) + TABLE_CHANGES delete x10 + relabel x2 + header opt-in | READY with RULINGS 1: RM PASS strict x5, pk 0 NEQ x5 (HEAD 2 NEQ on each map row), vtgate 0 vftables, hdrcheck2 =same, ppcheck 5 includers same, relsym 3 UNDEF intended, tracker = EXPECTED_MOVES (11), land_check pre: claim-only FAIL, rest PASS with nf311 released |
| held/0067bfb0 | 0x0067BFB0 -> Transfer<std::list<CReactionMatch*> > | HELD: one null store off (116 v 108), RULINGS 2 |

5 run rows, 0 new rows. Not run (context): scope 2 (CWorld tier-1b 0x0062A180 / AE50 / B8E0 / BB70 / D190 / CBB0), scope 3 (0x013B8A98 / 0x013B8AAC census,
DEF15's five-run plan stands), scope 4 (t1b quest-script rows). I ran no git command and wrote only under $A.

**Header:** engine/CReactionFrequencyTraitsArray.h, new add-only opt-in FABLE_RETAIL_CPERSISTTRAITS_REACTIONFREQUENCYTRAITSARRAY_BINARY (not in BRIEF_BEH19's
set; named for 0x0067B820 by the landing_def15_orm follow-ups). The size assert was already pinned (`FABLE_STATIC_ASSERT_AT(15, ...)`). No other header edited.

**Landing order:** runs/d17 as one commit (five rows + HEADERS/engine/CReactionFrequencyTraitsArray.h + TABLE_CHANGES + relabel.tsv), then close T3 nf311 line
1117 (0x004ECD6B). 0x0067BFB0 waits for RULINGS 2.

## Findings / recipes
- **cmpfull.sh hides a whole class of diffs:** its filter drops every line ending in `0x0`, so an extra `mov dword [esp+8],0` vanished (0x0067BFB0 looked
  equal; vland DIFFER). Use cmpfn.sh (count + mnemonics) together with cmpfull, or grade.
- **Pick-any copies of the generic CPersistTraits<E>::TransferBinaryIn in an /O2 template leaf:** the instance takes the TU's end mode, so where the
  owner is a frame size-mode body (0x0045E011 / 0x0045ED25) give a per-type `template<> __declspec(noinline) inline` specialisation of the same body
  between `optimize("y",off)` + `("s",on)` and `("",on)` (GOTCHAS 2026-11-24); leaf unchanged. Where the owner is /O2 (0x0067AA40) the generic Read form
  still swapped its two early-return blocks; the ReadSLONG form (`val = (T)is.ReadSLONG()`, the header's PASS22 generic body) lays them out as retail.
- **/O2 expands the visible generic float traits** (0x0067C200) where retail calls 0x0040EFB0: a noinline specialisation of the generic body keeps it a call
  with the traits homed on the pair's first word (frame 0x18, as retail).
- **Size-mode template rows: put `#pragma optimize("s", on)` after the includes** (0x004ECD6B). The template leaf still builds in /Os (end-of-TU mode),
  while header-defined non-template inlines emitted as pick-any copies (`_Rb_tree_base_iterator::operator!=`, 0x0041C830, 22 B /O2) keep their /O2 body.
- **GFSerialiseMapBinaryIn<E, EOpinionReactionType> spellings:** VC7.1 with the 4-argument STLport map emits exactly the PDB `@4@` back-reference for
  <EOpinionAttitudeType> / <EOpinionTargetingConditionType>, `@3@` for <float> and GFSerialiseMapBinaryOut<float, EOpinionAttitudeType>.
- **0x004AB420 is ~_List_base, not ~list** (0x0067BC90 / 0x004AC000 are `jmp 0x004AB420` ~list copies): FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
  gives the call and a copy equal to it by mnemonics. The PDBs' ??1?$list is Dinkumware, so FableWin's ??1?$list@PAVCReactionMatch... is not its name.
- 0x0067BFB0's remaining diff: STLport's `_List_base(const _Alloc&) : _M_node(alloc, 0)` stores the null before allocate; retail does not. Same with
  DTOR_DECL_ONLY, BASE_CONVERT_ALLOCATOR, and the traits without FABLE_RETAIL_CPERSISTTRAITS (implicit ctor / dtor).
- gen/ = DEF15's set retargeted (agentDEF16, wt_DEF16). Tracker: trk/base v trk/d17 (rows substituted, reloc_bindings less the 10 deletes); trk/d17r adds a
  relabelled functions.tsv and reads the same (0x004ECD6B's catalog_standin comes from the catalog, which relabel.tsv fixes at landing: T0 fix=catalog).
