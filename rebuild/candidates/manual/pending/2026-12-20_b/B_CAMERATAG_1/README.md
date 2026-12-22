# B_CAMERATAG_1: the camera-tag vector and the CProng vector get their real names

Account B link-first kit (B4, strong-copy rows, group 2: wrong binding, and sheet PRONG). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_CAMERATAG_1.tsv`, `logs/HAND.tsv`,
`logs/edits.patch`). Built at 2b791f04b8. Gated at 21d60aed14.

**Problem.** STLport helpers and vector members carry made-up names (`UninitCopy_CCameraTagPair...`, `CCameraTagVector`, `CProngVector`) or are reached under one.
A link therefore keeps the callers' names unresolved, or a private copy, and never reaches the rows.

**Fix.** Each STLport row is now the explicit instantiation of the shared stlport/fable_containers.h template on its real element type, with opt-ins that already exist. No header edit.

| Row | Is now | Evidence |
|---|---|---|
| 0x004CFA10 | `__uninitialized_copy`, camera tag | called from 0x004D13BB and 0x004D142C, both in 0x004D1360 |
| 0x004CFA70 | `__uninitialized_fill_n`, camera tag | called from 0x004D1410, in 0x004D1360 |
| 0x004D1360 | `vector::_M_insert_overflow`, camera tag | called from 0x004D1934, in 0x004D18E0 |
| 0x004D18E0 | `vector::push_back`, camera tag | called from 0x004CE08D, 0x004CE447 and 0x004D1EF4; the landed 0x004CDC40 binds this name already |
| 0x006F0640 | `__copy` from const iterators, CProng | called by 0x006F3C20 |
| 0x006F14A0 | `__uninitialized_copy` from const iterators, CProng | called by 0x006F3C20 and 0x006F20A0; same body as 0x006F10F0, which is the instance for non-const iterators (see "Left") |
| 0x006F2B00 | `_Destroy` of a range, CProng | called by 0x006F3C20; takes the iterator type as its argument, as STLport's does |
| 0x006F3C20 | `vector::operator=`, CProng | the landed 0x006F4470 binds this name already |
| 0x006F20A0 | the vector's copy constructor, CProng | the landed 0x006F40A0, 0x006F40F0, 0x006F4140 and 0x006F4930 bind this name already |
| 0x006EFF60 | the CProng copy constructor, on the shared header; name unchanged | Ego_r.pdb; strong to pick-any, see "Homes that turn from strong to pick-any" |
| 0x004CE1B0, 0x004D1EB0, 0x006F4D00 | callers, opt-ins only | see "Homes that turn from strong to pick-any" |

- Camera tag: `std::pair<float, CSubtitledMessage::CCameraTag>` (28 bytes), the element of the CameraTags vector map (Ego_r.pdb); CCameraTag is six enums.
- CProng: `CDefendingCombatantInfo::CProng` (28 bytes), the element of CCombatRing::Prongs in both PDBs.
- The camera-tag helpers copy the float first and then the 24-byte member through a second pointer at +4, as the pair constructor does; the twin helpers of the flare vector (0x00B8EED0, 0x00B8E930) copy one record.

**Homes that turn from strong to pick-any.** `logs/emitters.txt` lists the landed rows outside the kit that emit a copy of a home, each with its comdat_cmp result. Three landed callers emitted a copy that differs from
the home, so they are in the kit. Existing opt-ins make the copies IDENTICAL (`logs/copies.txt`); the callers' own functions do not change:
- 0x004CE1B0 and 0x004D1EB0 (home 0x004D1360): the STLport helpers out of line, as retail calls them.
- 0x006F4D00 (homes 0x006F20A0, 0x006F14A0, 0x006EFF60): six opt-ins, all existing. Of the 9 copies in its HEAD object that differ from retail, 8 are now equal or gone, among them 0x006F19F0, 0x006F43C0 and 0x006F46D0.
  The one left, ~CDefendingCombatantInfo (0x006F48A0), is not reached and is IDENTICAL to HEAD's. vtgate2 reads GATE2 OK; at HEAD it was BAD, because of a table of CBaseIntelligentPointer that the object no longer emits.
0x006F20A0 and 0x006F3C20 declare the `__uninitialized_copy` they call (FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL, an existing opt-in): their objects then hold no copy of 0x006F14A0 or of the element's copy constructor.
0x006EFF60 is in the kit because the new object of 0x006F14A0 holds a pick-any copy of it, IDENTICAL to the home; beside a strong home the two would clash at link. The compiler makes this constructor itself, so the row now lets it:
the source instantiates `std::_Construct` on the element, and the constructor comes out pick-any with the same bytes and relocations as at HEAD. Like HEAD's object, the new one holds a 30-byte copy of the deleting destructor of
CIntelligentPointer<CThingCreatureBase>; comdat_cmp finds it IDENTICAL to HEAD's copy (`logs/gdel_006eff60.txt`), so it is debt from HEAD and has no booking or VT_ACCEPT line.
`logs/strongdef.log`: gate step 6b run alone, which compares each new self with the copy that every landed definer emits.

**Left.** Five CProng rows were in an earlier build of this kit and are not changed here: 0x006F3F00 (`_M_insert_overflow`), 0x006F42A0 (`push_back`), 0x006F10F0 and 0x006F1180 (the two helpers that 0x006F3F00 calls)
and 0x006EC380 (the CCombatRing constructor). On the real element type, the objects of 0x006F3F00 and 0x006F42A0 gained a 30-byte copy of the deleting destructor of
CIntelligentPointer<CThingCreatureBase>, whose home 0x004D6915 is 28 bytes, and gate step 5 stopped. The opt-in FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32 of engine/CIntelligentPointer.h gives that copy its home's form. It was tried on both rows after this kit
was built: both match, and the copy is IDENTICAL. The five rows follow in a kit of their own, B_PRONG_1.
0x006EFF60 was in that group too. It could leave it because its object held the same copy before (see above) and its own name was right. Its callers in the group still bind it under stand-in names, as at HEAD.

**Still open.** 0x006F4750 calls 0x006F20A0 through a made-up class `CProngVector`. It is the growth function of the CCombatRing vector and belongs to that group.
0x004CE1B0 calls 0x004D18E0 as `CArray<...>::push_back`, the out-of-line member of engine/CArray.h. The other binders use the base vector's `push_back`. Changing it needs a header opt-in, which is not part of this kit.
Both homes therefore keep the status split_fixable in the tracker and are not in EXPECTED_MOVES.tsv.

**Link order.** 0x004CFA10, 0x004CFA70 and 0x004D18E0 are open in group 2 (wrong binding) of LINK_BREAKING_OPEN, 0x004D1360 in group 4: it is the row that binds the two helpers, so they cannot move without it.
The CProng homes are in the same list. 0x004CE1B0, 0x004D1EB0 and 0x006F4D00 are not listed; the listed homes need them, as said above.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object with the renames of LEAFEQ.tsv, and the pick-any copies that differ from retail (NEQ) at HEAD and now.

**Tests.** `logs/kit_tests.log`. No test text changes. **Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_CAMERATAG_1, the camera-tag and CProng vectors get their real names
- Body: 13 rows. STLport helpers and vector members of vector<pair<float, CCameraTag>> and vector<CProng> use the real element types, and three callers no longer emit copies that differ from the homes.
