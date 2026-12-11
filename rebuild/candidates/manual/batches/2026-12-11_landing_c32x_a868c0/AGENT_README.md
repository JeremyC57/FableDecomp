# C32X run a868c0: new row 0x00A868C0 CIPhysicsFacesSegmentBase::Calculate (Codex pass 32), with unit A868

Row: 0x00A868C0 `?Calculate@CIPhysicsFacesSegmentBase@@KI_NABV?$CArray@VC3DTriangle2@@@@ABV?$CArray@VC3DVector@@@@ABV?$CArray@G@@JAAVCPlane@@AAV4@4@Z`
(585 B, protected static `__fastcall`; spelled in Ego_r.pdb and FableWin.pdb). New row (no build_candidates.ps1 entry); C32V run form.

## Landing order
**Land in the same commit as the in-place unit `runs/a868`.** That unit:
- respells landed caller 0x00A86B30 to this PDB spelling;
- removes the stand-in table line `?Calculate@CPhysicsFacesSegmentBranch@@SI... 00a868c0 00a86b30`.
Without it the self address keeps two spellings (split_fixable). With it: 00a868c0 split_fixable -> agree_pdb
(evidence/TRACKER_SIM_with_A868.tsv; EXPECTED_MOVES.tsv). Land the BOUNDS line in the same commit.

## Gates (evidence/GATES.txt)
- Grade: RELOCATION_MATCH PASS strict (LANDVERIFY_STRICT_HEADERS + _LEAF) and non-strict; test PASS (includes the row).
- Purity: genuine for source and test; no banned text. PDB sets: egor, fablewin. objcheck9: 0 bad.
- pk_all (--merge-anon --fold-eg): 4 EQ, 26 NOADDR, no NEQ. The EQ copies are at 0x00405C10, 0x005135D0 and 0x009B4A20 (two spellings
  folded there, pre-existing).
- Full-definer /FORCE link: 4 definers, no_object 0, own duplicates 0.
- vt: no vftable reference.
- Tracker sim: alone, 0 moves. With unit A868: 00a868c0 split_fixable -> agree_pdb, 0 new splits.
- TABLE_CHANGES: one add, `?CalculateDividingPlane@CIPhysicsFacesSegmentBase@@KI?AVCPlane@@...` -> 0x00A86110 (witness 00a868c0; no binding at HEAD).
- CATALOG_CHANGES: the row's flags `/O2 /Oy /W3 /d2inlT52`.

## BOUNDS
0x00A86B10, 28 B: a complete thiscall routine after the row's int3 padding. It stores the vftable bound as `??_7CPhysicsFacesSegmentLeaf@@6B@`
(0x0129DEA4) and copy-constructs member +4 through 0x00A87090. It has no reference in the exe; manifest-gaps lists it under host 00a868c0.
Named FUN_00a86b10 as a tail start. Codex's name for it, `??0CPhysicsFacesSegmentLeaf@@QAE@ABV?$CArray@G@@@Z`, is spelled in the Ego_r and
FableWin name sets and fits the shape, but is left to that address's own row.

## What changed against Codex's return
Source and test: Codex's, unchanged (no override). Codex's seven landed-row respells (rows/00a868c0/respell/) are not used, except a spelling-only
respell of 0x00A86B30 (runs/a868, ruling R-A868-CODEX).
