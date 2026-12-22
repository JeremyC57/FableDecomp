# B_OWN_1: nine rows leave shared stand-in names, and the context-sensitive item sort takes its real element

Account B link-first kit (B7), from sheets OWNNAMES_SINGLETON and CTXDEF_PAIR and `naming/link_first/LINK_OWN_NAMES.tsv`. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_OWN_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 7b8fd43b96, on one throwaway commit that held only the new header (the builder takes no new header; the commit was never pushed and is dropped; pre-checks and gate run on plain FullDecomp, `FILES.tsv` adds the header). Gated at 66fd141aa7.

**Problem.** Each of these rows defined a name that belongs to another address, or a stand-in, so a link either finds two definitions or misses the one its callers bind. 0x00592DFB had the name of 0x005F8578, 0x0046FECE and 0x004EA2AE that of 0x00AC1EC0,
0x0066C000 and 0x0066C150 that of 0x00A62AC0, and four rows shared `??_GCTBaseSingleton`. The three right owners are not edited.

**Rows (23).**

| Row | Name now | Source of the name |
|---|---|---|
| 0x004360F0 | CTBaseSingleton<CEngineManager> deleting destructor | Ego_r.pdb (one PDB for `??_G`) |
| 0x004A7D00 | CTBaseSingleton<CSkeletalMorphResourceManager> deleting destructor | FableWin.pdb (one) |
| 0x009EDB70 | CTBaseSingleton<CConsole> deleting destructor | Ego_d (one) |
| 0x009F0710 | CTBaseSingleton<CCodeSectionManager> deleting destructor | Ego_r.pdb (one) |
| 0x0046FECE, 0x0046FEDB | CAppearanceModifierGraphics constructor, destructor | FableWin.pdb (one); the landed caller 0x0046FE40 binds both |
| 0x004EA2AE | CPersistTraits<NGraphicAppearance::CReplaceableMeshes> constructor | FableWin.pdb (one); the landed caller 0x004EA21E binds it |
| 0x0066C000, 0x0066C150 | CSmallVector<NAnimationEvents::CEvent, 32> destructor, Clear | FableWin.pdb (one) |
| 0x00592DFB | pair<long, CDefPointer<const CContextSensitiveItemDef> > copy constructor | callers |
| 0x00593800, 0x0059382B | `__uninitialized_copy`, `__uninitialized_fill_n` of that pair | callers |
| 0x00594D36, 0x00594E15 | `_M_insert_overflow`, `push_back` of its vector | callers |
| 0x0059474E, 0x00594B59, 0x00594C33 | `__pop_heap_aux`, `__insertion_sort`, `__final_insertion_sort` with CContextSensitivePriorityCompare | callers |
| 0x005FA03B, 0x005F85AB | `__final_insertion_sort`, `__unguarded_insertion_sort_aux` of pair<long, EHeroAbility> | callers |
| 0x005FA07F, 0x005F85F1 | the same two of pair<long, long> | callers |
| 0x004CBED0 | `__adjust_heap` of pair<ETCInterfaceType, CTCBase*> | callers |
| 0x004CB640 | `__push_heap` of the same pair | its only caller, 0x004CBED0 |

- The four CTBaseSingleton classes: each function is the only slot of a vftable whose RTTI names the class. The form is that of the landed 0x009C5B60; the scaffold class is `__declspec(novtable)`, so the object holds only the table of the singleton.
  Read in retail: each of the four functions stores one table and no other, at +8, and none stores a table of a derived class, so `novtable` hides nothing:

| Row | Table it stores | Class of the table |
|---|---|---|
| 0x004360F0 | 0x0123156C | CTBaseSingleton<CEngineManager> |
| 0x004A7D00 | 0x01238C50 | CTBaseSingleton<CSkeletalMorphResourceManager> |
| 0x009EDB70 | 0x0129C44C | CTBaseSingleton<CConsole> |
| 0x009F0710 | 0x0129C75C | CTBaseSingleton<CCodeSectionManager> |

- **Which of the two equal bodies is which.** 0x0066C000 and 0x0066C150 have the same bytes and no caller. FableWin.pdb has the destructor before `begin` / `end` and `Clear` after them; retail has 0x0066C000 before and 0x0066C150 after the accessors. Class and element are
  read from CTCSoundPlayer::PlayAllSoundEvents 0x0066B370; the order is inferred.
- The STLport names have one source, the callers (`DESCRIPTIVE.tsv`, basis one-source:caller-binding). The bodies are explicit instantiations of the shared headers.

**Headers.**
- engine/CAppearanceModifierGraphics.h: add-only opt-in `FABLE_RETAIL_APPEARANCE_MODIFIER_LIFETIME`, off by default: the constructor and destructor declared. Only 0x0046FECE and the tests of 0x0046FECE / 0x0046FEDB define it. 0x0046FEDB emits the implicit destructor (pick-any), because the landed 0x0045641A holds an identical copy.
- engine/CContextSensitivePriorityCompare.h is new: the empty comparator (Ego_r.pdb), its `operator()` 0x005928A8 declared only. Three rows need the class by value.

**Home changes, strong -> pick-any.** The explicit instantiations of shared templates. Landed objects outside the kit hold 53 copies of these names: 43 are IDENTICAL to the new home; 10 differ and are the copies those objects have at HEAD already (`??_G` of two singletons in constructor rows, `~CSmallVector` in four animation-event rows). None is in a kit row, and the kit changes none.

**Copies.** `logs/ALLCOPIES.txt`: the kit's objects gain 7 copies of landed homes, all IDENTICAL. 0x00594E15 takes the opt-ins of 0x00594D36, so its copy of `_M_insert_overflow` is IDENTICAL to that home too. No PK_DEBT line.

**EXPECTED_MOVES (30).**
- agree_std to agree_pdb: 0x004360F0, 0x004A7D00, 0x009EDB70, 0x009F0710.
- split_pdb_multi to agree_pdb: 0x0046FECE, 0x004EA2AE.
- split_fixable to agree_pdb: 0x0046FEDB, 0x0123156C, 0x01238C50, 0x0129C44C.
- split_unknown to agree_descriptive: 0x004CBED0, 0x00593800, 0x0059382B, 0x0059474E, 0x00594B59, 0x00594C33, 0x00594D36, 0x00594E15, 0x005F85AB, 0x005F85F1, 0x005FA03B, 0x005FA07F.
- split_fixable to agree_descriptive: 0x00592DFB.
- split_unknown to agree_std: 0x00593E10, 0x00594946, 0x005F7CD0, 0x005F7D15, 0x005F9CDE, 0x005F9D16.
- rtti_conflict to split_fixable: 0x0129C75C.

**Tests.** Eight tests are replaced.
- 0x0046FECE, 0x0046FEDB, 0x004EA2AE (`naked` + `__asm` before), 0x0066C000 and 0x0066C150 held a copy of the body or a local class instead of calling the row. The new ones check the same results and more: the first three call the row's function, the two CSmallVector tests call the shared template that the row instantiates.
- 0x00594C33, 0x005FA03B and 0x005FA07F linked the row under its old name. The new ones still call the row, check the same two ranges, and also the range and the null tag of the unguarded sort.
The other rows' tests are unchanged.

## Landing

- Queue subject: land: B_OWN_1, nine rows leave names of other addresses and the context-sensitive item sort takes its real element, 23 rows
- Body: 23 rows, one add-only opt-in in engine/CAppearanceModifierGraphics.h, one new header engine/CContextSensitivePriorityCompare.h, eight tests replaced. No order with other kits.
