# Agent BEH45 (2026-12-07): behaviour lane after BEH44 (worktree wt_BEH45)

Tools: BEH44's tools/ copied and repointed (agentBEH45 / wt_BEH45 / claim tag BEH45); work/slots/gen.py (the 15 slot-self rows). git: none run
(naming_status under the `nogit` shim; lcnc.sh drops it for land_check). tools/env.sh (sourced by every grade / compile / land_check script) waits while
$S/LANDING_IN_PROGRESS exists; lcnc.sh waits again before land_check. No background job left; no lvw* dir left; trk/rec.json is the HEAD tracker baseline.
Headers (each run's HEADERS/ is authoritative; none in BRIEF_DEF37.md's set or named in any DEF brief; stlport/fable_containers.h, DEF37's, is NOT
edited, only its existing opt-ins used): engine/CCombatSequenceBase.h (uLC = uLC2, byte-identical: NEW `_CTOR`, `_CLONEACTIONS`),
engine/CCreatureAction_LeapBack.h and _TrollSwipe.h (uCT: NEW declaration-only `_CTOR`). All add-only; every later assert already pinned.

## Landing order (each run grades on HEAD alone; dependencies noted)
1. **runs/uLC** (ACCEPT 19/19, READY; land_check pre (no-claim) PASS with T3PORT="<a>:nf324" for the 15 slot rows) -- the CCombatSequenceBase
   lifecycle rows ~dtor 0x008B0A60 / ??_G 0x008B3430 / CCombatSequenceGeneric::OnCreateSpecial 0x008B0B60 on the shared header's
   `std::vector<CCombatAction>` (scope 1), the 15 base slot selves the emitted ??_7 needs (stand-ins -> PDB members, retiring 15 nf324 T3 lines:
   T3_PULL.tsv), the 0x008B0650 catalog label (relabel.tsv). TABLE_CHANGES 1 delete. 15 moves rtti_identified -> agree_pdb.
2. **runs/uSF** (ACCEPT 3/3, READY; PASS) -- 0x008B3010 / 0x008B25C0 made-up selves -> STLport spellings (explicit instantiation of the shared
   bodies), 0x006926B0's stale self line. After uLC: 0x008B3010 and 0x008B25C0 split_unknown -> agree_std (alone: 0x008B25C0 only).
3. **runs/uCT** (ACCEPT 6/6, READY; PASS) -- scope 2: LeapBack / TrollSwipe ctor COMDAT copies to the reference form, four ??_G selves. 6 moves
   -> agree_pdb. Independent of 1-2.
4. **runs/uLC2** (ACCEPT 2/2, HELD by land_check on T3 nf293 / nf303; PASS with those two skipped) -- the ctor 0x008B0AB0 and PushAction
   0x008B0B10. After uLC (same header; the ctor's ??_7 binds only with uLC's slot selves). RULINGS_NEEDED 1.
COMBINED_EXPECTED_MOVES.tsv: trksim2 over uLC + uSF + uCT together (23 moves). No HAND_TABLE_CHANGES, no derived `??_E` slot line, no
DESCRIPTIVE_NAMES (every new name is a PDB or plain std:: spelling; the uCT unnamed-namespace helpers have no address, as in landed 0x006F8010;
OnCreateSpecial's TSequenceCreator typedef is HEAD's), no R522-7 in-place rename (all ports; 0x006926B0 is a self-table correction with its
source unchanged). No pool batch.

## Gates (30 rows graded; 28 ready, 2 T3-held)
Strict headers + strict leaf 30/30 first attempt (plus 0x0097CF90 EQ, held); pk_all NEQ=0 on all but 0x008B0B60 (two NEQ pick-any copies that
HEAD's object has too: not gained); vtgate2: uSF / uCT all OK against HEAD; uLC 17/19 against HEAD, the two vtable emitters 19/19 OK with uLC's
SELF_SYMBOLS as VTG_EXTRA (the 15 slot selves the run respells); uLC2's ctor 19/19 OK with the same VTG_EXTRA; hdrcheck2 default and every macro
`=same`; includer proofs 221/221 (CCombatSequenceBase.h) and 14/14 (action headers) SAME; wsweep nothing missing; relocation symbols in each
run's logs/relocs.txt; land_check pre (no-claim) PASS x3 (+ uLC2 PASS with its T3 lines skipped); ppcheck n/a (no Alloc row).

## Recipe notes
- **The shared STLport vector reproduces retail's CCombatSequenceBase TU** with existing opt-ins only: FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
  (__destroy_aux 0x008B3010 out of line, body visible: tags homed in a dead argument / frame slot), FABLE_RETAIL_STLP_COPY_NOINLINE (__copy
  0x008B25C0), FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA (pick-any ReleaseData EQ 0x0085A640), and for PushAction FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
  (retail leaf, no NEQ overflow copy). OnCreateSpecial keeps HEAD's macro set: RELEASEDATA or OVERFLOW_DECL_ONLY there change its leaf.
- With the out-of-line dtor defined in the TU, VC7.1 expands it into ??_G by itself (HEAD's __forceinline workaround came from its hand-written vector).
- The shared class keeps its members private, so derived code goes through the PDB accessors: GetCreature / GetTarget, and CreateCalled through the
  qualified CCombatSequenceBase::OnCreate() (0x008B0650 `mov byte [ecx+24h],1`) -- the same bytes.
- A ported row that emits a base vtable needs every slot self in PDB spelling: here the 15 CCombatSequenceBase stand-ins (all T3 nf324 "port"/"held"
  lines, now portable because the header has the non-PASS `_VIRTUALS` switch). Enum constants as the landed overrides cast them (no enumerator names
  in any PDB set); GetZone's 0x80 is COMBAT_ZONE_OUTER_RING.
- STL COMDAT selves port by explicit instantiation of the shared header body (uSF).
- Brief note: BRIEF_BEH45 pairs 0x008B0B60 / 0x008B3430 with the wrong labels (0x008B0B60 is OnCreateSpecial, 0x008B3430 the ??_G). PushAction is 80
  bytes, OnCreateSpecial 432, TrollSwipe's ctor 58 (manifest lengths shorter).

## Gaps to note
- 0x008B3350 vector<CCombatAction>::_M_insert_overflow (named by the brief as code the header vector should reproduce): the shared header's
  overflow body is NEQ against it in every mix tried (default inline, FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE, that + FABLE_STLP_OUTOFLINE_UNINIT_COPY /
  _FILL_N), so 0x008B3350 stays on its landed row-local std and PushAction calls it declaration-only (OVERFLOW_DECL_ONLY). OnCreateSpecial's
  object emits the NEQ copy exactly as HEAD's did (symeq equal).
- uLC lands CCombatSequenceBase.h's `_CTOR` opt-in with no user until uLC2 is released (ruling 1).

## Not done (HELD.tsv)
0x0097CF90 (vtable slots Clone / IsBlockable; ruling 2), 0x00693B30 / 0x00693C70 + 0x013BA8B4 (large ctors; 0x00693B30 is a T3 family unit),
0x00C26240, scope 3-4, the pool. All for context.
