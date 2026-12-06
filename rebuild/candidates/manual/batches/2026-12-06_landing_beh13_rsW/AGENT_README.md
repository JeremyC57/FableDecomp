# runs/rsW (agent BEH13): CAIStateGroup_MinionSitAtWork -- new PDB header, ctor 0x008FF28D ported, Alloc 0x0090215C repointed, 0x008FF29F ??_G
Order: HEADERS/engine/CAIStateGroup_MinionSitAtWork.h (NEW) -> relabel.tsv -> run. Independent of rsU / rsG. ON RULING (RULINGS_NEEDED 3): the
0x008FF28D constructing helper is a new form (no landed R1 implicit-ctor COMDAT row precedent).
- engine/CAIStateGroup_MinionSitAtWork.h (NEW, hdrcheck2 NEW; no landed includer at HEAD): the class model the landed Alloc row 0x0090215C declared,
  moved verbatim (the MinionSitAtHome.h precedent; ruling beh11_rsP 1): Ego_r sizeof 0x3C, no own members, slots 14 / 16 bound to the landed rows,
  Alloc; no ctor (R1: compiler-generated in Ego_r + FableWin).
- 0x0090215C Alloc: REPOINT onto the header (rename-free; object: 15 / 15 COMDATs identical to HEAD's, comdatcmp).
- 0x008FF28D ??0 (FableWin, one PDB): PORT (R522-7). HEAD's row-local 3-class model emitted a short ??_7CAIStateGroup_MinionSitAtWork (ruling 9 BAD)
  and a 30-byte /O2 ??_G copy (NEQ to retail's 28-byte /Os 0x008FF29F; comdatcmp DIFFER). Now the shared models, /Os (retail 0x008FF29F follows
  0x008FF28D in the same TU and matches only under /Os), and the implicit ctor's COMDAT is emitted through a constructing helper (placement new,
  `Fidelity: scaffolding, not retail`; new form, on ruling; retail has no E8 / E9 call site to 0x008FF28D or 0x008FF29F). Its COMDATs equal the landed Alloc 0x0090215C object's (14 identical; only the
  ctor and the helper are its own).
- 0x008FF29F ??_GCAIStateGroup_MinionSitAtWork@@UAEPAXI@Z (FableWin, one PDB): RENAME, rsG-form thin row on the ctor TU 0x008FF28D.
Gates: vland --recheck-landed strict headers + strict leaf: 3 RELOCATION_MATCH PASS (WARN only STANDIN_LEAF: relabel.tsv). vtgate2 GATE2 OK on all
three objects (??_7CAIStateGroup_MinionSitAtWork 19, ??_7CAIStateGroup_MinionSitOnSeatBase 19, ??_7?$CIntelligentPointer<CThing> 1). pk_all 0 NEQ
(PK_new.tsv). NF532-4: the ??_G?$CIntelligentPointer@VCThing@@ copy the ctor object gains (pk NOADDR) is byte- and relocation-identical (COMDAT hash
cb33112ffcff) to the copy in the landed Alloc 0x0090215C object. No reloc_bindings line names the stand-in (TABLE: none). Tracker (trksim): exactly
the EXPECTED_MOVES line. land_check pre: PASS except the claim test (tools/land_check_noclaim.py).
Follow-up census: 0x0090F770 GetPOwnerObject / 0x0090FBF0 IsStateGroupStillValid still declare the class locally (port onto the new header later).
Landed includer: 0x008FF271 (BEH12's ??_G thin row) includes 0x0090215C: compiled on the shadow with this run's sources, its object is identical
to HEAD's (comdatcmp 15 / 15); land_scripted re-grades it as an includer. Thin row 0x008FF29F includes 0x008FF28D from this run: land_scripted
copies every rows/ file before it grades (step 2), so it resolves to the ported ctor. PPCHECK: 0 ctor declarations (R1 implicit) in 0x008FF28D /
0x0090215C.
