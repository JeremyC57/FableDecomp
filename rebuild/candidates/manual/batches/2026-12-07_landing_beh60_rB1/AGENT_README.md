# BEH60 run rB1 (land_scripted): CAIStateGroup_BirdFlyToFood slot 1 to its PDB spelling (unblocks nB1 0x008FF88E)
| address | old self (made-up) | new self (Ego_r + FableWin) | retail references |
|---|---|---|---|
| 0x008FD860 | ?Initialise@CAIStateGroup_BirdFlyToFood_Retail@@QAEXAAVCAIBrain@@AAVCThingAICreature@@JJABVCCharString@@@Z | ?Initialise@CAIStateGroup_BirdFlyToFood@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z | 1 vftable dword (0x0128961C slot 1) |
- The class has no engine header: the row declares it as the landed siblings 0x00913F30 / 0x00913F00 do (CAIStateGroup_FlyingThingBase from its engine header over the
  polymorphic CAIStateGroupBase with _MEMBERS; Ego_r.pdb FoodPos +0x24, FrameLastFoundFood +0x30, sizeof 0x34 asserted). The padded stand-in
  CAIStateGroupBase_Retail goes; the tail call binds the landed self of 0x008FCEC0 (TABLE_CHANGES: delete the made-up ?Initialise@CAIStateGroupBase_Retail@@...JJ...
  line, its only witness). Text identical to HEAD but that relocation (same /Os pragma).
- Census: the old self only in self_symbols.tsv and the HEAD row; the stand-in base spelling only in reloc_bindings.tsv. Retail callers: none (the vftable dword).
- T3: nf320 / nf322 / nF325 (0x008FD860 lines: "base CAIStateGroup_FlyingThingBase has no polymorphic model ... needs that base port first"; the base header now
  derives the polymorphic CAIStateGroupBase, as the landed siblings use it) ask for exactly this port: retire them (T3_PULL.tsv).
## Gates
- vland --recheck-landed strict headers + strict leaf: RELOCATION_MATCH + PASS (strict-clean). HEAD test kept (standalone).
- pk_all: no copies. vtgate2: GATE2 OK. Tracker: 1 move rtti_identified -> agree_pdb. Witness with nB1 (logs/sim_B1): 2 / 2 RELOCATION_MATCH, 0 missing pairs.
- land_check pre: no-claim copy with T3PORT="008fd860:nf320 008fd860:nf322 008fd860:nF325" PASSES; the stock one stops at the claim line.
