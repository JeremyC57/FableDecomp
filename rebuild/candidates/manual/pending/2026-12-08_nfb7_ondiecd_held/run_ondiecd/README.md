# ondiecd (NFB7, PRIORITY nfb7) -- 0x00668ED0's made-up `OnDie` is boost::checked_delete<CThingBodyReorienter> (split from run ondie)

No B address is touched (0x00668ED0 / 0x00863790 are not in UNMATCHED_ROWS.tsv). FABLE_ROOT wt_BEH69 at 06cb20ecd1. **HELD on R522-7 pending H-NFB7-1** (below). Independent of run ondie
(no shared file, header or table line); split out because its T lives in a CThing* header that is not NFB7's.

| address | old self | new self | role |
|---|---|---|---|
| 00668ed0 | made-up `?OnDie@@YIXPAVCTCMapwho@@@Z` | `??$checked_delete@VCThingBodyReorienter@@@boost@@YIXPAVCThingBodyReorienter@@@Z` | boost's scoped_ptr deleter (FableWin 0x01DABC70: **one PDB set**, used as proven and noted) |

## Identity
- FableWin.pdb names 0x01DABC70 with this spelling; Ego_r keeps no out-of-line copy (one PDB set, owner 2026-11-30: "One pdb, use the name but note
  that it is one"; no descriptive_names line).
- The body null-tests, calls ~CThingBodyReorienter 0x00863790 (Ego_r 0x00832BB0 + FableWin 0x02834080, landed under that spelling), frees.
  Ego_r.pdb holds `boost::scoped_ptr<CThingBodyReorienter>` members (CThingCreatureBase +356, CThingDeadCreature +252) and no
  CCountedPointer<CThingBodyReorienter> in any PDB name set: boost's deleter, not a DeleteData. No retail reference (the scoped_ptr owners expand it).

## Port
- The landed 0x004AE810 / 0x004ADD90 boost::checked_delete form (`template <class T> void __fastcall checked_delete(T* x) { typedef char
  type_must_be_complete[sizeof(T)]; delete x; }` + explicit instantiation). CThingBodyReorienter is declared **row-locally** with its out-of-line
  destructor only: engine/CThingBodyReorienter.h is a CThing* header (not NFB7's). The header form is requested as **H-NFB7-1** (HEADER_REQUESTS.tsv):
  an add-only `FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL` (`~CThingBodyReorienter(); // 0x00863790`, after `void ReorientBodyYZForSlopes();`), with its
  row form, PPID proof (3 includers same, control DIFF) and HDRCHECK2 (default and existing macro `same`, the new macro DIFF) in evidence/H-NFB7-1/.
- Test: new tests/00668ed0_test.cpp (`// Pass: OK_00668ed0`; the 007f3f00_test pattern on static storage).

## Hold (R522-7)
HEAD's row-local stand-in was `class CTCMapwho { int dummy; ~CTCMapwho(); }` (dtor defined in the row, noinline, calling `sink`). The respell makes it a
member-less `CThingBodyReorienter` with the destructor declared only. Under R522-7 a layout change of a local model, where `engine/<Class>.h` exists, is a
port onto the shared header, and engine/CThingBodyReorienter.h is a CThing* header (not NFB7's). So the row is handed back fully gated in this
row-local form but **held** until either H-NFB7-1 is granted (then land evidence/H-NFB7-1/00668ed0_header_form.cpp with the header copy: same
bytes, PPID / HDRCHECK2 done; re-grade it) or the coordinator waives R522-7 for this form.

## Gates (evidence/)
- GRADE: new and after **RELOCATION_MATCH PASS non-strict**; strict HEADER_POLICY (SHARED_HEADER_AVAILABLE CThingBodyReorienter) at HEAD and after
  alike (the row-local class; the R-NFB1-2 / R-NFB3-1 precedent: no new debt; cleared when H-NFB7-1 lands). The after grade's display name
  `DeleteObject_00668ed0` is the catalog's; relabel.tsv fixes it at landing.
- RELSYM: 1 object, 0 problems. pk: 1 NOADDR (`??_GCThingBodyReorienter@@QAEPAXI@Z`, the pick-any scalar deleting destructor `delete` instantiates;
  the F-NFB5-2 pattern); no NEQ.
- CENSUS_ondie_shared.txt (the census shared with run ondie, 576 sources, 0 CLFAIL): the new self is defined by no other landed object.
- PPCHECK same; VTGATE2 / vtmi GATE2 OK; PURITY genuine/genuine.
- TRACKER_ondiecd.txt: 2 moves (EXPECTED_MOVES.tsv). land_check pre stops at the claim (coordinator's); lcrest **PASS** (taken while RESULTS.tsv said ACCEPT; the verdict was changed to HOLD afterwards, on R522-7, with no change to rows/, tests/ or the tables).

## Tables
- SELF_SYMBOLS.tsv / relabel.tsv: 00668ed0 (relabel `boost  checked_delete<CThingBodyReorienter>`).
- TABLE_CHANGES.tsv, **reloc_bindings lines deleted (1), none respelt or added**: `??1CTCMapwho@@QAE@XZ 00863790 00668ed0`.
