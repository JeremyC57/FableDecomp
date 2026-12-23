# B_MELEEVEC_1: melee abilities, enemy lists, animation events and morph vectors: every caller uses the home's name

Account B link-first kit (B4). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_MELEEVEC_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 98c950652f. Gated at 5695320d9d. It needs no other open kit. No shared header changes. One row gets a compiler flag (part 1).

Homes: 0x00655C13, 0x00655F8B, 0x0065617D, 0x006FD170, 0x0071F5E0, 0x00737F80, 0x00737FF0, 0x007380D0, 0x007381F0, 0x007382B0, 0x00738370, 0x00738720, 0x00738810, 0x0076D6F0, 0x0086D5A0 (strong at HEAD, pick-any here). Outside the kit one landed row, 0x0076D270, holds copies of two of these names that differ from the home; nothing uses them (part 2).

## 1. What changes

**Problem.** Members and helpers of std::vector, std::list and CDefinitionManager had one name in their own row and other names in the rows that call them, because rows wrote the containers and elements out themselves. A link then has open names. The rows now take the real classes and STLport from the shared headers.

**Names closed: 28, 15 of them on the original list.** Every landed row binds one spelling, and no landed object uses a copy under it that differs from the home.

| Group | Homes |
|---|---|
| CTCCombat::AbilityList, vector<CDefPointer<const CMeleeCombatAbilityDef> > | 0x00737CF0 __copy, 0x00738810 __find, 0x00738C20 __destroy_aux, 0x00739BC0 _M_insert_overflow |
| CDefinitionManager::GetDef<CMeleeCombatAbilityDef> | 0x00737F80 by index, 0x00737FF0 by name |
| CTCEnemy's lists, list<CIntelligentPointer<const CThing> > | 0x00654D58 the pointer's copy constructor, 0x00655C13 _M_create_node, 0x00655F8B insert, 0x0065617D push_back, 0x0076D5D0 __find, 0x0076D6F0 find |
| NAnimationEvents, vector<pair<unsigned long, CSmallVector<CEvent, 32> > > | 0x006FCF90 resize |
| Action animation sets | 0x00693140 and 0x008F4990 GetActionAnimSetList, 0x008F4AA0 GetPActionAnimSet (file-local functions of two units) |
| CTCHeroMorph's texture layers | 0x0071F5E0 __unguarded_linear_insert |
| CRandomAppearanceMorph's texture morphs, vector<CVectorMap<unsigned long, CTextureMorph> > | 0x0086D530 __uninitialized_copy, 0x0086D570 __uninitialized_fill_n, 0x0086D5A0 __copy_backward, 0x0086D980 fill, 0x0086E1C0 _M_insert_overflow, 0x0086E4B0 _M_fill_insert, 0x0086EA80 resize |
| Alerts | 0x007449B0 SetAsDirectlyAwareOfPerceivedThing, 0x00744D00 ReactToAlerts, 0x00746260 FindMostRecentMessage<...> |
| Combat types | 0x005BA48A |

**Names that stay open.** The callers here are cured, but rows outside the kit still use another name:

| Home | Still bound under another name by |
|---|---|
| 0x00673E10 | 0x0086E5C0, 0x00674A80, 0x00674CE0 |
| 0x006741E0 | 0x00675B60, 0x0086D980, 0x0086DC50 |
| 0x006FADE0 | 0x006F9820, 0x006FA3F0 |
| 0x00720CB0 | 0x00721360 |
| 0x0076CC00 | 0x0065A852 |
| 0x00A01B50 | 0x006C17B0, 0x0065935E, 0x008D06C0 and others |
| 0x0071EDD0 | its own row; 0x00720CB0 calls it by its STLport name. The row belongs to account A's work |

37 rows.

**Names of the rows' own functions.** Fifteen change (0x00693250 changes only in the hash of its anonymous namespace):

- 0x00744D00 was CTCPerceiveAlert::FindAlertEvent. It is the private CTCPerceiveThing::ReactToAlerts (both PDBs). CTCPerceiveThing::UpdateHearing 0x00744FB0 calls it on its own `this`, and it calls 0x007449B0, a member of the same class. No name set has a class CTCPerceiveAlert.
- 0x006FD170 was CThingPropertyDialog::SetAsAttachingWithMode. It is the one-argument resize of the vector in the table: it builds a default element and calls the two-argument resize 0x006FCF90 of the same vector. Both PDBs have the name.
- 0x00737F80 and 0x00737FF0: the two GetDef<CMeleeCombatAbilityDef> of CDefinitionManager, const, with the pointer parameter (both PDBs); CTCCombat::OnCreate and RemoveMeleeFlourishAbility pass a CDefPointer<const CMeleeCombatAbilityDef>.
- 0x00746260 is const and returns a const event, as both PDBs have it.
- 0x008F4AA0 is GetPActionAnimSet, file-local as the landed 0x00693250, which has the same body in another unit; CCreatureAction_DragonFlyInto::Initialise 0x008F4B00 calls it.
- 0x0065617D, 0x00655F8B, 0x00655C13: push_back, insert and _M_create_node of CTCEnemy's list. The element's copy constructor 0x00654D58 and the call from AddEnemyThing 0x0076D1B0 fix the element type.
- 0x0071F5E0, 0x00738720, 0x00738810, 0x0076D6F0, 0x0086D5A0, 0x0086E4B0: STLport algorithm and vector helpers. Both PDBs are Dinkumware builds, so STLport 4.6 gives the names; the element type comes from the callers in the table.

**The old name of 0x0076D6F0.** ?FindThingInList@@YI... was the own name of two rows, 0x0076D6F0 and 0x0076D850. 0x0076D850 keeps it. Its only binder was 0x0076CC00, which called 0x0076D6F0 and now uses the new name. No table line and no landed object outside 0x0076D850 has the old name after the kit.

**Models.**

- 0x00744D00 takes CTCPerceiveThing, CIntelligentPointer and CFilter_Bind2 from the shared headers.
- 0x0086D5A0 and 0x0086EA80 use the shared vector and CRandomAppearanceMorph.
- 0x006F9F90 destroys its file through CAFile::~CAFile at 0x0099A300 (FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY, as 17 landed rows do). Before, it called the same address as the base's destructor.
- 0x00720CB0 is the landed text plus the opt-in that gives CTCHeroMorph's layer class its base.
- 0x0090F110 keeps the filter models that it has at HEAD; one of them, IsForThing, takes its PDB name CMessageEventFilter_CanBeSeenOrHeard (the check lists it as a new local model). engine/CMessageEventFilters.h defines this class only together with IsOfType, IsOriginatedByThing and CMessageEvent, and the row's own models of these belong to its CFilter_Bind2 and CFilter_Bind3.
- 0x007355F0 and 0x00734320 are the landed texts plus opt-ins. 0x007363A0 becomes a thin row of 0x007355F0, and 0x00739030, 0x00739140, 0x00739250, 0x00739360 thin rows of 0x00734320.

**Compiler flag.** CATALOG_EDITS.tsv, one line: 0x007363A0 `-` to `/O2 /Oy /W3 /Gr`, the flags that its unit's owner 0x007355F0 has at HEAD. The row's own body has no call that shows /Gr and matches without it. The evidence is the vector growth 0x00739BC0 that it calls and emits: retail passes the first two arguments of STLport's free functions there in ecx and edx (0x00739C89 calls __destroy_aux 0x00738C20: 0x00739C87 `mov ecx,[edi]`, 0x00739C7F `mov edx,[edi+0x4]`). With /Gr the emitted copy is equal to the home 0x00739BC0; without it the copy has another body (255 bytes). No other row calls 0x007363A0 by a name that depends on the flag: it is a member function.

## 2. Copies, tests, checks

**Copies that differ from their home (NEQ).** None in the kit: no object of the 37 rows holds one, used or unused. At HEAD 17 of them did.

**Unused copies that differ beside two of the homes (owner's rule of 2026-12-23, DIFFCOPY_OK.txt).** 0x0076D270 CTCEnemy::AddAllyThing, a landed row that the kit does not change.

| Home | Copy in 0x0076D270 | Bytes, home and copy | Removed (member declared only) |
|---|---|---|---|
| 0x0065617D list<CIntelligentPointer<const CThing> >::push_back | the same name | 26, 73 | the row has 66 bytes against 122: does not match |
| 0x00655C13 _M_create_node of the same list | the same name | 33, 58 | the row has 81 bytes against 122: does not match |

- (a) Nothing refers to the copies: the one relocation against each symbol is the .debug$F record of its own section. Retail expands both members in this function.
- (b) They stand there at HEAD under exactly the names that the homes take. The kit does not edit the row, and it edits no header.
- (c) The bodies are the same source: push_back inserts before the sentinel, _M_create_node allocates a node and copies the pointer into it. The copies are compiled for speed with everything expanded, the homes for size with calls.
- (d) The homes come first in link order: catalog lines 125981 (0x0065617D) and 158567 (0x00655C13), the copies' row 339662.
- (e) The last column. The row was also tried on the shared std::list, with insert(end(), x) in place of push_back, and with `extern template`: the first keeps _M_create_node and adds a copy of insert, the second does not match (81 bytes).

**Copies outside the kit.** Equal to the home in every landed row that has one (0x00736590, 0x00736640, 0x00739BC0, 0x0086E1C0 and others).

**Copies with retail's bytes that `logs/copies.txt` calls DIFFERENT.** Three, all with the home's bytes: 0x005BA48A in 0x00720CB0 (only the kind differs: the home is strong; the copy is HEAD's), and 0x0086D980 in 0x0086E4B0 and 0x0086EA80 (only the name of the one callee, 0x006741E0, differs: the row 0x0086D980 stands outside the kit and still calls it by its old name).

**Tests.** All 37 landed tests are unchanged and pass with the new objects. `logs/kit_tests.log`.

**Call targets.** Every call of the 37 functions was compared with retail before the build: 259 references, no wrong target. Row data: no difference.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_MELEEVEC_1, melee abilities, enemy lists, animation events and morph vectors: every caller uses the home's name
- Body: 37 rows, 28 names closed, 15 of them on the original list. Rows that wrote STLport containers, their elements and definition pointers out themselves use the shared headers, so callers and homes have one spelling. 0x00744D00 is CTCPerceiveThing::ReactToAlerts and 0x006FD170 a vector resize (both PDBs). No object of the kit holds a copy that differs from its home any more; 0x0076D270 keeps two unused ones as at HEAD.
