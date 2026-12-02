# Coordinator rulings (2026-12-02): C26

- **C26-R1: u18 (0x00780D20) waits for F10.** The laymove sizeof DIFF 44 -> 56 lands it on engine/CFlammableDef.h's default branch, which claims no retail size (Ego_r gives 80). NF531-2 accepts a truncated view moved onto the FULL header class; a header branch that is itself short is not that case. Once F10 makes the header's size retail-proven (80), u18 lands under NF531-2.
- **C26-R2: yes, debt.** The link duplicate `??0CTCWallMountEffects@@QAE@AAVCThing@@@Z` between 0x007DFAF0's emission harness and 0x007DF610 is HEAD 1 / new 1 (pre-existing, not gained): debt as C06-R5.
- Verifier notes: the kept row-local CTCBase (0x006CEFE0) and CThing views (0x00749EA0, 0x00787D4F) are ready header ports now (engine/CTCBase.h, engine/CThing.h retail branch), not header gaps: queued as C26-FOLLOW. 0x006CEFE0's self should become the virtual `?OnCreate@CTCWife@@UAEXXZ`. The stray /tmp/x object the porter left was removed.
