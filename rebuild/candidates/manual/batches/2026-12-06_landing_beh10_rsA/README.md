# Landing BEH10 (2026-12-06): 7 of 26 handed-back rows, and the rulings on BEH10's questions

BEH10 handed back runs rsA (11), rsB (5), rsT (3), u1 + b1 (CThing::Alloc unit) and rsG (5). The coordinator trimmed them by the rulings below,
re-ran land_check pre on each trimmed run at HEAD 4c53293618 + DEF8 brief, and landed:

| record | rows |
|---|---|
| `2026-12-06_landing_beh10_rsA` | 0x00962B80 `?OnReplace@CAIStateGroup_VersusEnemyBase@@...` onto the shared header (new add-only `_ONREPLACE` opt-in) |
| `2026-12-06_landing_beh10_rsB` | 0x009340F0 `?OnReplace@CAIStateGroup_MinionKidGroupTag@@UAEXXZ` onto the shared header (`_ONREPLACE`); its own T3 line nf324 closed (T3_CLOSED.tsv) |
| `2026-12-06_landing_beh10_rsG` | five `??_G` thin rows 0x008FF932, 0x008FF872, 0x008FEBC5, 0x008FEDBF, 0x008FF3FC (each includes the landed Alloc row) |

Gates: both headers unchanged at HEAD since the agent's base, no removed line, 17 includers preprocess identically. Tracker over the round:
exactly the 7 expected moves (rtti_identified -> agree_pdb; agree_pdb 33,408). pk: 0x008FEBC5 gains a NEQ `??_G?$CIntelligentPointer@VCThing@@`
copy at table address 0x004A9710, byte-identical (COMDAT hash b6cfbdc43d77) to the copy the landed 0x00901F0D Alloc object carries, so the
NF532-4 waiver applies; its two `??0?$CIntelligentPointer` findings are equal-length EQ_AMBIG reads (R-WFB1-AMBIG). Slot reader (rsG): 21 of 22
derived lines applied; the 22nd would bind `??_ECAIStateGroup_GoToBed@@UAEPAXI@Z` at 0x008FEB97, landed as a free `??_G` stand-in (queued
`PRIORITY beh10`). The five rsG rows were relabelled to the catalog form `scalar deleting destructor'`. 0x00962B80's object carries no
Access symbol (ruling 6).

## Rulings
0. **R522-7 applies to every respell** (RULES_DIGEST): a respell inside a row-local model may change only name, access and qualifiers. Making a
   method of a pad-modelled or non-polymorphic row-local class `virtual` adds a vptr, so it is a port onto the shared header (an add-only
   virtual-model opt-in). The rs1 landing broke this on three rows; see the correction in `2026-12-06_landing_beh9_rs1/README.md`. "As rs1
   did" is not a precedent.
1. **0x00934920:** RN564-2 (land_check pk, machine-checked) lets a leaf-referenced NEQ copy pass as debt when HEAD's object has it identically
   and the run gives it no self or table line. It may land as a run if land_check post's pk stage passes it under RN564-2; otherwise hold.
2. **CThing::Alloc 0x004CD4D0:** FableWin marks Alloc inline, so the retail form is in-class (AUTH30 R2), defined in CThing.h under an opt-in and
   emitted from the owner TU 0x004C7380 (operator new is not inline, so they share a TU). One in-class attempt before the out-of-line unit
   form is accepted. Held with rsT (below).
3. **rsG:** accepted (gdtor precedent); each thin row grades its own `??_G` (strict leaf).
4. **`--release-t3 nf324` for 0x008FDB67 / 0x009425E0: no.** The rows answer the T3 line with local classes, so releasing would close it
   unported. 0x009340F0's nf324 line is its own port and the row does it on the shared header, so that one line is closed.
5. **The 8 row-local real-class rows** (0x00917AD0, 0x00919000, 0x00919020, 0x00946650, 0x00946670, 0x00917110, 0x009425E0, 0x008FDB67):
   held for header virtual-model opt-ins (R522-7). The same holds 0x0096C870, 0x009174D0, 0x0096CB20 (rsA) and 0x00902134 (rsB): each turns a
   row-local pad struct or non-virtual member into a polymorphic class.
6. **Access structs:** a helper that is a PDB-named member of the real class (or its base) needs the header opt-in; otherwise the struct is
   accepted when the object carries no Access symbol. 0x00970610 and 0x0095B280 call `GetCreature`, a PDB member of CAIStateGroupBase
   (`?GetCreature@CAIStateGroupBase@@IBE...`): held for that opt-in. 0x00962B80 calls only `GetPBrain` (no PDB member): accepted.
7. **0x0093D720:** stays held under T3 nf290.
- **rsT (0x00A36F70 / 0x004C7380 / 0x004CA1D0): held.** Its rows declare a local `class CClassFactory` with the new member although
  `engine/CClassFactory.h` exists (shared-header rule; more than a rename, R522-7). It lands with the CClassFactory.h opt-in
  (HEADER_REQUESTS.tsv; granted to the BEH lane), relabel.tsv applied first.
- Table: rsA's `delete` (witness 0x0095B280) and rsB's two `delete`s (witness 0x00917110) were dropped with their held witnesses.
- Lock: every grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists.
