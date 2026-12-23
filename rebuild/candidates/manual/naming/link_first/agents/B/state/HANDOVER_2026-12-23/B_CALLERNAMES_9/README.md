# B_CALLERNAMES_9: thirty-seven rows, UI tree, ability vector and clothing map functions called by their real names

Account B link-first kit (B6; researcher SR29: K1_16, K1_22). Built at __BASE__. Gated at __GATED__. Header edits: engine/CTCInventoryAbilities.h, three add-only opt-ins; new engine/CTCInventoryTrade_ComponentMapFinds.h. Five parts.

**Problem.** Homes and callers of these functions named them differently: row-local tree and vector classes with an invented `Find` or `Erase`, `OnReadFinished` for a vector destructor, or a visible body of the callee under a stand-in name.

# Part 1: CTCInventoryAbilities, vector<CDefPointer<const CHeroAbilityDef> > (11 rows)

- Homes: 0x005F9F14 `~vector`, 0x005FA3A5 `push_back`, 0x005F9F37 `_M_clear`, 0x005FA10A `_M_insert_overflow`, 0x005F9F5A and 0x005F83D7 `_M_allocate_and_copy`, instances of the shared headers now.
- Callers: 0x005F4C45, 0x005F4B30, 0x005F64DD, 0x0064DB2B. 0x005EE0E7 is the last caller that used the old name of 0x005EE02E.
- 0x005F64DD stands on the text of B_CALLERNAMES_6.

# Part 2: clothing map and spell category map (6 rows)

- map<EClothingSuitPart, bool>: 0x005BBC4E `operator[]`, 0x005BBB7D `insert`, 0x005BACEC `_M_lower_bound`.
- map<EUISpellCategory, ...>: 0x005F8C1F `_M_create_node`, called by 0x005F915D and 0x005F91E5.

# Part 3: UI component trees (13 rows)

- 0x005B1A43 and 0x005B1A8D are `_Rb_tree::_M_find` of the two component maps. Callers of the first: 0x0059DB82, 0x0059E6BD, 0x0059FAFE, 0x005AECC0; of the second: 0x0059D0B8, 0x0059D1B1, 0x0059D65A, 0x0059D761, 0x005A3734, 0x005A8175, 0x005AF64E.

# Part 4: find_if (4 rows)

- 0x005BA23A and 0x005BA2A3 are instances of `std::find_if`; 0x005B76D1 and 0x005B8743 call them.

# Part 5: animation entry and texture morph vectors (3 rows)

- 0x005E3C60 (`resize(n)`) and 0x005DD440 call `vector<pair<unsigned long, CAnimationEntry> >::resize(n, x)` 0x005E39E0. Both hold the whole chain of the shared STLport header, each body out of line, because VC7.1 must see that no callee keeps the address of the default value; every copy equals its home. 0x005DD440 has no local class left. Both hold an unreferenced copy of `CAnimationEntry::operator=` 0x00471A09 in the shared header's size form (FABLE_RETAIL_CANIMATIONENTRY_ASSIGN_SIZE_BODY); it equals that home, which is pick-any since B_LEFTOVER_1.
- 0x00707B10 calls `__uninitialized_copy` 0x005BBC93 of CEngineTextureMorph.

# All parts

**Scaffolding (Fidelity: scaffolding, not retail).** Each is inline (pick-any), has the shared header's body, and its copies are IDENTICAL to the landed homes; the forms that failed stand in the comments.
- FABLE_RETAIL_CTCINVENTORYABILITIES_DEFVECTOR_COPIES (0x005F4B30, 0x005F64DD): 0x005F9F14, 0x005F9F37, 0x005F79F7, 0x005F7B30, 0x005F7A1D.
- engine/CTCInventoryTrade_ComponentMapFinds.h (the eleven callers of part 3): 0x005B1A43, 0x005B1A8D.
- 0x005AF64E: its own `_M_find` for 0x005B1A43, defined below its function; the header's place changes its scheduling.
- 0x005AECC0: sets the unit's mode back after the header's end.
- 0x00707B10: one specialization of 0x005BBC93 in size mode.
- 0x005FA10A: `std::__uninitialized_copy` 0x005F79F7 and `__uninitialized_fill_n` 0x005F7A1D of the same element, built without a frame pointer as their homes are; the function itself needs one. The two copies equal their homes now; at HEAD they differed.

**Home changes.** Strong to pick-any. Homes: 0x005BACEC, 0x005E3C60, 0x005F9F14, 0x005F9F37. All are template instances of the shared STLport headers. No landed object outside the kit has a copy of their names. The other renamed homes are pick-any at HEAD already.

**Copies.** Used differing copies in the kit rows: ninety-one at HEAD in twenty-two rows, fifty-nine now in eight, each byte for byte as at HEAD (0x005BBDF1: next heading). The kit changes neither name nor kind of the callees:
- 0x005B76D1 and 0x005B8743, fifteen each: 0x0040F020, 0x00412130, 0x00412330, 0x004128A0, 0x005128B0, 0x00535900, 0x005359D0, 0x00535AD0, 0x0059400C, 0x005947B6, 0x005BAEC4, 0x005BB4E6, 0x005BC080, 0x005BC0A3, 0x005BC0FB.
- 0x005AF64E, twelve: 0x0040F020, 0x004292C0, 0x0042AF3C, 0x005B12F4, 0x005B17C6, 0x005B1E5A, 0x005B2E8A, 0x005B2EC4, 0x005B3076, 0x005B3100, 0x005B31CF, 0x005B322B.
- 0x005A3734 and 0x005A8175, seven each: 0x0040F020, 0x004292C0, 0x004365B0, 0x005B12F4, 0x005B17C6, 0x005B2EC4, 0x005B3100.
- 0x005F91E5: 0x004294E2. 0x0064DB2B: 0x004365B0. 0x00707B10: 0x005BBDF1.
Unused: 0x005DD440 and 0x005E3C60 hold a 29-byte copy of 0x00450BBA (`~CAnimationEntry`, 26), as the shared header has it; at HEAD it had 18. Outside the kit every landed copy of a name the kit gives equals its home (OUTDIFF.txt).

# Used differing copy whose callee's name changes

0x00707B10 uses its own copy of 0x005BBDF1, the copy constructor of vector<CEngineTextureMorph> (104 bytes, home 60), as at HEAD. Its code bytes do not change. One name in it does: it called 0x005BBC93 by a stand-in and calls `std::__uninitialized_copy<const CEngineTextureMorph*, CEngineTextureMorph*>` now. Nine ways to cure it were tried (declared only, size-mode specializations of the constructor and its base, forced-inline wrappers, a definition below the function); each changes the row, or makes the row bind another name for 0x005BBDF1.

**Test.** All 37 are unchanged and pass.

**Proof.** Every row grades MATCH or RELOCATION_MATCH.

**Headers.** Two headers; no row outside the kit sets an opt-in or includes the new one.
- engine/CTCInventoryAbilities.h, three add-only opt-ins, off by default: FABLE_RETAIL_CTCINVENTORYABILITIES_AVAILABLEDEFS_DECL (0x005F4C45) and _SETALLAVAILABLE_DECL (0x005EE0E7) declare one member each; _DEFVECTOR_COPIES (0x005F4B30, 0x005F64DD) is the scaffolding above.
- New: engine/CTCInventoryTrade_ComponentMapFinds.h, included by the eleven callers of part 3; seven of them set FABLE_RETAIL_COMPONENTMAPFINDS_SUBTITLES for the second map.

**Local models.** The kit adds none. These rows keep local classes that have a shared header, as at HEAD: 0x0059DB82 and 0x0059E6BD (CTCInventoryTrade), 0x0059FAFE (CList, CTCInventoryTrade), 0x005A3734, 0x005A8175 and 0x005AF64E (CThingPlayerCreature), 0x005F4B30 (CThingCreatureBase), 0x005F83D7 (CDefPointer), 0x005F9F5A (CDefPointeeBase, CDefPointer, CHeroAbilityDef) and 0x00707B10 (CArray, CCompositeBlendDesc, CDefPointer, CEngineTextureMorph, CRGBColour, CTCHeroAttachableAppearanceModifiers, CTextureReplacementDef).

**Debt.** 2 PK_DEBT.tsv lines, for copies from shared headers that nothing refers to and that a landed row holds with the same bytes: 0x005DD440 `??1CAnimationEntry@@QAE@XZ` (as 0x005E1020); 0x005E3C60 `??1CAnimationEntry@@QAE@XZ` (as 0x005E1020).

**Census.** The residual-text census was run for rows without a cache entry at HEAD: @C@.

**Left.**
- 0x00599D5C, `~vector<CWideString>`, stays out: without its strong home ten landed rows would run their own 30-byte copy (0x0044C72B, 0x00596CCE, 0x00597006, 0x00598463, 0x00598A1C, 0x00599E3F, 0x005AD571, 0x005CD6B7, 0x005CE0E6, 0x005D1F0C).
- 0x005F847F, `std::__copy` of CDefPointer<const CHeroAbilityDef>, has the self with a `CDefPointer*` source; 0x005F9F5A, one of its two callers, binds the instance with a `const CDefPointer*` source, as at HEAD.
- 0x005B6881 and 0x00706800 are called by their PDB names in 0x005B76D1 and 0x005B8743; their own rows keep stand-in names, as at HEAD.

**Moves.** EXPECTED_MOVES.tsv (@M@).

## Landing
- Queue subject: `land: 37 rows call UI tree, ability vector and clothing map functions by their real names, @M@ tracker moves`
- Body: `Link-first (account B, B6, kit B_CALLERNAMES_9): ten homes take one name with their callers: the vector of ability definitions, map<EClothingSuitPart, bool>, the two UI component maps' _M_find, two find_if instances, resize of the animation entry vector and __uninitialized_copy of CEngineTextureMorph. engine/CTCInventoryAbilities.h gets three add-only opt-ins; engine/CTCInventoryTrade_ComponentMapFinds.h is new.`
