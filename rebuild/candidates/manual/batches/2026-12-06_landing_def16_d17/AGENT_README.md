# runs/d17 (agent DEF16, 2026-12-06): PRIORITY def17, five callee respells onto the shared headers

land_scripted run dir, 5 rows, worktree wt_DEF16 (HEAD be10a8ecc9). One header change (add-only opt-in, HEADERS/engine/CReactionFrequencyTraitsArray.h).
Land the five rows in one commit with the header, the 10 TABLE_CHANGES deletes and relabel.tsv; release T3 nf311 line 1117 (0x004ECD6B: this run
respells that row, land_check `REL=nf311`). 0x0067BFB0 (the sixth def17 row) is HELD (../../held/0067bfb0/DIFF.txt: one extra null store, 116 v 108).

- **0x0067C020 / 0x0067C110 / 0x0067C200 GFSerialiseMapBinaryIn<V, EOpinionReactionType> (R522-7 port):** off the row-local std::map / pair /
  CPersistTraits / stream models and their made-up same-TU traits bodies (`*out = (E)stream.position`) onto engine/CPersistTraits.h
  FABLE_RETAIL_GFSERIALISEMAPBINARYIN with the generic traits body visible (FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY), the 0x00632B90 recipe; clear()
  inline as retail. Self = the Ego_r + FableWin spelling, which VC7.1 emits as-is with the 4-argument STLport map (`...@4@@std@@@Z` for C020 / C110:
  DEF15 NAME_FIXES 1-2 wrote `@3@`, a typo; the binder 0x00679740 already relocates against `@4@`). /O2 as retail. Pick-any copies (pk 0 NEQ x3,
  HEAD 2 NEQ x3): the key traits <EOpinionReactionType> (all three) and C020's <EOpinionAttitudeType> are per-type `template<> __declspec(noinline)
  inline` specialisations of the same generic body between `optimize("y",off)` / `("s",on)` ... `("",on)` (GOTCHAS 2026-11-24, nf349 form: their
  owners 0x0045E011 / 0x0045ED25 are frame size-mode bodies); C110's <EOpinionTargetingConditionType> is the generic ReadSLONG form (the header's
  PASS22 generic body) so its two early-return blocks lie as in the /O2 owner 0x0067AA40 (the Read form swaps them: pk NEQ); C200's float traits is
  the generic body as a noinline specialisation, as retail calls 0x0040EFB0 out of line (/O2 would expand it). Each leaf unchanged by the blocks.
- **0x0067B820 (R522-7 port + respell):** `?TransferBinary_0067b820@CPersistContext@@QAEXAAVCReactionFrequencyTraitsArray@@@Z` (descriptive) ->
  `??$Transfer@VCReactionFrequencyTraitsArray@@@CPersistContext@@QAEXAAVCReactionFrequencyTraitsArray@@@Z`, the TLC one-argument form (DEF15 ruling 3;
  the binder 0x00679740 calls it). Shared body FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BINARY_BODY over engine/CReactionFrequencyTraitsArray.h
  (FABLE_RETAIL_CREACTIONFREQUENCYTRAITSARRAY_CTOR: the inline zero loop, the out-of-line dtor 0x0067A520) plus the NEW opt-in
  FABLE_RETAIL_CPERSISTTRAITS_REACTIONFREQUENCYTRAITSARRAY_BINARY (TransferBinaryIn / TransferBinaryOut declarations, Ego_r + FableWin spellings).
- **0x004ECD6B (respell, DEF15 NAME_FIXES 6):** the descriptive C stub `WriteState_004ecd6b` over a local STree -> FableWin (one PDB)
  `??$GFSerialiseMapBinaryOut@MW4EOpinionAttitudeType@@...@3@@std@@@Z`, the map writer template in the 0x006DC350 form on stlport/fable_map.h +
  engine/CPersistTraits.h (FABLE_RETAIL_CPERSISTTRAITS_FLOAT_CLASS: WriteFloat). `#pragma optimize("s", on)` after the includes, so the header's
  non-template inlines (the emitted _Rb_tree_base_iterator::operator!= copy of 0x0041C830) stay /O2 (pk NEQ with the pragma first).
- **Checks:** strict RELOCATION_MATCH PASS x5 (HEAD strict: HEADER_POLICY x5); pk 0 NEQ x5 (evidence/PK.txt); vtgate 0 vftables; hdrcheck2 =same;
  ppcheck 5 includers 0 differ; relsym 3 UNDEF not in PDB sets / bindings, all intended (the STLport `_Rb_tree::insert_unique` callee of each map
  row: STLport spelling, the PDBs carry Dinkumware); land_check pre: claim-only FAIL, rest PASS with nf311 released (evidence/land_check_*.txt).
- **Tables:** TABLE_CHANGES deletes the 10 made-up binder lines the three map rows witnessed (3-argument `?$map` _M_erase / insert, the QBE /
  pointer traits forms for 0x0045E011 / 0x0045ED25 / 0x0067AA40 / 0x0040EFB0). EXPECTED_MOVES: 11 moves measured (trk sandbox, deletes only).
  0x0040EFB0 stays split_fixable: its own row defines a made-up `?TransferBinaryIn@?$CPersistTraits@M@@QBEXPAUCMemoryDataInputStreamReader@@PAM@Z`
  (NAME_FIXES). The leaf relocations bind new lines (the lander derives them): the PDB traits members, `_Rb_tree::_M_erase` / `insert_unique`,
  `_Rb_global<bool>::_M_increment` (0x004292C0), ??1CReactionFrequencyTraitsArray, the Transfer / GFSerialise callees.

Note: evidence/grade_*.txt were graded with six rows (0x0067BFB0 included, DIFFER: held, ../../held/0067bfb0); its lines are not part of this run. pk: every leaf-referenced copy is EQ at its owner (0x0045E011, 0x0045ED25, 0x0067AA40, 0x0040EFB0, 0x0067A7C0 / A800 / A840, 0x004292C0; 0x0041C830 EQ, not leaf-referenced), the rest NOADDR (inline helpers with no retail out-of-line copy): this is the symeq census of the emitted copies. All .text sections are COMDAT any (objdump LINK_ONCE_DISCARD), so the traits specialisations link beside their explicit-instantiation owners. vftables: 0 in all five objects.
