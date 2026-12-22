# B_DELDTOR_2: 14 rows, font state blocks and one vector destructor under their own names, and four rows with wrong class tables

Account B link-first kit (B6), sheet OWNNAMES_DELDTOR_2, two homes B_DTORHOMES_1 left out, and four rows of OWNNAMES_DELDTOR_1. Built at 7cc3692e64. Gated at 7c3657aa9a. Header opt-ins, off by default.

**Problem.** Two deleting destructors carry the name of the root class whose class table they store, so both bodies share one symbol. The constructors that build these classes use local models, and their copies of the deleting destructors differ from retail.
A vector destructor and its `_M_clear` landed under `StdList_Dtor` stand-ins.

**Fix.**
- **Font state blocks.** 0x00A5EE70 and 0x00A63320 are the deleting destructors of CStreamingFontBankStateBlock and CFontBankStateBlock. The constructors 0x00A5F290 and 0x00A63630 take the classes from their headers. 0x00A5EE40 is CStreamingFontBankStateBlock::Set, 0x00A5EE20 its GetDefault; 0x00A632D0 and 0x00A632F0 are GetDefault and Set of CFontBankStateBlock. So every slot of the two class tables has its name, and the class-table check answers "GATE2 OK".
- **Vector.** 0x00594BE8 and 0x00594C10 are ~vector and _M_clear of `std::vector<std::pair<long, CDefPointer<const CContextSensitiveItemDef> > >`.

- **Class tables of four rows.** The script functions 0x00DAC4F0, 0x00DAC650 and 0x00DB2A70 had a local CScriptThing with one or eight slots on a stand-in root class. They use engine/CScriptThing.h now: the table 0x01238C8C has its 79 slots and 0x01231710 its own name. The empty destructor is inline there, so their copies of 0x004AA840 and 0x004AB170 equal those rows.
  0x00BDFD80 is ~CLocalDetailPrimitiveMesh. Its local CEnginePrimitiveHandle had a made-up second virtual, and CMovableResource had a made-up slot 0. The first is gone and the second class comes from its header.
  The class-table check answers "GATE2 OK" for all four; at HEAD each was BAD.

**Names.** Each table row is the only reference to the function in the exe, and no code calls it.

| Row | Only reference | Destructor it runs | Name in |
|---|---|---|---|
| 0x00A5EE70 | slot 0 of 0x0129D594 | the base's, expanded; stores 0x0129C82C | FableWin.pdb, Ego_d.pdb |
| 0x00A63320 | slot 0 of 0x0129DA5C | the base's, expanded; stores 0x0129C82C | FableWin.pdb, Ego_d.pdb |

Both are units of their own. Neither is an Option S row.
- The table of 0x00A5EE70 and 0x00A63320 has the class's own type descriptor. The destructors are compiler-generated in Ego_r.pdb, FableWin.pdb and Ego_d.pdb (`tpi_flags.py`: [COMPGEN]) and have no body of their own in retail.
- 0x00A5EE20 and 0x00A5EE40 are slots 1 and 3 of 0x0129D594, 0x00A632D0 and 0x00A632F0 slots 1 and 3 of 0x0129DA5C; Ego_r.pdb and FableWin.pdb have the four names.
- The ~vector spelling is in FableWin.pdb (one PDB) and in the rows that call it.

**Header changes.** All opt-ins are off by default.

| Header | Opt-in | Text |
|---|---|---|
| engine/CFontBankStateBlock.h | FABLE_RETAIL_CFONTBANKSTATEBLOCK_IMPLICIT_DTOR | leaves the destructor undeclared, so it is implicit |
| engine/CFontBankStateBlock.h | FABLE_RETAIL_CFONTBANKSTATEBLOCK_STATE | the nested block with its members, Ego_r.pdb type record |
| engine/CStreamingFontBankStateBlock.h | FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK_IMPLICIT_DTOR | the same |
| engine/CStreamingFontBankStateBlock.h | FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK_STATE | the nested block with its members, Ego_r.pdb type record |

Three landed rows include one of the two edited headers. None defines an opt-in, so each sees the text it saw before; the two size asserts are pinned to their old line numbers for that (FABLE_STATIC_ASSERT_AT).

**Home changes.** Strong to pick-any, bytes unchanged. Homes: 0x00594BE8, 0x00594C10, instances of the shared std::vector. The two deleting destructors are pick-any, as every `??_G`.
Every landed row that defines one of the new names was compiled and compared with its home (`logs/DEFINERS.tsv`, 4 pairs). All are identical.

**Tests.** Unchanged. All 14 pass.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Debt.** None.

**Copies without a landed row.** NOHOME_BOOK.tsv books one: ??_GCMovableResource at 0x009D5110, slot 0 of the class table 0x0129B860 that 0x00BDFD80 stores. The name has two grounds: reloc_bindings.tsv has 0x009D5110 as `??_ECMovableResource@@UAEPAXI@Z`, the alias of ??_G, for 0x009D5D30, and the type descriptor of the table names CMovableResource. The copy equals retail.

**Left.**
- 0x005F9F14 and 0x005F9F37, ~vector and _M_clear of `std::vector<CDefPointer<const CHeroAbilityDef> >`, wait with the definers 0x005F4B30, 0x005F64DD and 0x0064DB2B: the edit that makes their copies equal also changes reached helper copies that have no address.
- 0x00739760 and 0x00453E1A, the copy constructor and the destructor of CCombatAbilityBlockingData, wait for a kit with the deleting destructor 0x004549B2, which still has a stand-in name: 0x00739760 emits the class table whose slot 0 it is.
- 0x00A3E290, 0x00A3F9C0, 0x00A3F9E0 and 0x00A3EF00, the sound allocators, are in account A's lane.
- 0x005F9F5A and 0x005FA10A call 0x005F9F37 under an older spelling of `_M_clear`.

**Moves.** EXPECTED_MOVES.tsv (9).

## Landing
- Queue subject: `land: 14 rows, font state block deleting destructors and a vector destructor take their own names, four class tables are right, 9 tracker moves`
- Body: `Link-first (account B, B6, kit B_DELDTOR_2): two deleting destructors that carried a root class's name become the functions they are, the constructors that build those classes use the shared headers, and ~vector and _M_clear of a def pointer vector take their STLport names with every landed copy equal to them. Four rows get the right class tables from the shared headers. Leaves unchanged; four new header opt-ins, off by default. Built at 7cc3692e64.`
