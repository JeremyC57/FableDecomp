# B_STRONG_32: the three line-of-sight functions of cm_helper_functions.obj become one Option S unit, and 0x00778B30 takes its PDB name CTCFamilyMember::AddRelative

Account B link-first kit (B7, strong-copy rows, wave 1). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_STRONG_32.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__.

**Problem.** 0x00877C40 `CTools::IsLineOfSight` defined strong stand-ins for two of its callees on a made-up `CThingConstVector`: the vector overload 0x00877840 and the vector growth 0x0049C370.
0x00778B30 had its own vector model and its own growth function too. A link kept the stand-ins and never reached the homes.

**Unit CAMERATOOLS (owner 0x00877840; approved as a unit under "parents first").**

| Row | Role | Function |
|---|---|---|
| 0x00877840 | owner | NCameraModes::CTools::IsLineOfSight (thing vector) |
| 0x008771A0 | thin | NCameraModes::CTools::GetThingPointIntersectionFromTo |
| 0x00877C40 | thin | NCameraModes::CTools::IsLineOfSight (no vector) |

- **One object in both PDBs** (DBI section contributions), cm_helper_functions.obj:

| | Ego_r.pdb (module 492) | FableWin.pdb (module 491) |
|---|---|---|
| 0x008771A0 | 0x0085DBB0 | 0x029C33A0 |
| 0x00877840 | 0x0085E280 | 0x029C1E60 |
| 0x00877C40 | 0x0085E770 | 0x029C23B0 |

- **Both bodies are needed.** With either 0x008771A0 or 0x00877840 only declared, 0x00877C40 is 228 v 215 bytes: its local vector then escapes through the reference argument.
  0x00877840 matches without the other two, but 0x00877C40 cannot be compiled apart from them.
- **Parents first.** At HEAD the owner has no strong copy of any other row; in the kit it has only the unit's three functions (`logs/PARENTS.txt`).
- **Copies.** 0x008771A0 and 0x00877840 are IDENTICAL to HEAD; 0x00877C40 has the same bytes with the two callee names changed. The unit's copy of 0x0049C370 is IDENTICAL to its home (`logs/PA.txt`).
- The made-up `CThingConstVector` goes; the unit uses the shared engine headers and stlport/fable_containers.h.

**Not in the kit.** Four callers still bind 0x00877C40 as `CTools::IsLineOfSightFiltered` (0x00698430, 0x0075DAA0, 0x007FBE50, 0x0096F770). They are wrong names, not strong copies, and not claimed here.

**0x00778B30.** Row-local `CPointerListOwner_00778b30::Add(const CListItem*)` becomes `CTCFamilyMember::AddRelative(const CThing&)` on engine/CTCFamilyMember.h (existing opt-in).
- Name: Ego_r.pdb 0x00784510 and FableWin.pdb 0x0262E8F0. In Ego_r.pdb it follows `CTCFamilyMember::Copy` 0x007844F0, whose retail row is 0x00778B10; the size and the vector at +0xC fit. The only caller, 0x00832260, already binds this name.
- It is one wrong label corrected on proven evidence, not a class-rename kit: the invented class was used by this row alone. Both PDBs put AddRelative in tc_family_member.obj.
- The own growth function goes; the copy of 0x0049C370 from the container header is IDENTICAL to the home.

**Headers.** None edited. **Home changes.** None. **Names.** All in both PDBs, so no DESCRIPTIVE line; the STLport member has no PDB name.

**Tests.** The test of 0x00778B30 is respelt with the row: it holds the new row text on the shared headers and the container's real growth function (the old one stubbed it), keeps the old cases
(room left, full, null pointer) and adds that the elements survive a growth. The other three are unchanged. All four run (`logs/kit_tests.log`).

**Moves.** EXPECTED_MOVES.tsv (__NMOVES__).

**Left.** __LEFT__

## Landing
- Queue subject: `land: CTools' three line-of-sight functions become one Option S unit and 0x00778B30 is CTCFamilyMember::AddRelative, 4 rows, __NMOVES__ tracker moves`
- Body: `Link-first strong-copy rows (account B, B7, wave 1). 0x00877C40 defined strong stand-ins for the vector overload 0x00877840 and for the vector growth 0x0049C370. It only matches when the compiler sees both callee bodies; both PDBs put the three functions in cm_helper_functions.obj, so the owner 0x00877840 holds them. 0x00778B30 drops its own growth function and its made-up owner class. Leaves unchanged. No header edit.`
