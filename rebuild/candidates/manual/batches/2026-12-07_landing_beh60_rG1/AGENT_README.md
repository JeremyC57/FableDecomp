# BEH60 run rG1 (land_scripted): CAIStateGroup_CreatureGoUnderground slot 11 to its PDB spelling (unblocks nG1 0x00900FFA)
| address | old self (made-up) | new self (Ego_r + FableWin) | retail references |
|---|---|---|---|
| 0x00920710 | ?CAIStateGroup_CreatureGoUnderground_IsRunnable@@YIDPAURN@@@Z (free-function stand-in, char) | ?IsRunnable@CAIStateGroup_CreatureGoUnderground@@MAE_NXZ | 1 vftable dword (0x0128A5D8 slot 11) |
- The class has no engine header: declared in the row as the landed sibling Update 0x00920730 declares it (polymorphic CAIStateGroupBase with _MEMBERS / _GETCREATURE
  and CAIBrain::GetCreature; protected virtuals as both PDBs). The callee 0x0085F120 binds its landed self ?IsUnderground@NCreatureMode@@YI_NABVCThing@@@Z
  (TABLE_CHANGES: delete the made-up ?h_920710@@YIDPAX@Z line, its only witness).
- Shape: `if (IsUnderground(...)) return false; return true;` gives retail's byte-wide `neg al ; sbb al,al ; inc al`; `return !...` gives the dword form.
- The function is instruction-identical to HEAD (relocation: the callee spelling); the inline GetCreature emits as an unreferenced pick-any COMDAT (pk NOADDR).
- Census: old self only in the HEAD row (and rec); ?h_920710@@YIDPAX@Z only in reloc_bindings.tsv and the HEAD row. Retail callers: none (the vftable dword).
- T3: nf324 (0x00920710: "the body uses self typed RN* (another class)") asks for exactly this port: retire it (T3_PULL.tsv).
## Gates
- vland --recheck-landed strict headers + strict leaf: RELOCATION_MATCH + PASS (strict-clean). HEAD test kept (standalone).
- pk_all: no copies (NOADDR 2: the inline GetCreature, pick-any). vtgate2: GATE2 OK.
- Tracker: 2 moves: 0x00920710 rtti_identified -> agree_pdb, and 0x0085F120 split_fixable -> agree_pdb (its made-up second spelling goes with the delete line).
- Witness with nG1 (logs/sim_G1): 2 / 2 RELOCATION_MATCH, 0 missing pairs.
- land_check pre: no-claim copy with T3PORT="00920710:nf324" PASSES; the stock one stops at the claim line.
