# runs/uDT (agent BEH37, 2026-12-07): the Detach / ClearAttachments access unit -- READY (one T3 skip asked: nf308 on 0x006E0BE0, BEH32 ruling 1 form)

Stands on HEAD alone. One unit: 0x006E0AF0's self and every retail caller move to the PDB's protected spelling together; 0x006E0DE0's stand-in self becomes Detach.
Caller completeness (retail rel32 scan, tools/callsites.py): 0x006E0AF0 has exactly 4 sites (0x006E0BE9, 0x006E0DB3, 0x006E0DE0 `jmp`, 0x006E13F8); 0x006E0DE0 has 2
(0x008B8F92, 0x008C52FD = the landed 0x008C52C0, which already emits Detach).

| address | change | grade |
|---|---|---|
| 0x006E0DE0 | port + respell `_Forward` (extern "C" stand-in) -> `?Detach@CTCDParticleEmitter@@QAEXXZ` (Ego_r 0x005354A0 + FableWin 0x01D682A0, after AttachToCamera = retail 0x006E0DB0 in both) on CTCDParticleEmitter.h FULL (Detach public, ClearAttachments protected: no header edit); relabel.tsv; new test (registered PassPattern `PASS_006e0de0` kept) | RELOCATION_MATCH PASS strict headers + strict leaf |
| 0x006E0AF0 | self `QAE` -> `?ClearAttachments@CTCDParticleEmitter@@IAEXXZ` (Ego_r 0x005351A0 + FableWin): row-local declaration under `protected:` | RELOCATION_MATCH PASS non-strict = HEAD |
| 0x006E0BE0 / 0x006E0DB0 / 0x006E13E0 | in-place callee rebind (`protected: void ClearAttachments(); public:`); 0x006E13E0 also gets its `// Leaf:` line | RELOCATION_MATCH PASS non-strict = HEAD |
| 0x008B8F30 | in-place callee rename: row-local stand-in `ClearAttachments_006e0de0` -> `Detach` (uOB's replace left this second emitter's symbol unbound) | RELOCATION_MATCH PASS non-strict = HEAD |

TABLE_CHANGES: replace the QAE ClearAttachments line by IAE (target 0x006E0AF0, witness 0x006E0DB0, a run row). Detach is already bound (witness 0x008C52C0).
EXPECTED_MOVES (trksim2 after TABLE_CHANGES + relabel): 0x006E0AF0 agree_unverified -> agree_pdb; 0x006E0DE0 split_fixable -> agree_pdb.
Checks: pk NEQ only on 0x006E0BE0 (GetSubDef<CEntitySoundDef> leaf=y; SetAlwaysUpdate) and 0x006E13E0 (CRightHandedSet ctor), the same NEQ set as HEAD's objects of those rows
(logs/PK_head_inplace.tsv: HEAD sources graded and pk'd here); no gained NEQ. vtgate2 GATE2 OK 6/6. Relocation symbols (logs/relocs.txt): the run's `??` are the IAE spelling (bound by the
replace), Detach (bound) and HEAD-unchanged lines of the in-place rows. Grade WARNs: SHARED_HEADER_AVAILABLE on the in-place rows only (as HEAD); no RELOC_IDENTITY.
land_check pre (no-claim) PASS with `T3PORT="006e0be0:nf308"`: nf308 holds 0x006E0BE0's self until its binder 0x008F7BD0 is ported; this run changes only 0x006E0BE0's
ClearAttachments call relocation, not its self (the BEH32 ruling 1 case): RULINGS_NEEDED.
