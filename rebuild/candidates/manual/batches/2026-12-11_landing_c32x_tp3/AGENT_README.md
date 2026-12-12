# C32X run tp3: Codex pass 32 row 0x0096A8B0 (new row), batch 3 of the 19

| Row | Leaf | Test |
|---|---|---|
| 0x0096A8B0 | `?Initialise@CAIStateGroup_WhisperPotionCombat@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z` | C32X port (all 21 linker-alias lines removed), links the row |

The name is in Ego_r and FableWin (pdb egor,fablewin). Codex's row source (pass32/t1b/0096a8b0) is used unchanged.

## Landing order
**Land runs/pn1 first (same commit or earlier).** The row object defines placement `operator new(unsigned int, void*)` as a pick-any
copy (COMDAT selection 2). The landed 0x00ABCC20 defines it as a strong copy (selection 1), so without pn1 a link of both gives LNK2005
on this Codex row (runs/pn1/evidence/LINK_pn1.txt). Base: d224947aac plus tp1.

## Test port (runs/tp3/tests/0096a8b0_test.cpp, the same text as ovr/)
Codex's test bound 19 of the row's external references to C-named fastcall recorders with linker aliases (plus one alias for the
row itself and one for the CIntelligentPointer<CThing> vtable, 21 lines in all). The port has no linker
pragma. It defines `FABLE_TEST_LINK_SUBJECT` and the row's macro and include lines. It then defines each referenced member directly, with
the body of the recorder Codex bound to it; the recorders' checks and counters are unchanged. The aliased CIntelligentPointer<CThing>
vtable is read from a constructed pointer, and the row is called by its qualified name. Result: 4096 initializer, map-query and
counted-vector cases PASS, the same count as Codex's linked run. The recorder members are R-HOSTMODEL debt (DEBT.tsv).

## Gates (evidence/GATES.txt)
- Grade: RELOCATION_MATCH PASS, strict and plain. Warnings: none. (The earlier STANDIN_LEAF warning in c32ret/g2 does not recur on the
  refreshed tree.)
- Purity: genuine for source and test. Banned text: none.
- pk_all: 13 EQ, 4 EQ_AMBIG, 70 NOADDR, no NEQ.
- Gained-copy check: 4 HOLD lines, all EQ_AMBIG on the CIntelligentPointer<CThing> copy constructor (37 bytes, EQ at four retail
  addresses). Waived by identity: the row's copy has the same sha1 (2e525a6a04c1, relocation fields zeroed) as the four landed copies
  (evidence/WAIVER_EQ_AMBIG.txt).
- objcheck9: 0 bad. Link: 19 definers, 0 duplicates. vtgate2: GATE2 OK.
- Strong-copy check (tree d224947aac): fx/strongidx.py and fx/strongidx2.py (landed .cpp files and rebuild/include headers) over the
  run's own row object, confirmed by compiling: only placement new in 0x00ABCC20 (pn1). The cached definer 0x0040DCE0 was recompiled at
  d224947aac (same symbols, 0 duplicates).
- Tracker: 1 move, `-` -> agree_pdb.
- T3_PORT_QUEUE: no line for the row, T1B family lines included (case-insensitive grep of the whole naming directory).

## Manifest
MANIFEST_RELABEL.tsv: 0x0096A8B0's manifest name is the whole decorated symbol; the relabel sets module
CAIStateGroup_WhisperPotionCombat, name Initialise.
- Codex side files read: NEW_NAMES.tsv names the row and its two string literals (compiler-generated `??_C@` names, which need no
  table line); BINDINGS.tsv: no landed incoming binding, vtable reference 0x0128D5F0.
