# Naming kit n11: 0x0122AAD0 is the `_$E2` atexit destructor of 0x012243D0's unit (Option S thin row); 0x00C27BC0's files take its name

Staged and gated; nothing landed. Step 1 leftovers 0x0122AAD0 and the 0x00C27BC0 file / catalog rename. Two in-place owners; no new row; no
table change.

## 0x0122AAD0 `dynamic atexit destructor for 'CNavQuadTree::BlockedNode''
- **Identity.** Ego_r 0x0101E8B0 / FableWin 0x04012B30 name it (undecorated). The dynamic initializer 0x012243D0 (`_$E1`, landed) pushes
  0x0122AAD0 to `_atexit`; the body is the implicit ~CNavBlockedQuadTreeNode on the static (CANavQuadTreeNode vftable 0x0129CBBC store,
  tail jump to ~CBaseClassNonCopyable 0x0099A300).
- **Was:** a free function under the propagated manifest label `?Cons_val_std_allocator_std_pair_EHeroMorphType_CParticleMorphs_...@@YIXXZ`
  (nothing to do with CParticleMorphs; label_trust candidate in r07 FINDINGS).
- **Now:** VC7.1 spells the atexit destructor of a static as the TU-local `_$E2` in the TU that defines the static (the table already binds
  `_$E2 -> 0122aad0` from 0x012243D0, t02). The row becomes an Option S thin row that includes 0x012243D0's unit with no code of its own
  (the nf251 / NF422 pattern; same-object evidence: the compiler emits `_$E1` / `_$E2` together for one static, and `_$E1` registers
  this address). `OPTION_S.tsv` (thin 0x0122AAD0, parent 0x012243D0) keeps one object per TU in the links.
- **Proof.** 7d LEAFEQ: 0x012243D0's `_$E2` equals HEAD's stand-in function, 20 bytes and 4 relocations, with no map needed beyond the leaf
  pair. Regrade of `_$E2` strict leaf (as 0x012292E0 already grades `_$E2`).
- **Metadata.** File and test renamed to `CNavQuadTree_dynamicatexitdestructorBlockedNode_0122aad0*` (Module CNavQuadTree, new behaviour model
  test, PassPattern `0122aad0_TEST PASS`), `SELF_SYMBOLS.tsv` `_$E2`, `RENAMED.tsv`, labels line.
- **Tracker:** split_unknown -> standin. The tracker reads a bare `_$E2` self as open until `rebuild/oracles/compiler_local_pairs.tsv` carries
  the pair record (initializer, destructor, object, storage, release). That record needs the static's storage spelling, still in dispute
  (`?BlockedNode@CNavQuadTree@@2...` in the table v RULINGS Q5's private `@0`: the nav kit N1), so it is not added here.

- **vtgate2 (`VT_ACCEPT.tsv`).** The thin row's object is the parent's unit, whose row-local nav models emit 1-slot tables for
  0x0129CBBC / 0x0129DD3C (GATE2 BAD, the parent's own verdict); HEAD's free function used the shared nav headers and emitted the full
  table. No text of this row enters the final link (one object per TU), so the verdict is recorded (`logs/vt_0122aad0.expected`, from the
  tools01 vtgate2) and a T3 line asks for the parent's header port (`T3_ADD.tsv`, with nav kit N1).

## 0x00C27BC0 file names
The row defines `?GetGainSendFaders@CSoundPlayParameterOverride@@QBEGG@Z` (descriptive_names.tsv, its Leaf line and the census self), but its files
were still `CMaskedChickenSign_GetWordC_00c27bc0*`. Renamed to `CSoundPlayParameterOverride_GetGainSendFaders_00c27bc0*` (CATALOG_EDITS
Source / TestSource); the behaviour test's model classes are respelt to the same names. The source text is unchanged, so the object is
unchanged (7c, empty map). Its stale second self_symbols.tsv line (`?GetWordC@CMaskedChickenSign@@QBEGG@Z`) goes in the stale-line kit.

## Gates (`land_check.sh` = r10's advisor gate + 7c + 7d; last line `ADV_N11_GATES_PASS`; results `logs/land_check.log`)
Regrade of both owners (strict headers + strict leaf), byte purity, pk_all, vtgate2 (`VT_ACCEPT.tsv` for 0x0122AAD0), 7c (0x00C27BC0) / 7d (0x0122AAD0), owner link (one object
per TU), residual-binder census, tracker moves == `EXPECTED_MOVES.tsv`, booking. `reloc_bindings.tsv` unchanged.

## Landing
Independent of the other kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh n11 \
      "land: 0x0122AAD0 is the _\$E2 atexit destructor of CNavQuadTree::BlockedNode's unit, a thin row of 0x012243D0; 0x00C27BC0's files take its landed name (naming kit n11)" \
      "Step 1 leftovers: the propagated CParticleMorphs label goes; graded bytes and relocations equal (LEAFEQ)."
