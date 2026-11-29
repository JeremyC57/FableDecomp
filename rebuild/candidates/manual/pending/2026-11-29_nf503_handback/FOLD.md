# NF503 item 2: the R498-5 fold tool over the 42 split_pdb_multi addresses + 0x00519970 / 0x00990A10

Status: **tool written and run over all 44 addresses. Result: 0 fold lines proposed.** Five addresses have two bodies that grade equal,
and each of the five then fails an identity check. Because there are no lines, there is no fold-list tracker compare: `rebuild/oracles/fold_list.tsv`
keeps its one NF501 line.

## Tool (tools/fold503.py; FOLD.md form from NF501, mechanical only)
- **Body A** is the self row's HEAD source, built with its catalog flags; the leaf is the self spelling.
- **Body B**, for each other PDB-named spelling s at t: a landed **binder** of s, taken from the spellings column and from
  reloc_bindings.tsv witnesses, since the spellings column can be truncated. It is built with **its own** catalog flags (RHP3-1). B is
  graded only when that object **defines** s, as the pick-any COMDAT its TU emits. No source is written by hand.
- `FOLD_ALLNAMES=1` admits names no PDB set holds (the two STL `_Rb_tree` instantiation pairs).
- **Grade:**
  - the COMDAT's extent against the retail function (catalog bytes, padding trimmed);
  - bytes equal outside relocation fields;
  - each relocation's retail target taken from `reloc_identity.retail_target` (addend from the compiled bytes).
- **FOLD** needs three things:
  - A and B are byte-equal at t;
  - A and B have the same (offset, kind, retail target) list;
  - every B symbol equals its target's tracker self / PDB spelling, A's symbol there, or a listed fold.
- Every compiled source passed the clang precheck in an earlier call (`work/pre_fold.log`: 155 PASS, 3 FAIL skipped). Census compiles
  took no locks.
- Results: `fold/FOLD_RESULTS.tsv`, one line per (address, other PDB spelling).

## Results (44 addresses)
| Outcome | Addresses | Detail |
|---|---:|---|
| NO_DEFINER: no landed binder object emits body B (B is UND there or inline-expanded) | 36 | **9 of them are nf383's "decided vector" addresses** (0x005295B0, 0x00A46790, 0x00A5E2E0, 0x00A3CDD0, 0x00A5E0A0, 0x00A87090, 0x00AE5D80, 0x006B6840, 0x00A49C60). They are binder ports already routed (nf383 q2: port the CArray witnesses onto engine/CArray.h and delete the lines), so they are not fold candidates. The other 27 would need a hand-derived body-B source (not mechanical): research holds under R498-5. Those include 0x0052C7E0 (held by R498-5 anyway), 0x0099A300 (29 spellings), 0x00BFEA30 `__chkstk` / `__alloca_probe`, and 0x00519970 / 0x00990A10 (the STL pair; both binders 0x0051AF80 / 0x00990AD0 bind B without defining it). 3 of the 36 also had body A skipped on a failed clang precheck (0x00A55500, 0x00A5E0A0, 0x00AE5D80) |
| body B differs | 3 | 0x0043E1C0 (`~CCountedPointer<CQuestInfoElement>` from 0x00655EEA: 53 v 44 bytes), 0x005C04BF (ReleaseData<CPerItemData> from 0x005C1946: bytes differ), 0x00993B10 (`~CDataInputStream` from 0x00A4FE60: 11 v 5). Identity conflicts: research |
| bodies equal, identity fails | 5 | see below |

**Bodies equal, but not a fold:**
- **0x00F3B640** `??4?$vector@G...` (Ego_r + FableWin) and `??4?$CArray@G@@QAEAAV0@ABV0@@Z` (FableWin, binder 0x00F3B970):
  - Equal bytes (masked sha1 ed459126d64b both) and 5 relocations to the same targets.
  - T3 line nf383 (0x0043E1C0) records NF390 R3's reading of this address: "decided vector (19 B forwarder, rel32 exactly on the self)".
    Retail's CArray<T>::operator= is a separate 19-byte forwarder that calls this function.
  - Our engine/CArray.h body inlines into the vector body, so B grades equal here, but that is the header's form, not retail's. The
    CArray binding at 0x00F3B640 is the binder's error (nf383 q2: port the witness onto engine/CArray.h and delete the line).
  - **Not proposed.** This is the case the tool cannot see: equal bodies are necessary, not sufficient.
- **0x00448380** `??4?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@...` and `??4?$pair@W4EGameAction@@...`: equal bytes and
  relocations, but the kept spelling is also the tracker spelling at **0x00827F80**. One name, two addresses: identity research.
- **0x007C2930 / 0x00930D20**: `??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@ABV0@@Z` against the two converting constructors
  (`<CThing>` from 0x00955C90, `<CThingPlayerCreature>` from 0x00932B50).
  - All four bodies have one masked hash, 2e525a6a04c1.
  - The kept copy-constructor spelling is claimed at **10 addresses** (0x00654D58, 0x007C2930, 0x0090DEA0, 0x00910BB0, 0x00911600,
    0x00926660, 0x00930D20, 0x00935500, 0x00935A40, 0x00936860).
  - Whether ICF should have merged the separate copies was not measured. Each address's own name is research. Not a fold.
- **0x00AF0710**: the self is a stand-in (`?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z`).
  - `?DeleteData@?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@SIXPAX@Z` (from 0x00AEF1F0) grades equal.
  - `?DeleteData@?$CCountedPointer@VCGuiVarTransferBase@@@@SIXPAX@Z` (from 0x00AEEF40) does not: 8 v 11 bytes.
  - So there is one PDB name with an equal body, which is a self identity candidate, not a fold (FOLLOWUPS F503-4).

## For the coordinator
- No fold-list lines to land. `tools/fold503.py` is the R498-5 tool for later runs, for example after body-B sources exist for the 36
  NO_DEFINER addresses.
- The equal-body result needs one more gate before any line is written: **the kept and folded spellings must each be claimed at this
  address only, and no T3 line may read the address as a forwarder pair.** The tool reports bodies; that check was done by hand here
  (tracker names census plus a T3 reason-text read) and should become a tool check (F503-3).
