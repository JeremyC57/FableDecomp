# B_STRONG_31: six Option S units: nine rows that callers copied strongly become thin rows of the caller's file; one of them cures a wrong fade at run time

Account B link-first kit (B7, strong-copy rows). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_STRONG_31.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at de45c0957f. Gated at afdaa3eda4.

**Problem.** Six landed rows define a strong same-file body of a callee whose home is a separate landed row (often under another name). A link gets two definitions, or keeps the stand-in and never reaches the home.
The body cannot simply be removed: VC7.1 uses what it learned from it (registers it leaves alone, memory it does not write), and with the callee only declared each owner below no longer matches.

**Wrong behaviour cured (unit FADE).** At HEAD 0x007786F0 calls its own 60-byte copy of `GFGetValPositionInLimitsLooping`, under another name (pointer parameter), which returns false for a window that wraps past the upper limit. Retail 0x00778610 has 221 bytes and handles
that case, so the linked game would fade such objects wrongly at night. In the kit the file holds the full body and the row 0x00778610 includes it.

**Form.** Option S: the owner file holds the bodies; each home becomes a thin row (its comments, a full `// Leaf:`, one include of the owner). No header edit. No `inline`, no pick-any change: every home stays strong.

## Units

Each unit stands alone. To take one out, drop its files, its OPTION_S lines and its DESCRIPTIVE lines; no other unit refers to it, except that 0x005BFD5E and 0x005BCA87 both bind 0x005BC99C by its new name.

| Unit | Owner | Thin rows | Other rows edited (respell only) |
|---|---|---|---|
| FADE | 0x007786F0 | 0x00778610 | none |
| INVCATEGORY | 0x005BCA87 | 0x005BC99C | none |
| INVSELECTED | 0x005BFD5E | 0x005BEAF5 | none |
| INVITEM | 0x005C150B (one comment line) | 0x005BC450 | 0x005BDEC1 (its own name too) |
| RSM | 0x00A07900 | 0x00A059E0 | 0x00A0A940 |
| POOLED | 0x00C265B0 | 0x00C265A0, 0x00C265E0, 0x00C26630 | none |
| SALSW2D | 0x00C5CA60 (text not changed, not in the kit) | 0x00C5C980 | none |

**INVSELECTED.** 0x005BFD5E held a second body of `GetAllSelectedItems` 0x005BEAF5 that read each category's highlighted item. Retail 0x005BEAF5 calls 0x005BC99C (at 0x005BEB28), which reads +0x20, the selected item. Both bodies are now one, with the retail callee.
With the member only declared the owner has 432 bytes, not 425.

## Evidence that owner and thin rows come from one retail object

**Proven by the PDBs** (DBI section contributions, both PDBs):

| Unit | Object | Ego_r.pdb module | FableWin.pdb module |
|---|---|---|---|
| INVCATEGORY, INVSELECTED, INVITEM | tc_inventory_base.obj | 261 | 260 |
| RSM | lib_render_state_manager.obj | 1021 | 1020 |
| FADE | tc_time_appearance_fade.obj | 198 | 197 |

The three inventory units are one object in retail. They stay separate because their bodies do not need each other.

**Likely, not proven** (libpk has no PDB). "The owner DIFFERs when the body is hidden" proves only that the compiler saw the body while it compiled the owner, not whether it stood in the same .cpp or in a header; an address run makes one source file likely.

| Unit | Hidden body -> owner | Address run | More | So |
|---|---|---|---|---|
| SALSW2D | see below | 0x00C5C980, 0x00C5CA60 | the SDK's CODAApi.lib has `CalcParams`, `SpeakerIdToChannel` and its own static `sal_levelToGain` in SalSw2DVoice.obj | one source file likely; the SDK object is another build of the source |
| POOLED | Release 49 v 47; EventStop / EventRelease 28 v 17 | 0x00C265A0 .. 0x00C26640 | two of the callers are slots 1 and 4 of one vftable, 0x012B3FDC | one source file likely; a small member inline in a header would fit as well, but retail keeps one out-of-line copy inside the run |

SALSW2D: the owner is as landed. It also holds its own file static `sal_levelToGain`, whose row 0x00C5C130 is not in this kit: the builder refuses the row's new name because 0x00C54AE0, the 3D voice file's copy, already has it.

## Parents first

`logs/PARENTS.txt` lists every strong function of each owner's object at HEAD and in the kit, with its landed row. In the kit no owner has a strong copy of a landed row outside its unit. The owner's landed `sal_alog`
in SALSW2D is a file static under another name than the row 0x00C5C0B0; it is as at HEAD.

## Copies

`logs/PA.txt` compares each thin row's HEAD home with the owner's kit object (comdat_cmp): identical, except
- 0x00C265E0, 0x00C26630: same bytes; the two callee names change (`CMember::IsStateOne` / `Complete` -> `CPooledResource::IsActive` / `Deactivate`).
- 0x00C5C980: same bytes; the jump table's `$L` label numbers differ.
- 0x005BEAF5: same bytes; one callee name changes (`GetHighlightedItem` -> `GetSelectedItem`).

The pick-any copies of landed rows are all identical to their homes. Step 6b compares 0 landed copies outside the kit: 0 are IDENTICAL to their homes.

**Home changes.** None: every home was strong and stays strong.

## Names

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x005BC99C | CCategory_GetHighlightedItem | NInventory::CCategory::GetSelectedItem | Ego_r.pdb 0x0061F7C5 + FableWin.pdb 0x023637CB (HEAD had the neighbour's name) |
| 0x005BCA87 | CTCInventoryBase_Retail::IsItemSelected | NInventory::CTCInventoryBase::IsItemSelected | Ego_r.pdb 0x0061F8CD + FableWin.pdb 0x02368039 |
| 0x005BC450 | CItem_Methods::IsSameItemTypeAsDefIndex | NInventory::CItem::IsSameItemTypeAsDefIndex | Ego_r.pdb 0x0061F2D6 + FableWin.pdb 0x0235F53C |
| 0x005BDEC1 | CCategory_Retail::SelectItemOfType | NInventory::CCategory::SelectItemOfType | Ego_r.pdb + FableWin.pdb; 0x005BDFB1 already bound it |
| 0x00A07900 | CRenderStateManager_Methods::Init | CRenderStateManager::Init | Ego_r.pdb 0x00B72200 + FableWin.pdb 0x030ED1E0 |
| 0x00C5C980 | SpeakerToChannelIndex | CSalSw2DVoice::SpeakerIdToChannel | SDK symbol, one source |
| 0x00C265E0, 0x00C26630 | NUnprovenLibraryState::CMember::OnEventOne / OnEventFour | CPooledResource::EventStop / EventRelease | descriptive: libpk/CPooledResource.h's names of those slots |

DESCRIPTIVE.tsv has four lines (with 0x00C265A0's landed name, which had none).

**Local models.** Gone: 0x005BDEC1's local category and vector (now the shared NInventory::CCategory), and with the thin rows `CMember` of `NUnprovenLibraryState`, `CTCInventoryBase_Retail`, `CItem_Methods` as the home's class, `CRenderStateManager_Methods`,
and the local CThing, CTCBase, CWorld and time models of 0x007786F0. 0x005BDEC1 keeps its local predicate and slot-33 models, 0x00A0A940 its local owner class.

**Table.** TABLE_CHANGES.tsv: the old spellings go with their last binder.

**Tests.** Unchanged (`logs/kit_tests.log`).

**EXPECTED_MOVES (13).**
- split_fixable to agree_pdb: 0x005BC450, 0x005BC479, 0x005BC99C, 0x005BCA87, 0x005BDEC1, 0x00778610, 0x00A04630, 0x00A059E0.
- split_unknown to agree_pdb: 0x00A07900.
- split_unknown to agree_descriptive: 0x00C265A0, 0x00C5C980.
- standin to agree_descriptive: 0x00C265E0, 0x00C26630.
Nothing gets worse.

Not in the kit: the units OBJECTMAP and SUBEVENT and 0x005BF482 with its chain (kit B_STRONG_31B), SOUNDPARAMS (account A's), and TARGETSORT: `GetThingCompareMultiplier` 0x007F9E70 is in tc_targeting_spirit.obj in Ego_r.pdb and in tc_targeting_player.obj in FableWin.pdb, so it is a header inline.

## Landing

- Queue subject: land: B_STRONG_31, the time-of-day fade calls the real wrapping window test 0x00778610, and eight more callees that callers copied strongly become thin rows of the caller's file
- Body: 17 rows, nine thin homes, eight names corrected, no header edit. Each owner only matches when the compiler has seen the callee's body, so the owner's file holds both and the callee's row includes it. No order with other kits.
