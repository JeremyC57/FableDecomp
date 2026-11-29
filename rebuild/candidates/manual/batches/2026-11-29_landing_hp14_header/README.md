# HP14 header (2026-11-29): `FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS` in engine/CTCPhysicsBase.h

The hand-back is in `pending/2026-11-29_hp14_handback/`. Rulings RHP14-1..5 are in BRIEF_NF_BATCH.md. The four CTCPhysics letter units
and minimap_3 land next (`2026-11-29_landing_hp14_units/`).

## The change
- **The opt-in:** a new `FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS` in the flat (default) branch. Under it, CTCPhysicsBase derives from
  the polymorphic retail CTCBase and declares its own 80 virtuals.
  - The includer must also define `FABLE_RETAIL_CTCBASE`; without it the header stops with `#error`.
  - The flat `__vftable` / `sub` / `_pad_0x08` lines and their two asserts move under the macro's `#else` / `#ifndef`. That is a body
    change (RHP14-1).
- **Slot proof (HP14 SLOTS.md):** 97 of 97 slots read retail. HEAD emits no table. Dropping OnCreate turns slot 4 DIFF.

## The coordinator's checks
- **The diff:** HEADERS.diff applies to HEAD and gives HP14's file.
- **Declarations (RHP14-2):** the opt-in's 80 virtual declarations are character-identical, in order, to the retail branch's 80.
- **equiv_check** over the includer closure (hclosure, 782 rows): 0 rows differ. With a token planted in the header:
  - 756 rows flag through their source;
  - the 11 STL heap rows 0x00932330..0x009328D0 reach the header only through their test, and their tests flag;
  - the other 15 (HP14's list) reach it only through retail branches of CTCPhysicsStandard.h / CTCPhysicsRigidBody.h /
    CTCPhysicsNavigator.h that they do not define.
- **Tracker:** a header change moves nothing; the units' compare follows.
- **Debt:** the flat slot-list copy (RHP14-2).
