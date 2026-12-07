# BEH51 run uCS: the other 62 combat-sequence factories (BEH50 uFC form) + their binder 0x008B0D10 (63 rows)

Every factory registered by CCombatManager::RegisterCombatSequences 0x008B0D10 except uFC's WillForcePushLongRange is respelt from its made-up free
`?Alloc_CCombatSequence_<X>@@YI...` self (binder spelling `?CreateSeq<X>@@YIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z`, in no PDB set) to the
PDB static `?Create@<class>@@SIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z` (Ego_r + FableWin for all 62), on its shared engine/<class>.h
(`_VIRTUAL_MODEL` + `_INLINE_CTOR` + a new declaration-only `_CREATE`). 22 of the made-up names were not the class: the class is read from the vftable each
factory stores (retail bytes, data_vas RTTI) and both PDBs name its Create (e.g. CreateSeqBanditAttackShort = CCombatSequence_BanditAttackNear,
CreateSeqWhisperAttackCombo_8b6050 = CCombatSequenceWhisperAttackBigCombo, CreateSeqTwoStrike = CCombatSequence2StrikeCombo). CCombatSequence_WillPhysicalShieldNonMelee.h
also gains `_INLINE_CTOR` (FableWin ??0...@@QAE@AAVCThingCreatureBase@@0@Z, one PDB) and its plain asserts are pinned at their old lines.
The binder drops the 62 made-up declarations and names `<class>::Create` (the 62 headers with `_VIRTUAL_MODEL` + `_CREATE`). 0x008B0D10 now has no made-up factory.

Table: 62 replace lines (CreateSeq<X> -> the PDB static, target the factory, witness 0x008B0D10). relabel.tsv: each factory -> <class> / Create.
EXPECTED_MOVES: 62 x split_unknown -> agree_pdb (trksim2; multi-target 22 before / 22 after, none new).

## Gates
- Grade (logs/vland_s1.log): 63 / 63 RELOCATION_MATCH + test PASS, strict headers + strict leaf.
- pk_all: NEQ=0 on all 63 objects; the gained copies are each class's `??_G` (EQ its landed row); no EQ_AMBIG (evidence/pk_post_lines.tsv).
- vtgate2: GATE2 OK (each factory emits its class's vftable; no BAD slot).
- hdrcheck2: 62 CHANGED headers, default and every macro `=same` (375 lines; the new `_CREATE` / `_INLINE_CTOR` sit inside `_VIRTUAL_MODEL`).
  Includer proof 304 / 304 SAME.
- Relocation symbols (logs/relocs.txt): ??2, the base ctor 0x008B0AB0, the ??_7 vftables (data), the binder's literals and RegisterCombatSequence /
  StatRegisterClass / CCharString ctor (bound); the 62 Create symbols are bound by this run's table lines.
- Callers (evidence/callers_scan.tsv): no E8/E9 site; every imm32 pointer to a factory is a push in the binder (4 dword coincidences listed).
- land_check pre: stock stops at `holds: no claim line starts with 'BEH51'`; the no-claim copy (T3PORT unset) PASS.
