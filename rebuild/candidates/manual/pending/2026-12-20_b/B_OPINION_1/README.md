# B_OPINION_1: the list of opinion offsets and the opinion deed effects take their own names

Account B link-first kit (B6). Built at 920e11319f. Gated at 2c1db37439. Three add-only header opt-ins.

**Problem.** Twelve rows stood under propagated labels, stand-in types or shortened template names (LinkedList_Initialize, CNearestBuildingWithProperty, CalcStringLength, a free function for a deleting destructor). Their callers bound them through private stand-ins, so no reference to them could resolve by name.

**Fix.**

| Row | Now | Shown by |
|---|---|---|
| 0x00450D90, 0x00450855 | `_List_base` constructor and clear of list<COpinionTransientOffset> | 0x00456D69 builds the list COpinionDeedEffectsDef::Effects with the first; the landed ~_List_base 0x00450DAB calls the second |
| 0x00471C40 | `_M_insert_dispatch` of that list | the range insert 0x00471C19 calls it; it calls 0x00471C79 per record |
| 0x00471C79 | `_M_create_node` of that list | allocates 0x20 bytes, 8 for the links and 0x18 for the record |
| 0x00471C9A | `COpinionTransientOffset(const COpinionTransientOffset&)` | copies six words; 0x00471C79 calls it on the node's value |
| 0x00479359, 0x00479449 | size and push_back of that list | 0x0047931E writes the first as the count; 0x00479369 calls the second per record |
| 0x0047931E, 0x00479369 | `CPersistTraits<std::list<COpinionTransientOffset> >` TransferBinaryOut and TransferBinaryIn | both PDBs spell them so |
| 0x004792CF | `CPersistContext::Transfer` of that list | calls the two above |
| 0x00456DC0, 0x00456DA4 | destructor and deleting destructor of COpinionDeedEffectsDef | slot 0 of the class table 0x01233E54 is 0x00456DA4, which calls 0x00456DC0 |

- 0x00456D69, the default constructor of COpinionDeedEffectsDef, keeps its name. It is written out on the shared class and stays strong.
- 0x00682810 (CTCCreatureOpinionOfHero::InformOfDeed) keeps its name and text. One line is new: `extern template` for push_back, which the row only calls. Its object held a differing copy of push_back (77 bytes, home 29) and holds none now.
- The list functions are explicit instantiations of stlport/fable_containers.h.

**The compiler-generated destructor 0x00456DC0.** The owner's four conditions (EXTRA_RULES, 2026-12-19):
1. PDB flag: `tpi_flags.py '^COpinionDeedEffectsDef$'` prints `~COpinionDeedEffectsDef void () [COMPGEN]` in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
2. Retail bytes: 35 bytes that destroy WarningText, Reaction, Effects and the base. The class's own table 0x01233E54 is not stored.
3. Match: the row grades RELOCATION_MATCH on engine/COpinionDeedEffectsDef.h.
4. Name: `??1COpinionDeedEffectsDef@@UAE@XZ`, the PDB spelling.

**The copy constructor 0x00471C9A.** The PDBs have it as user-written (`[user]`, not compiler-generated). It stands in the class body in engine/CTCCreatureOpinionOfHero.h (opt-in at HEAD), because retail expands it in 0x00684610 and calls it from 0x00471C79. The row emits that inline function.

**Headers.** All three opt-ins are off by default.
- engine/COpinionDeedEffectsDef.h: `FABLE_RETAIL_COPINIONDEEDEFFECTSDEF_IMPLICIT_COPY_AND_DTOR` leaves the copy constructor and the destructor to the compiler. The two size asserts take the fixed line form (FABLE_STATIC_ASSERT_AT, HEAD's lines 55 and 56), so no other includer changes.
- engine/COpinionDeedReactionDef.h: `FABLE_RETAIL_COPINIONDEEDREACTIONDEF_COPY_DECL` declares the copy constructor (0x00471F60, landed). Only 0x00456DA4 defines it.
- engine/CTCCreatureOpinionOfHero.h: `FABLE_RETAIL_COPINIONTRANSIENTOFFSET_CTOR_DECL` declares the default constructor of COpinionTransientOffset (0x006815F0, landed, strong). Only 0x00479369 defines it.

**Home changes.** Strong to pick-any, bytes unchanged. Homes: 0x00450855, 0x00450D90, 0x00456DA4, 0x00456DC0, 0x00471C79, 0x00471C9A, 0x00479359. Four are template instances, 0x00456DA4 and 0x00456DC0 are compiler-generated, 0x00471C9A is the class's inline copy constructor. 0x00471C40 and 0x00479449 were pick-any before.

**Copies.**
- 0x00684610 (OnSerialise), outside the kit, holds differing copies of 0x00479449 (77 bytes, home 29), 0x00471C79 (60, home 33) and 0x00479359 (24, home 16). They are pre-existing, under exactly these names, and nothing in the object refers to them. Each runs the same body as its home; only inlining and size differ. DIFFCOPY_OK.txt has the details.
  0x00684610 includes engine/CTCCreatureOpinionOfHero.h, so it is INSIDE the kit's include closure. It is harmless because the row does not define the new opt-in: its whole object, compiled with the header before and after the edit, is the same in all 88 sections (contents and flags) and all 249 relocations (offset, name and type), debug records aside.
  No form of the row without these copies matches: size state at the end of the file, with and without `optimize("y", off)`; `extern template` for the three members; forced inlining of push_back and size; and `inline_depth` 0, 1 and 2 around each statement on two texts.
- Two rows use `extern template` for one member function each, an explicit instantiation declaration and no specialisation: 0x00682810 for push_back, 0x00456DA4 for the copy constructor of vector<CCharString> (0x007ACEA0), which it only calls.
- As at HEAD: 0x00682810 holds copies of list<long>: erase (34 bytes, home 0x00429B02), _M_create_node (28, home 0x00429FE3), insert (53, home 0x0042AB33) and push_back (45, home 0x0042B687).

**Test.** 0x0047931E has a new test: it calls the row's function on a real list and a recording stream, with two records and with none. The old one checked a model of it. All 14 pass.

**Proof.** Every row grades MATCH or RELOCATION_MATCH, and its function equals HEAD's under the new names (LEAFEQ.tsv). For each reference of the 14 functions the name was also compared with the name retail's target has after the kit, not only the grade: every reference to a function this kit names carries that name, and no name the kit gives stands at another address in reloc_bindings.tsv. Two names in 0x00682810, which the kit does not touch, differ from the self name of the function they reach: 0x006588DC (its row says CTCVillage_Retail) and 0x0057AE53 (its row has the parameter types CThingList and long).

**Debt.** None.

**Left.**
- 0x00471C19 (the range insert) and 0x00471B73 still stand on stand-in types; 0x00471C19 binds 0x00471C40 through its own name.
- 0x006815F0 keeps its row-local model of the record; its name is right.

**Moves.** EXPECTED_MOVES.tsv (13).

## Landing
- Queue subject: `land: 14 rows, the list of opinion offsets and COpinionDeedEffectsDef's destructors take their own names, 13 tracker moves`
- Body: `Link-first (account B, B6, kit B_OPINION_1): the members of list<COpinionTransientOffset>, its persist functions, the record's copy constructor and the destructors of COpinionDeedEffectsDef take their real names, and their callers bind them through the shared headers. Leaves unchanged; one add-only opt-in each in engine/COpinionDeedEffectsDef.h, engine/COpinionDeedReactionDef.h and engine/CTCCreatureOpinionOfHero.h. Built at 920e11319f.`
