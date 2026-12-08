# dd6baa70 (NFB5, acctB_b12b7) -- 0x006BAA70 is CCountedPointer<CFaction>::DeleteData(void*)

**Clears B's 0x006B97E0 RELOC_NAME** (CFactionManager ctor; held when this brief was written, landed by B since on main,
`batches/2026-12-08_landing_acctB_b12b7`, with exactly this one warning): its inlined `mov [eax+4], 0x006BAA70` names
`?DeleteData@?$CCountedPointer@VCFaction@@@@SIXPAX@Z`, which after this run is 0x006BAA70's self (no table line needed).
No B address is touched; 0x006B97E0's catalog label stays B's. B's landing changed engine/CFaction.h add-only (new switches); this row uses
its default path (PPCHECK: worktree v main include, same).

| address | old | new |
|---|---|---|
| 006baa70 (self) | made-up `?OnDie@@YIXPAVCTCMapwho@@@Z` (Leaf `OnDie`; local `CTCMapwho` / `CFaction` stand-ins; the same made-up spelling is the self of 6 other rows) | `?DeleteData@?$CCountedPointer@VCFaction@@@@SIXPAX@Z` (engine/CFaction.h + engine/CCountedPointer.h) |
| catalog / manifest | `_global::DeleteObject_006baa70` | `CCountedPointer<CFaction>::DeleteData` (relabel.tsv) |

## Name evidence (two PDB sets)
- Ego_r.pdb 0x006F6610 `?DeleteData@?$CCountedPointer@VCFaction@@@@SIXPAX@Z` (S_GPROC32 in release\faction_manager.obj, B's note);
  FableWin.pdb 0x024456B0, the same symbol. Ego_d carved names: none. Proven (two sets): no descriptive line.
- **Not an ICF fold** (evidence/CALLERS.txt): each PDB carries only this one name at that address; retail has 14 calls / jmps to ~CFaction
  0x006BA6D0 and only 0x006BAA77 sits in a null-test + dtor + operator-delete body, so no other DeleteData<T> (or any other function) shares
  these bytes; a fold would need the same relocation target, which only a CFaction deleter has. Self chosen = the PDB name.
- Identity: retail references 0x006BAA70 only as an immediate: `mov [eax+4],0x006BAA70` at 0x006B9903 (inside B's 0x006B97E0, the inlined
  CCountedPointer<CFaction>(CFaction*) count block) and at 0x006BAE56 (the out-of-line CCountedPointer<CFaction>(CFaction*) 0x006BAE30, no
  manifest row). No call / jmp targets it (CCPPointerInfo::DeleteFunc, engine/CCountedPointer.h header comment).

## Port
- The shared CCountedPointer<T>::DeleteData body (`delete static_cast<T*>(data)`) with T = CFaction from engine/CFaction.h (~CFaction declared
  out of line, retail 0x006BA6D0), explicit instantiation of the member alone (`template void FABLE_FASTCALL CCountedPointer<CFaction>::DeleteData(void*);`,
  the landed 0x00443500 form). No opt-in macro, no header change (no HEADERS/, no ppid needed). The old `#pragma optimize("t",on)` dropped
  (it is the /O2 default; the bytes match without it). Flags: catalog default (no `// Flags:` line, as HEAD).
- Test: the HEAD test's behaviour (dtor + delete once for a pointer, nothing for null), calling `CCountedPointer<CFaction>::DeleteData` through a
  minimal declaration of the class template (the row's mangled name); prints `OK_006baa70` (pass pattern unchanged).
- Source path keeps its HEAD name `rebuild/src/compiled/00/6b/CTCMapwho_OnDie_006baa70.cpp` (rows/ maps by address). A rename to
  `CCountedPointerCFaction_DeleteData_006baa70.cpp` is cosmetic and the coordinator's call.

## Gates (evidence/)
- GRADE_head_*: RELOCATION_MATCH PASS non-strict; strict fails HEADER_POLICY (SHARED_HEADER_AVAILABLE CTCMapwho, CFaction).
- GRADE_new_*: **RELOCATION_MATCH PASS strict and non-strict**, no warning.
- RELSYM: 0 problems. pk (pk_new_006baa70.tsv): 1 NOADDR pick-any `??_GCFaction@@QAEPAXI@Z` (the header class's scalar deleting dtor the
  `delete` instantiates; FableWin 0x02445980, inlined everywhere in retail; unreferenced), no NEQ. HEAD's object: the old spelling EQ_AMBIG
  over 6 other addresses (00668ed0 00676720 007a4120 007f3f00 009a73b0 00aecca0) -- the one-address-one-name breach this run ends for 0x006BAA70.
- PPCHECK 2 same / 0 DIFF; VTGATE2 / vtmi GATE2 OK (new and HEAD).
- CENSUS_dd6baa70.txt: 380 landed sources (CFaction / OnDie / CFaction(Manager).h), catalog route, 0 CLFAIL: no landed object defines or
  references the new spelling except this row; nobody references `?OnDie@@YIXPAVCTCMapwho@@@Z` (6 other rows define it as their own self).
- TRACKER_dd6baa70.txt: 2 moves: 0x006BAA70 standin -> agree_pdb; 0x00668ED0 standin -> agree_unverified (the tracker counted the OnDie
  spelling as a 2-address shared stand-in, 0x00668ED0 + 0x006BAA70; 0x00668ED0's own made-up name is unchanged). EXPECTED_MOVES.tsv.
- land_check pre stops at the claim (coordinator's); lcrest: **PASS** (holds, results, stale, HEAD graded + pk_head).

## Tables
- TABLE_CHANGES.tsv: none (no reloc_bindings line names 0x006BAA70 or either spelling). **reloc_bindings lines deleted or respelt: none.**
- SELF_SYMBOLS.tsv: 006baa70. relabel.tsv: 006baa70 -> CCountedPointer<CFaction> / DeleteData.
