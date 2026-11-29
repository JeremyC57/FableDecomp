# NF500 measurements (no landing). Working tree after the HP5 landing; tracker = tracker/ns500.py (git-free), rec work/trk_pre/rec.json

## M1. The vtunit route over the constructor-adjacent deleting destructors (item 1, R499-1 rate)
`tools/vtcand500.py`: tracker `rtti_identified` addresses whose RTTI name is `??_G` / `??_E` of a global class X and whose retail catalog
predecessor is labelled `X::X`: **104** (NF499 counted 101 on an older tree). 3 are the pilot (v1), 101 were screened with
`vtunit500.py prep` (no compile, work/vt_s1/SCREEN.tsv): **2 READY** (C3DClothPrimitive, CEngineLandscapeMeshBuilder), 99 HOLD.
Gated (batch v2): CEngineLandscapeMeshBuilder ACCEPT (every gate PASS, no ruling); C3DClothPrimitive HOLD (census: the other constructor
0x00AC3E00 emits a byte-NEQ `??_GC3DClothPrimitive` with the implicit destructor inlined: R491-6). So the route lands 4 of 104 today
(3 on ruling R500-1, 1 clean).

**The rate measures this screen's limits, not R499-6.** Two of the holds are restrictions coded into the pilot route, not R499-6
conditions: (a) one vftable slot only; (b) the retail body's first call must be the class's OWN destructor `??1X@@UAE@XZ` (the
declaration route). Cross-tab of the 101 (slots x callee kind x callee status x owner status x ddtor length):

| n | slots | retail callee | callee tracker | owner | ddtor body |
|---:|---|---|---|---|---|
| 42 | multi | a base destructor (~X implicit) | split_pdb_multi | agree_pdb | > 30 B |
| 10 | multi | base | split_fixable | agree_pdb | > 30 B |
| 8 | multi | base | split_unknown | agree_pdb | > 30 B |
| 6 | multi | base | split_fixable | agree_pdb | 30 B |
| 6 | multi | own ~X | agree_pdb `??1X@@UAE@XZ` | agree_pdb | > 30 B |
| 5 | multi | base | agree_pdb | agree_pdb | > 30 B |
| 5 | multi | own ~X | split_unknown | agree_pdb | > 30 B |
| 4 | multi | base | split_pdb_multi | split_fixable | > 30 B |
| 2 | 1 | base | split_fixable | agree_pdb | 30 B |
| 2 | multi | base | split_pdb_multi | agree_unverified | > 30 B |
| 2 | multi | base | agree_pdb | agree_pdb | 30 B |
| 2 | 1 | own ~X | agree_pdb `??1X@@UAE@XZ` | agree_pdb | 30 B (the 2 READY) |
| 2 | 1 | base | split_pdb_multi | agree_pdb | > 30 B |
| 5 | (single lines) | | | | |

Body length: 17 of the 101 are the 30-byte scalar body, 70 are 31..40 B, 14 longer. The callee read is the first E8 / E9 in the retail
body, which is the destructor call for the 30-byte shape; for longer bodies (an inlined destructor) it is the first call of that inlined
body, so the "base destructor" class above is "the deleting destructor inlines ~X and its first call is a base / member destructor".

**One address holds 48 classes:** 0x00A01C10 `CBaseIntelligentPointer::~CBaseIntelligentPointer` is split_pdb_multi (spellings
`??1CBaseIntelligentPointer@@UAE@XZ`, `??1BaseIntelligentPointer@@UAE@XZ`, a `CIntelligentPointer<...>` instance, ...). Next: 0x008FD288
`~CAIStateGroupBase` split_fixable (7: a `_ForwardTarget_008fd288` stand-in), 0x0099A410 `~CInitBaseClass` split_fixable (3),
0x008FE5DD split_unknown (3), 0x0062E900 `~CCombatActionBase` agree_pdb (3), 0x0099A300 `~CBaseClassNonCopyable` split_pdb_multi (3).

**Next routes (not built):**
1. multi-slot vftables (94 of 101; 7 have one slot): the check is that each `??_7X` relocation symbol of the owner object equals the tracker self at that
   slot's retail address (rtti-vtables-full), in slot order;
2. implicit destructor (the retail callee is a base / member destructor in 85 of 101): no owner declaration; the gate is that every callee the `??_G` COMDAT binds
   equals its address's self; it waits for 0x00A01C10's split first (one coordinator line).

## M2. Stream B member renames (508, SCREEN_BE `B / member_rename`): how many are generator-ready?
All 508 are `rtti_identified` now (the RTTI slot names a member the row's self does not spell). `tools/prescreen500.py --stream B`
(prescreen499 with the B freshness test: rtti == target, self unchanged): work/pre_B/PRESCREEN.tsv.

| Verdict | n | detail |
|---|---:|---|
| READY access | 273 | access / const / virtual / return in the row's own model |
| READY flatten | 1 | |
| READY sr491 | 1 | |
| family | 128 | val enum 38, ref other class -> PDB class 35, ptr->ref other type 15, val->ref other type 13, ... |
| shape | 56 | c_symbol 51, rename 5 |
| two_edit | 23 | |
| header | 12 | a header declares the old signature (HP lane) |
| identity | 12 | overloads_2 10, overloads_3 1, overloads_5 1 |
| thin / stay_off | 1 / 1 | |

Pre-screen READY = 275.

**M2b. Generator stage (gen499 `gen projB --no-census`, access499 `--gen-only`, no compile; work/g_projB/LEDGER.tsv): 0 of 275 generated.**

| access499 / flatten / sr491 decline | n |
|---|---:|
| virtual target, the local model has a base clause (R484-1 covers only a model without one) | 114 |
| not a --wide candidate (no single near PDB symbol / identity) | 82 |
| virtual target, the local model has no leading vptr slot | 30 |
| the declaration does not start its line | 20 |
| 0 local definitions of the class (the class comes from a header: CMouseDX 11, CMemoryAllocatorFixedSize 8, CProgressDisplay 1, ...) | 21 |
| identity: the PDB name is claimed by another address | 4 |
| flatten: the row's own test calls the old free function (F499-9) | 1 |
| sr491: unit hold | 1 |

So stream B's 508 member renames are generator-ready for 0 with gen499 as it stands; 144 of the 275 declines are the one virtual-flip rule (114 + 30). They are mostly virtual-member flips (the RTTI slot names a `U` /
`virtual` member): the next route is R484-1 extended to a local model with a base clause (layout check: the base supplies the vptr), then
the header-class rows (HP lane) and the 20 multi-declaration lines (a parser fix).

## M3. The "retype family, no route" holds: how many does the R499-4 cast cover?
Stream E family holds at the current tree: **225** (NF499: 226). `tools/famcast500.py` classifies every differing position
(work/FAMCAST_E.tsv). A row is COVERED when every differing position is a same-class pointer <-> reference swap or a cast to a base the
old class derives from at offset 0 (rtti_bases.tsv), with the rest already-ruled families; CANDIDATE when some position needs a per-row
check that the old (made-up / stand-in) type is the row's local model of the PDB class (or a downcast); UNCOVERED otherwise.

| Rows | n |
|---|---:|
| COVERED by the R499-4 cast | **14** |
| CANDIDATE (a per-row model check decides) | **85** |
| not casts (UNCOVERED) | **126** |

Positions: madeup_model 100 (the old type names no Ego_r type: a made-up local model), enum 56, by_value 47, void_ptr 43, cast_same 26,
ruled 23, scalar_to_class 19, cast_base 18, other_class 9 (two unrelated real classes), standin_model 7, fnptr 6, cast_derived 6.
UNCOVERED by blocking sub-shape: enum 45, void* 29, by-value class 17, other real class 8, function-pointer convention 6, scalar ->
class 6, mixed 15. Caveat: "made-up" is tested against Ego_r types (struct_layouts_egor @STRUCT + rtti_bases) only, so a FableWin-only
class would count as made-up.
