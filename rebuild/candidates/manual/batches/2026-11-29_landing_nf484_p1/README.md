# Landing nf484 p1 + r1 (Account A, 2026-11-29): 47 self flips onto the PDB virtual spelling (agree_pdb 31,139 -> 31,186)

Hand-back: `pending/2026-11-29_nf484_handback/` (NOTES, TRIAGE, STATUS, RULINGS_NEEDED). Tools: `naming_batch/agent_tools/nf484/` (port484.py
with the R483-1 checks; namegate484.py; run484 / runpair484s with the strict check; finalize / pending / status / mkbatch helpers).

## Rows
- **p1 (10), the R483-1 pilot** (route B-nobase; bases CTCBase 8, CAEnvironmentInteraction 1, CPSCBase 1): 0049BDC0 0055D5D0 0071AB10
  0071B200 007224E0 0077CD50 00783A10 007CEE40 007E59B0 00B0F8E0. Four rows name a dropped field (`ParentThing`) and bind the header's
  member at the same offset, no cast.
- **r1 (37)**, landed after R484-2 / R484-3 / R484-4 (advisor decision, owner delegated): 16 empty HEAD models (sizeof(base)), 9 unused pads
  straddling the base end (split), 12 unused placeholder virtuals dropped (and 3 rows with pad + placeholder counted in those). NF484 parked them
  as `HOLD pending`; the coordinator flipped exactly those 37 to ACCEPT in a copy (`RESULTS_as_landed.tsv`); its 3 real holds stay held
  (0x007DA090 `.drectve` gains an /alternatename; 0x00B17910 / 0x00B18720 tests declare the non-virtual self).

## Gates (NF484, CHECKS.tsv)
vland HEAD v new at one path; objgate ALL_EQ under exactly the self rename, no new COMDAT, `.drectve` equal; namegate484 NO_WORSE (new row
graded against its NEW self); pk OK; /FORCE link PASS with the planted control; strict check (r449d) no regression (p1: 9 HEADER_POLICY ->
HEADER_POLICY, 007224E0 PASS -> PASS); the new object defines the pool's PDB virtual and no longer the QAE self; override at the retail slot;
self census of 12 HEAD objects: the old spelling is referenced nowhere.

## At landing
NF484's 47 locks released; reloc_bindings.tsv has no line for any old / new self spelling; every new self equals the pool's `both`-sets PDB
virtual. land_scripted.py 10 / 10 and 37 / 37 PASS. 0x00B109B0 keeps `// Leaf: vfunc_31` (graded RELOCATION_MATCH PASS on it); its object
defines `?GetApproximateSplineLength@CPSCEmitterGeneric@NParticleEngine@@UAEMXZ` and not the QAE spelling (checked by hand).
self_symbols.tsv takes the 47 new symbols. Tracker: agree_pdb 31,186 (+47: 40 agree_unverified, 7 rtti_identified), T3 19,866.

## R484-6 recheck of the earlier self flips (coordinator, 2026-11-29)
name_gate.py over the 49 landed rows of nf482 c1 and nf483 b1 / b2, HEAD source against its old self and the landed source against its new
self (`evidence/R484-6_namegate_recheck.tsv`; script `agent_tools/coordinator/ng_recheck_484_6.py`): **49 / 49 NO_WORSE**, each row losing
1-3 FAIL lines (its own agree_unverified line). 0x0045F178 reads `row does not match: DIFFER` on both sides (the D1 `cl /Zs` case NF483
documented), so no change there. No row restored.
