# B_LISTSWAP_1: 0x004B96F0 becomes ~list<CIntelligentPointer<CThing> >, 0x004B8940 becomes ~_List_base of the same type, and all their callers move with them

Account B link-first kit (B6). Approved by A with a condition (COORDINATION_LOG, "answers to points 6 and 7", item 7): every binder moves by its own evidence.
Built at aa700f9d54. Gated at ce08a743ca. Lands after B_STRONG_HDR_1, whose header opt-in eight of its rows use.

**Problem.** The two functions have the same 25-byte code (call 0x004B8050, then free the head node). 0x004B8940 held the name ~list, 0x004B96F0 a row-local
`std::list_T_004b96f0`. Seven spellings bound the pair: `~list`, `??1CThingPointerList`, `??1TailObj`, `DestructMember_004b8940`, `??1CThingList@N_004b96f0`,
`DestructMember_004b96f0`, `DestructSecondMember_004b96f0`.

**Why the names go this way round.** A byte match proves nothing here: the bodies are identical.
- 0x004B8940 is ~_List_base, from its callers. All 13 retail calls come from size-mode code. In size mode VC7.1 expands STLport's `~list() { }` and calls
  ~_List_base. All eight rows that carry those calls were compiled with the shared header's ordinary inline bodies (no list destructor opt-in): each leaf is
  RELOCATION_MATCH and the call goes to ~_List_base. 0x004E74F8 was compiled in speed mode at HEAD, where the ordinary form expands both (46 v 27 bytes); it is a size-mode
  row now, like its neighbours, with the same 27 bytes.
- 0x004B96F0 is ~list **by elimination, not by direct proof**. It has the same clear callee, its callers destroy the same list type, and retail keeps two
  functions, so they have two names; the other one is ~_List_base.
- **The address order is an independent argument for the swap:** the lower address is ~_List_base, the higher one ~list. Account A saw on its own (2026-12-22) that 0x004B8940's name at HEAD
  contradicts this order. The rule also stands in LF21 for another list (0x006C2CE0 / 0x006C2D20).

**What was tried in speed mode.** No ordinary form reproduces the calls to 0x004B96F0:

| Trial (speed mode) | Result |
|---|---|
| 0x006AF080, 0x006D58F0, 0x00944730 with the ordinary inline bodies | both destructors are expanded; DIFFER 59 v 40, 67 v 48, 551 v 526 bytes |
| the same three rows with ~list kept a call (FABLE_RETAIL_STLP_LIST_DTOR_OUTOFLINE; the kit's form) | RELOCATION_MATCH |
| the same three rows with ~_List_base kept a call instead | RELOCATION_MATCH too, so the match does not choose the name |
| probe class with a list member and a probe local, default budget; clear() declared only, noinline, or visible | everything expanded |
| the probe with /d2inlT 8 and 16, clear() declared only | ~list expanded, ~_List_base called |
| the probe with /d2inlT 24 to 64 (clear() declared only) and 24 to 80 (clear() visible) | everything expanded |
| the probe with /d2inlT 100, clear() visible | ~_List_base called; ~list is a 5-byte jump |

So where the probes do call a destructor in speed mode, it is ~_List_base. That is why 0x004B96F0 rests on elimination: both addresses cannot be ~_List_base.

**The 17 retail calls.** A scan of 0x00401000 to 0x00C00000 for direct calls and jumps (E8 / E9) finds these and no jump. Types are the Ego_r.pdb member types
(struct_layouts_egor.tsv); offsets are retail's (an STLport list is 4 bytes, the PDB's 12).

| # | Retail call | Row | What it destroys | Calls | Name | Offset | Symbol in the HEAD object | Symbol in the kit object |
|---|---|---|---|---|---|---|---|---|
| 1 | 0x004E0086 | 0x004E0080 ~CTCTargetingAI | ThingsToNotAttack +0x48 | 0x004B8940 | ~_List_base | +0x7 | ~list | ~_List_base |
| 2 | 0x004E0128 | 0x004E0122 CTCThingOwner deleting destructor | ObjectList +0x0C | 0x004B8940 | ~_List_base | +0x7 | ~list | ~_List_base |
| 3 | 0x004E1267 | 0x004E1261 CTCParticleAttachmentTracker deleting destructor | AttachedParticles +0x0C | 0x004B8940 | ~_List_base | +0x7 | DestructMember_004b8940 | ~_List_base |
| 4 | 0x004E143D | 0x004E1437 ~CTCKraken | Tentacles +0x44 | 0x004B8940 | ~_List_base | +0x7 | ~list | ~_List_base |
| 5 | 0x004E144D | 0x004E1437 ~CTCKraken | ExplosionList +0x30 | 0x004B8940 | ~_List_base | +0x17 | ~list | ~_List_base |
| 6 | 0x004E185C | 0x004E1856 ~CTCAISummon | MySummonedCreatures +0x10 | 0x004B8940 | ~_List_base | +0x7 | ~list | ~_List_base |
| 7 | 0x004E74FE | 0x004E74F8 (~CTCCarrying) | ThingsInPrimarySlots +0x24 | 0x004B8940 | ~_List_base | +0x7 | ~TailObj | ~_List_base |
| 8 | 0x0065B644 | 0x0065B598 ~CTCVillage | VillageDummies +0x74 | 0x004B8940 | ~_List_base | +0xAD | ~CThingPointerList | ~_List_base |
| 9 | 0x0065B694 | 0x0065B598 | VillageCampfires +0x44 | 0x004B8940 | ~_List_base | +0xFD | ~CThingPointerList | ~_List_base |
| 10 | 0x0065B69C | 0x0065B598 | VillageCages +0x40 | 0x004B8940 | ~_List_base | +0x105 | ~CThingPointerList | ~_List_base |
| 11 | 0x0065B6AC | 0x0065B598 | VillageGates +0x38 | 0x004B8940 | ~_List_base | +0x115 | ~CThingPointerList | ~_List_base |
| 12 | 0x0065B6B4 | 0x0065B598 | VillageHorns +0x34 | 0x004B8940 | ~_List_base | +0x11D | ~CThingPointerList | ~_List_base |
| 13 | 0x0065B6BC | 0x0065B598 | VillageTorches +0x30 | 0x004B8940 | ~_List_base | +0x125 | ~CThingPointerList | ~_List_base |
| 14 | 0x006AF086 | 0x006AF080 CTCRegionFollower deleting destructor | Followers +0x0C | 0x004B96F0 | ~list | +0x7 | DestructMember_004b96f0 | ~list |
| 15 | 0x006D58FE | 0x006D58F0 CTCFollowed deleting destructor | Followers +0x0C | 0x004B96F0 | ~list | +0xF | DestructSecondMember_004b96f0 | ~list |
| 16 | 0x0094491E | 0x00944730 CAIStateGroup_WorkSawingWood::IsRunnable | local `objects`, a copy of CTCThingOwner::ObjectList made by the list copy constructor 0x00618DA0 (0x009447FF) | 0x004B96F0 | ~list | +0x1EF | N_004b96f0::~CThingList | ~list |
| 17 | 0x00944930 | 0x00944730 | the same local, the other exit | 0x004B96F0 | ~list | +0x201 | N_004b96f0::~CThingList | ~list |

The last three columns are generated from the relocations of the compiled objects, not from the retail address: the relocation at that offset of the graded function, in HEAD's object
and in the kit's. logs/callsyms.tsv has the full symbols. All 17 kit objects name the symbol of the Name column, and so does the ~CTCTargetingAI copy in 0x004E0064's object.
The spelling changes for all 17. 0x00512890 is not one of the callers and is not edited.
Row 0x004E0064 (CTCTargetingAI deleting destructor) has no such call of its own, but its object carries a ~CTCTargetingAI copy whose call is #1. It moves for that
reason; the binder index does not list it.
#7: the row's old text calls the object a pair<CCharString, CSymbolInfo>. Its only caller is the CTCCarrying deleting destructor 0x004E74DC (call at 0x004E74DF).

**Edits.**
- Size-mode rows: the shared std::list with the header opt-in FABLE_RETAIL_STLP_LIST_CTHING_POINTER_DTORS_SPEED_BODY (next section). `optimize("s")` stands again after the
  include, because the opt-in ends in the command-line mode.
- Speed-mode rows: FABLE_RETAIL_STLP_LIST_DTOR_OUTOFLINE. 0x00944730 also drops its local list, copy constructor, clear and pointer classes; 0x00618DA0 is now bound by its own name.
- Three deleting destructors drop their local CTCBase for engine/CTCBase.h.
- The tests of the two homes and of 0x004E74F8 now link with the row objects under the new names. 0x004E74F8's test supplies `clear`, the first call of ~_List_base, because the row's
  object now carries ~_List_base itself.
- This kit edits no header. It **needs the opt-in from B_STRONG_HDR_1** and cannot be built before that kit has landed.

**The opt-in is scaffolding, not retail.** It gives two explicit specialisations, ~list and ~_List_base of this one list type, with the shared header's bodies token for token, in speed
mode. It says nothing about retail's text; it is there so that a link always keeps the right body. The reason: a size-mode object also emits a pick-any copy of ~list, and in size mode that
copy is a 5-byte `jmp ~_List_base`, not the 25-byte body of 0x004B96F0. 0x004E0064, 0x004E0122, 0x004E1261 and 0x004E74F8 come before 0x004B96F0 in link order, so a link would have kept the
5 bytes. The first gate run stopped on this (step 6b). With the opt-in both copies in all eight objects are pick-any and comdat_cmp IDENTICAL to their homes, and the graded
functions still expand ~list and call ~_List_base.
Tried and dropped: `optimize("", on)` at the end of the file. The copies come right, but in five rows the graded function then calls ~list, which is the wrong name for the call. The grade
stays RELOCATION_MATCH, so only the relocation list shows it.

**0x004E74F8 changes its section alignment.** The row goes from speed to size mode, so its function section is aligned to 1 byte instead of 16. The bytes and the relocations are otherwise equal.
0x004E74F8 is not a multiple of 16, so the new alignment fits retail and the old one did not (LEAFEQ_R1C ALIGN_ACCEPT, ruling R1c).
- No speed-mode form was found that keeps alignment 16. The ordinary bodies, also as specialisations and with inline_depth 0 or 1, give DIFFER. With ~_List_base visible and noinline the
  function matches, but the ~list copy is then not the home's body.

**Call names before and after.** Graded functions, read from the relocations of the HEAD object and of the new one. The code bytes are the same in every row.

| Row | Calls | Name at HEAD | Name now |
|---|---|---|---|
| 0x004E0064 (in its ~CTCTargetingAI copy) | 1 | ~list | ~_List_base |
| 0x004E0080 | 1 | ~list | ~_List_base |
| 0x004E0122 | 1 | ~list | ~_List_base |
| 0x004E1261 | 1 | DestructMember_004b8940 | ~_List_base |
| 0x004E1437 | 2 | ~list | ~_List_base |
| 0x004E1856 | 1 | ~list | ~_List_base |
| 0x004E74F8 | 1 | ~TailObj | ~_List_base |
| 0x0065B598 | 6 | ~CThingPointerList | ~_List_base |
| 0x006AF080 | 1 | DestructMember_004b96f0 | ~list |
| 0x006D58F0 | 1 | DestructSecondMember_004b96f0 | ~list |
| 0x00944730 | 2 | ~CThingList (row-local) | ~list |
| 0x00944730 | 1 | row-local copy constructor of CThingList | list copy constructor (0x00618DA0) |

~list and ~_List_base stand for the members of std::list<CIntelligentPointer<CThing> > and its base.

**Copies.** No debt is booked: the kit has no PK_DEBT.tsv and no T3_ADD.tsv. 0x00944730 loses all three differing copies it had.
- Still there, unchanged from HEAD: 0x0065B598 has two differing pick-any copies, ~set<long> (home 0x004AC8A0, unreferenced) and CVectorMap::LowerBound (home 0x0040F020). **The graded function
  calls the LowerBound copy**; its bytes are identical to HEAD's copy.
- Outside the kit, 0x005FD410 has unreferenced copies of both destructors that differ from the homes. They are HEAD's; the gate lists them. Both homes come before it in link order, so a link keeps the right bodies.
- The other landed rows outside the kit that carry one of the two destructors have copies identical to the homes (compared by gate step 6b). None calls either one, so their
  text does not change.

**Builder.** The kit was built with a private copy of respell_batch.py with three changes. Two are there because the stock tool refuses a name that is still bound at its old home:
(1) that refusal is skipped when the old home's self and every census binder of the pair are respelt in the same kit; (2) the check for orphaned names skips a name that gets
a new home in the kit. (3) The leaf check gets the row address (`--retail-addr`), as gate step 7d gives it. Only 0x004E74F8 needs that. The gate is the shared one, unchanged. The table lines were reworded and given a caller as witness by hand.

**Names.** ~list: Ego_r and FableWin list this instance. ~_List_base: STLport only, in no PDB set (the PDB builds use Dinkumware), read as agree_std like 0x004AB420 and
0x0043FCD0; no descriptive line. Catalog and oracle names of both rows are edited to match.

**Left for other kits.** 0x005142E0 (CTCFollowed::AIFollowers) and 0x004E34EC (CTCCarrying::CarrySlots) keep their stand-in callee names in 0x006D58F0 and 0x004E74F8, and
0x004E74F8 keeps its wrong self name; it should become ??1CTCCarrying@@UAE@XZ together with its caller 0x004E74DC. 0x005142E0 and 0x00512890 look like the same kind of
pair for list<CIntelligentPointer<CThingAICreature> >; not checked.

**Moves.** EXPECTED_MOVES.tsv (2).

## Landing
- Queue subject: `land: ~list and ~_List_base of list<CIntelligentPointer<CThing> > change places at 0x004B96F0 and 0x004B8940, with all their callers, 13 rows, 2 tracker moves`
- Body: `Link-first (account B, B6; approved by A as point 7): 0x004B8940 becomes ~_List_base, which its 13 size-mode calls reach when VC7.1 expands ~list; 0x004B96F0 becomes ~list by elimination. Each of the 17 retail calls was read and moved by its own target and the list it destroys. Eleven caller rows drop six made-up spellings for the shared STLport list. Leaves unchanged (RELOCATION_MATCH), no header edit. Built at aa700f9d54.`
