# Coordinator ruling (2026-12-02): STAM, R-WM4STAM-1

## Both proposals are refused

- **Proposal A (respell landed 0x00652FA4 relocation-only, keeping its 6 leaf-referenced NEQ copies as debt): refused.**
  - RN-W2B-1 / R502-2 have no "HEAD has it too" carve-out for leaf-referenced NEQ copies in a respell of a landed row.
  - R-WM4SPELL-1 confirmed that limit. RN-WH4B-TM-1 applies it to binders.
- **Proposal B (land NEW alone on HEAD's table under the 2026-11-24 decision): refused.**
  - That decision needs condition 2, "no fix on record", and here a fix exists: F-WM4STAM-3.
  - "Where a fix exists the row still holds and takes it."

## Route: do F-WM4STAM-3 now, by hand

This unit is one of the closest rows, and finishing it is the task.

1. **Port 0x00652FA4** `NPlayerGui::CDrawQuickAccessIcons::Draw` off its row-local model onto engine/NPlayerGui_CDrawQuickAccessIcons.h, and the other engine headers it needs.
   - Use add-only opt-ins if declarations are missing (R-WM4SPELL-2: no header-class member bodies in row text).
   - Make its 6 leaf-referenced pick-any copies EQ: LowerBound x3 (61 v 60), bitset<274>::test (31 v 63), vector<CEnginePrimitiveHandle>::erase (52 v 77) and resize (40 v 177).
   - Read retail instruction by instruction, and use the landed precedents for size-mode / per-type opt-ins (nf349 GETDEF_<T>_SIZE_BODY, the SPELL `_List_base` speed-body opt-in, F519-3 pragma placement).
   - Keep the leaf RELOCATION_MATCH and keep the relocation-only destructor fix. The mis-binding table line is then deleted, because 0x00652FA4 no longer emits it.
2. **Then NEW 0x0064CCB3** on top. With the delete, its pk is 0 NEQ.
3. **UNITS/STAM_HEROSTATS (0x0057A939) lands with the unit.** Keep it as its own run dir; the verifier checks it too.

## If it cannot be done

If, after real probes, a copy cannot be made EQ without moving the leaf, record those probes (that is condition 2's record). Hand back with NEW held and STAM_HEROSTATS ready, and name the exact copies and probes.

Include every 0x00652FA4 includer in the closure check (Option S thin rows).

## Round-2 rulings (2026-12-02)

- **RN-WM4STAM-1: debt.**
  - An Option S thin row compiles its owner's TU, so the pick-any copies it emits are the owner TU's copies. They are judged against the OWNER's HEAD object.
  - The 7 n,n NEQ copies are all NEQ in HEAD's 0x00652FA4 object, and the definer link adds 0. They are debt (RHP25-2 reach-only, HEAD has them), not an NF532-4 hold.
  - The lander records them as judged.
- **RN-WM4STAM-2: no worse.**
  - Strict HEADER_POLICY -> RELOC_IDENTITY on 0x00652FA4 / 0x0064546F is caused only by pre-existing catalog-label RELOC_NAME warnings, a subset of HEAD's.
  - This is the R-WM4EAX-1 case: debt, with relabel F-WM4STAM-8 queued.

## Landing notes (verify_2)

- Accepted: the speed-body specializations sit in engine/CEnginePrimitiveHandle.h and engine/CVectorMap.h, not in fable_containers.h. A per-type specialization goes in an add-only opt-in in the header that completes its type; fable_containers.h is the default only when the type is complete there. This amends R-WM4SPELL-2.
- RULINGS_NEEDED RN-WM4STAM-1 / -2 are answered above.
- DEBT now names the 2 extra HEAD-carried pick-any pairs and the thin rows' 7 owner-TU copies. Follow-up F-WM4STAM-11 is added.
