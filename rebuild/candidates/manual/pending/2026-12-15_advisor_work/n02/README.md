# Naming kit n02: three generated Clone rows call CCreatureAction_PickUpThingAtTable's copy constructor and define their PDB selves (the "PickUpJug" Clone family)

Staged and gated; nothing landed. In-place port of three landed rows (`OWNERS.tsv`): no new row, no table change. Audit line:
`../t03/TWO_NAMES_ONE_ADDRESS.tsv` (`??0CCreatureAction_PickUpJug@@QAE@ABV0@@Z` at 0x0084C9A0, WITNESS_WRONG: "the Clone family of 196").

## Screen of the whole Clone family (census cache at this HEAD: 427 rows whose self is a `?Clone@`)
Each Clone row's copy-constructor relocation was compared with the landed self at its target. Targets without a landed row had their first
vftable store read from the exe and looked up in retail RTTI. Only **six rows on two targets** bind a wrong name; the other 421 agree:
- The 17 self-less targets each store the vftable of the class the row names.
- The four vftable "mismatches" differ only in anonymous-namespace hashes.

So the 196-body family needs two kits, not a family series: this one, and n03 for the three Sheathe rows on 0x006A0C50. n03 is chained
separately because it also touches a class header and the Sheathe forwarders.

| target | retail first vftable store (RTTI) | landed self at the target | wrong binders |
|---|---|---|---|
| 0x0084C9A0 | 0x012753E4 CCreatureAction_PickUpThingAtTable (CCreatureAction_PickUpJug is 0x012963A4) | `??0CCreatureAction_PickUpThingAtTable@@QAE@ABV0@@Z` (FableWin) | 0x00923BB0, 0x0094B6A0, 0x0096D4D0 (this kit) |
| 0x006A0C50 | 0x0125C83C CCreatureAction_SheatheItemToInventory | `??0CCreatureAction_SheatheItemToInventory@@QAE@ABV0@@Z` | 0x006A0C90, 0x006A0CC0, 0x006A0CF0 (kit n03) |

Two sources per target: the vftable the constructor stores (exe bytes + `rtti-vtables.tsv`) and the landed self. The table witnesses
0x009680D0 / 0x0084C970 bind the same name.

## Change: each row moves onto the sibling model, so its self is the PDB name too
The three rows were generated stand-ins: a local base named `CCreatureAction_PickUpJug` with one fake `v00` slot, and a non-virtual `Clone`
returning it. Each now uses the model of the landed sibling 0x0084C970 CCreatureAction_PickUpThingAtTable::Clone:
- `engine/CCreatureActionBase.h`;
- the real base CCreatureAction_PickUpThingAtTable (local, since no class header exists for it or for the three derived classes), with its
  out-of-line copy constructor;
- `Clone` as the real public const virtual.

| row | was | now (PDB) |
|---|---|---|
| 0x00923BB0 | `?Clone@CCreatureAction_RemoveFoodFromTable@@QAEPAVCCreatureAction_PickUpJug@@XZ` | `?Clone@CCreatureAction_RemoveFoodFromTable@@UBEPAVCCreatureActionBase@@XZ` (Ego_r 0x00946D60) |
| 0x0094B6A0 | `?Clone@CCreatureAction_PickUpTankard@@QAEPAVCCreatureAction_PickUpJug@@XZ` | `?Clone@CCreatureAction_PickUpTankard@@UBEPAVCCreatureActionBase@@XZ` (Ego_r) |
| 0x0096D4D0 | `?Clone@CCreatureAction_StartEatingAtTable@@QAEPAVCCreatureAction_PickUpJug@@XZ` | `?Clone@CCreatureAction_StartEatingAtTable@@UBEPAVCCreatureActionBase@@XZ` (Ego_r) |

The graded function's bytes are unchanged. The class model changes: the real vftable and CCreatureActionBase's inline COMDATs are now
emitted. So whole-object rename equality (7c) does not apply, and new step **7d** does the proof instead:
- It checks `LEAFEQ.tsv` with `tools/leafeq.py`: the graded COMDAT equals HEAD's under the map {old self -> new self, old copy constructor -> new};
  47 bytes, 3 relocations, all three PASS.
- The rest of the object is covered by the regrade, pk_all (no NEQ gained), vtgate2 and the owner link.

`RESIDUAL_OK.tsv`: the census' only text hit for the old PickUpTankard spelling is the 0x00948880 test's own `Clone() const` abort stub,
which is the new spelling. The tests are unchanged: they are pasted-copy tests that do not link the row, the g61 test debt as before.

## Gates (`land_check.sh` = r10's advisor gate + t04's step 7c + step 7d; last line `ADV_N02_GATES_PASS`; results `logs/land_check.log`)
Regrade (strict headers + strict leaf), byte purity, pk_all, vtgate2 (owner verdict as at HEAD), 7d leaf equality, owner link, tracker
moves == `EXPECTED_MOVES.tsv` (three: 0x00923BB0 / 0x0094B6A0 / 0x0096D4D0 rtti_identified -> agree_pdb), booking. `reloc_bindings.tsv` unchanged (the wrong ctor binding was never recorded: t01 held it).

## Landing
Independent of every other kit (no header, no table line).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh n02 \
      "land: three generated Clone rows call CCreatureAction_PickUpThingAtTable's copy constructor and define their PDB selves (naming kit n02)" \
      "Callee identity: 0x0084C9A0 stores PickUpThingAtTable's vftable; the rows move onto the 0x0084C970 sibling model, graded COMDAT equal."

**vtgate2 (`VT_ACCEPT.tsv`, `logs/vt_<addr>.expected`).** Each of the three new vftables reads 69 of 70 slots OK. HEAD had a one-slot stand-in
table, BAD on slot 0. Slot 0 is a NOTE: the deleting destructor this TU emits is not byte-equal to retail's (0x00923B60 / 0x0094B350 /
0x0096D480).
- **Why:** retail inlines ~CCreatureAction_PickUpThingAtTable there (the PThingToPickUp +0xA8 destructor 0x00A01C10, then
  ~CCreatureActionBase 0x00693EF0).
- **Shapes tried:** a member-accurate base model (PThingToPickUp + Mode). With the implicit destructor, VC7.1 calls
  ~CCreatureAction_PickUpThingAtTable out of line; with an explicit inline one, it re-stores the vptr. Neither is retail's.
- **Kept:** the landed sibling's member-less model. It is a pick-any COMDAT; pk_all reads it NOADDR because those three addresses are
  landed under stand-in selves (`?..._CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z`), a follow-on in `FINDINGS.tsv`.

`T3_ADD.tsv` (added on review): the three non-retail `??_G` copies are booked as "pick-any debt (copy)" lines in `T3_PORT_QUEUE.tsv`. They read NOADDR today only because their addresses carry stand-in selves.
