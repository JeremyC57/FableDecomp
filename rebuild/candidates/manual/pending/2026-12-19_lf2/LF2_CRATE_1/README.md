# LF2_CRATE_1: the village crate-task rebuild moves onto its shared headers, so DeleteData<CVillageTaskCarryCrate> lands

Link-first kit (LF2). It covers HOLDS.tsv item 0x0065D2DF (pickany_differ). 1 new row, 2 landed rows ported in place (one also respelt), and 2 landed homes given pick-any selection.
Plain C++, no asm, no header change.

## Rows
| row | change | grade |
|---|---|---|
| 0x00659C7E CTCVillage::AddCrateTasksFromAndTo | retype onto CThing.h / CThingMarker.h / CCrateStackDef.h / CDefClassBase_GetSubDef.h / CTCCrateStack.h / CTCVillage.h / CVillageTaskCarryCrate.h (Codex pass 33 respell unit, end-of-unit optimize state kept size-mode, bitset test declared only) | RELOCATION_MATCH, leaf unchanged |
| 0x0065EF94 CVillageTaskCarryCrate::CVillageTaskCarryCrate | respell `...@PAVCThing@@_NJ@Z` → `...@AAVCThing@@_NJ@Z` (FableWin.pdb + Ego_d) and port onto CVillageTaskCarryCrate.h (Codex pass 33 respell unit) | RELOCATION_MATCH |
| 0x0065D2DF CCountedPointer<CVillageTaskCarryCrate>::DeleteData | new row: explicit instantiation on the polymorphic header model (`test ecx,ecx ; je ; mov eax,[ecx] ; push 1 ; call [eax] ; ret`) | MATCH, test PASS |
| 0x00660848 CThing::PeekTC<const CTCCrateStack> | selection fix: the explicit specialization is `inline`, with the 0x008C3510 address-taking scaffolding helper | RELOCATION_MATCH, leaf unchanged |
| 0x00658301 CVillageTaskBase::CVillageTaskBase | selection fix: thin row including the 0x0065EF94 unit (OPTION_S.tsv `00658301 0065ef94`), as the landed thin row 0x0097C740 | RELOCATION_MATCH, leaf unchanged |

## Why
- The hold: HEAD 0x00659C7E modelled CVillageTaskCarryCrate as a plain local struct. Its pick-any DeleteData copy (8 bytes, a plain `delete`) differed from retail 0x0065D2DF (11 bytes, the virtual deleting call).
- Under the shared headers that unit no longer emits DeleteData. The other emitter, 0x0065E33B, gives a copy that comdat_cmp finds IDENTICAL to the new row.
- The port also fixes HEAD's leaf-referenced NEQ copies of 0x00659C7E: GetSubDef<CCrateStackDef> 0x0065F7B4 is now EQ. The const LowerBound 0x004365B0 copy stays NEQ but is comdat_cmp IDENTICAL to HEAD's own copy, so it is unchanged debt.
- The leaf calls the task constructor through the PDB spelling (the stack by reference), so 0x0065EF94 is respelt in the same kit. The reloc_bindings stand-in line (witness 0x00659C7E) is replaced by the PDB spelling.

## Optimise state (0x00659C7E)
- The unit is size-mode from the `optimize("s", on)` before the function to the end of the file, with no closing `optimize("", on)`.
- VC7.1 compiles the end-of-unit inline instances under the end state. That gives the emitted PeekTC<const CTCCrateStack> copy retail's body 0x00660848 (76 bytes, ebp frame) instead of an 73-byte speed copy.
- `FABLE_RETAIL_STLP_BITSET_TEST_DECL` (retail calls bitset<274>::test 0x00410DE0) keeps test out of the unit. HasTC is then an 8-byte copy, booked in PK_DEBT.tsv: it is comdat_cmp IDENTICAL to the landed emitter 0x0065A41C's copy (the PK_DEBT precedent of 0x0065A5BB).

## No-home copies (0x0065EF94)
NOHOME_BOOK.tsv books the three deleting destructors the constructor's tables reach. Each grades NOHOME_EQ at its retail vtable slot 0:
- ??_GCVillageTaskCarryCrate 0x0065EFD8 (vtable 0x0125A950);
- ??_GCVillageTaskBase 0x006582DF (vtable 0x0125A830);
- ??_G CIntelligentPointer<const CThing> 0x0048A4F0 (vtable 0x01237F1C, its ??_E already bound there).

## Selection fixes (step 6b)
The first gate stopped at the 6b strong-definition pre-check. The two ported units each emit a pick-any copy that comdat_cmp finds IDENTICAL to a landed home whose COMDAT was NODUPLICATES:
- 0x00659C7E emits PeekTC<const CTCCrateStack> (home 0x00660848);
- 0x0065EF94 emits the inline CVillageTaskBase() (home 0x00658301).

Retail has no call or address reference to either address in .text (rel32 and absolute scan). Both are unreferenced pick-any copies that a caller unit emitted. A second source for 0x00658301: it directly follows ??_GCVillageTaskBase 0x006582DF (ends at 0x00658300), a copy the 0x0065EF94 unit also reaches through its vtable.

The rule "A caller copy identical to a NODUPLICATES home" puts the home's selection fix in the same or the next kit, so both homes are in this kit:
- 0x00660848 takes the rule's 0x008C3510 form (`template<> inline` and the anonymous-namespace member-pointer helper), with its pragmas unchanged.
- 0x00658301 departs from the rule's wording. A constructor's address cannot be taken, and the shared CVillageTaskBase is abstract. An anonymous-namespace derived-class probe was tried, but it emits about ten scaffolding copies (its vtable members, ??_G, ??1). The home is therefore a thin row on the 0x0065EF94 unit, which retail's layout suggests emitted it, following the landed 0x0097C740 thin row (OPTION_S.tsv).

## Other notes
- Step 5 lists `no-home debt copy changed: ??$SetDynamicCast@...CCrateStackDef...` for 0x00659C7E. It is an unreached, unbooked no-home copy whose bytes changed with the port. It does not stop the gate and is listed only.

## Tests
- The landed 0x0065EF94 test takes the stack by reference now. It still passes.
- 0x00659C7E, 0x00660848 and 0x00658301 keep their HEAD host-model tests.

## Residual binders
RESIDUAL_OK.tsv clears the one step 3b hit for the retired PAV spelling: the 0x00660D49 test's host model already uses `CThing&`.

## Landing
- Queue subject: `land: port the crate-stack task rows onto shared headers and add DeleteData<CVillageTaskCarryCrate> (0x0065D2DF)`
- Body: `0x00659C7E moves onto shared headers (size mode to the end of the unit), 0x0065EF94 is respelt to the PDB constructor ??0CVillageTaskCarryCrate@@QAE@AAVCThing@@_NJ@Z, and new row 0x0065D2DF clears the pick-any hold; the homes 0x00660848 and 0x00658301 take pick-any selection so the identical caller copies link.`
