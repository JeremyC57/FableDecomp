# Naming kit n07: the GameCODA names of two CEAXListener members, EAX4FXSlot 0x00C68F90 (self + 3 callers) and DeleteChangesList 0x00C60410 (4 callers)

Staged and gated; nothing landed. These are the rows agents' naming notes on 0x00C60410 / 0x00C60AF0 (ClearEvents v the self
DeleteChangesList) and 0x00C68F90 (SetEffectProperty_00c68f90; "the SDK name is likely EAX4FXSlot"). In-place, 7 owners (`OWNERS.tsv`),
one file rename, two table lines.

## Evidence (no PDB covers the libpk / GameCODA audio code: the SDK is the one source, so EAX4FXSlot gets a descriptive line)
- **0x00C68F90 = `?EAX4FXSlot@CEAXListener@@QAEHKKPAXKPAPAU_CHANGES@@@Z`.**
  - *SDK:* the decorated name is a CEAXListener member in GameCODA 2.10 `CODAApi.lib` (`strings` of the lib; the same member list has
    EAX4Context, GetEAX4FXSlot, SetEAX4FXSlot*).
  - *Body:* an EAX 4 FX-slot property set. `slot < 4` indexes the four FX slots, reverb parameters are taken only while the slot's
    loaded effect is EAX_REVERB_EFFECT, and the changes list is the out parameter. That is the SDK signature's (slot, property, data, size,
    changes) shape.
  - *Order:* it follows the landed 0x00C683C0 `?EAX4Context@CEAXListener@@QAEHKPAXKPAPAU_CHANGES@@@Z`, the SDK sibling with the same tail.
  - *Spelling:* the old placeholder spelt `long` / `const void*`; the SDK's `int` / `void*` emit the same bytes (proven below).
- **0x00C60410 = `?DeleteChangesList@CEAXListener@@QAEXXZ`.** This is already its landed self, with a `one-source:gamecoda-sdk` descriptive
  line; the SDK has no ClearEvents. Four callers still bound the pass-11 descriptive `ClearEvents`: 0x00C60AF0, 0x00C61B40, 0x00C68510,
  0x00C68F90.

## Change
- **0x00C68F90:** self `EAX4FXSlot`, via the header's existing `FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS` declaration (and
  `FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23` for DeleteChangesList).
  - File renamed to `00/c6/CEAXListener_EAX4FXSlot_00c68f90.cpp` (+ test).
  - Metadata: catalog Source / TestSource, oracle name, manifest label, labels, `SELF_SYMBOLS.tsv`, `RENAMED.tsv`, `DESCRIPTIVE.tsv`.
- **Callers of 0x00C68F90:** 0x00C51EB0 (adds the SOURCE_BINDERS opt-in), 0x00C52840 (has it already) and 0x00C52980 (local
  declaration respelt) call `EAX4FXSlot`.
- **Callers of 0x00C60410:** 0x00C60AF0 and 0x00C61B40 (local declarations) and 0x00C68510 (adds CTOR_PASS23) call `DeleteChangesList`.
- **Tests:** the pasted-copy tests of 0x00C52840, 0x00C60AF0, 0x00C61B40, 0x00C68510 and 0x00C68F90 use the same two names (one name
  everywhere). They are self-contained copies, so their bodies are unchanged.
- **Table:**
  - replace `?SetEffectProperty_00c68f90@...` -> `?EAX4FXSlot@...` at 0x00C68F90 (witness 0x00C52980);
  - delete `?ClearEvents@CEAXListener@@QAEXXZ` at 0x00C60410 (witness 0x00C60AF0).
- **Not changed:** `engine/CEAXListener.h` keeps its now-unused `ClearEvents` / `SetEffectProperty_00c68f90` declarations. Removing them
  changes the text of the header's 23 landed includers, so they are a follow-on header kit (`RESIDUAL_OK.tsv` notes it).

## Proof of bytes (step 7c, `RENAME.tsv` column 3 = owner)
Every owner's object equals its HEAD object under the two name maps. In 0x00C68510 and 0x00C68F90 the added opt-in also renumbers
VC7.1's jump-table labels: 29 / 33 storage-class-3 `$L` symbols, each mapped to the label at the same section and value
(`lmap.py`, kept in `tools/`). Nothing else differs.

## Gates (`land_check.sh` = r10's gate + 7c + 7d; last line `ADV_N07_GATES_PASS`; results `logs/land_check.log`)
Regrade (strict leaf; HDR_AS_HEAD rows read HEADER_POLICY at HEAD too), tests PASS, pk_all (no NEQ gained), vtgate2, 7c, owner link,
residual census, tracker moves == `EXPECTED_MOVES.tsv` (0x00C60410 split_unknown -> agree_descriptive, 0x00C68F90 standin -> agree_descriptive), booking. Changes `reloc_bindings.tsv` (one replace, one delete).

## Landing
Independent of n01-n06.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh n07 \
      "land: CEAXListener::EAX4FXSlot (0x00C68F90) and DeleteChangesList (0x00C60410) take their GameCODA 2.10 names at the self and every caller (naming kit n07)" \
      "SDK names (one source, descriptive line for EAX4FXSlot); bytes unchanged, relocations equal under the rename."

`T3_ADD.tsv` (added on review): the header's two unused made-up declarations are booked as a header-kit line in `T3_PORT_QUEUE.tsv`.
