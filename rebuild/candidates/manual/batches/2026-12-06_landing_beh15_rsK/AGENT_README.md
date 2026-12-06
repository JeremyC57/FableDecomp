# runs/rsK (agent BEH15): the CClass ctor 0x00A372D0 ported onto engine/CClass.h `_CTOR` (PRIORITY beh14)
- 0x00A372D0 ??0CClass@@QAE@AAVCClassFactory@@K_N@Z (Ego_r 0x00B76B50 + FableWin; was the made-up ??0CClass_Calls@@QAE@PAUCClassFactory_Calls@@K_N@Z):
  port (R522-7): the row-local CClass_Calls / CClassFactory_Calls stand-ins are gone. engine/CClass.h FABLE_RETAIL_CCLASS_CTOR (BEH14's staged
  opt-in, with CClass.h's 7 static asserts pinned) + engine/CClassFactory.h new add-only FABLE_RETAIL_CCLASSFACTORY_REGISTERALLOCATEDCLASS
  (`friend class CClass;` + protected ?RegisterAllocatedClass@CClassFactory@@IAEXAAVCClass@@J_N@Z, Ego_r + FableWin, retail 0x00A371F0 landed).
  New test links the row object. Strict headers + strict leaf: RELOCATION_MATCH PASS (logs/vland_new_strict.log).
- TABLE_CHANGES.tsv: replace ??_7CClass_Calls@@6B@ -> ??_7CClass@@6B@ (target 0x0129CF60, witness 0x00A372D0). The witness 0x00A47110 line
  (??0CClass@@QAE@AAVCClassFactory@@K_N@Z -> 00a372d0) stays: it now equals the self.
- Gates: xcheck: ??0CBaseObject@@IAE@XZ (0x0099A380) and RegisterAllocatedClass (0x00A371F0) bound, PDB-spelled, landed DEF; ??_7CClass@@6B@ is the
  table replace above. pk_all: EQ 0 / NEQ 0 / NOADDR 1. vtgate2 (fixed): ??_7CClass@@6B@ 3 slots OK, slot 0 ??_ECClass bytes EQ (30) to 0x00A379E0.
  hdrcheck2 (logs/hdrcheck2.txt): CClass.h, CClassFactory.h CHANGED, default=same and every macro =same. Includer proof (tools/incproof.sh: revinc.py
  transitive includers of both headers, clang -E -P with / without HEADERS/): 5,117 SAME / 0 DIFF ($A/proofs/rsK_includers_pp.txt.gz, kept out of the run dir: binary).
- Tracker (trksim): 0x00A372D0 split_fixable -> agree_pdb, 0x0129CF60 agree_std -> agree_pdb (EXPECTED_MOVES.tsv).
- Callers: 0x00A47120 (witness 0x00A47110, already binds the PDB spelling) and 0x004C9045 (the CThing ctor 0x004C9030, rsC: it binds the PDB
  spelling once rsC lands). No landed row or test includes this row file.
- Independent of the slot runs; rsC (the CThing ctor) builds on it (CClass.h _CTOR lands here).
