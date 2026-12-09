# Landing nfb27_u2a (2026-12-09, account A, agent NFB27)

SalSw unit U2, the software-voice constructors, 18 rows: 0x00C5B1A0 0x012162F0 0x012162F8 0x00C6B9A0 0x00C5D0A0 0x00C5D0C0 0x00C3F760
0x01215220 0x00C3F600 0x00C3F640 0x00C3F970 0x01215260 0x00C555E0 0x012161F0 0x012161F8 0x00C6BFF0 0x00C3EBB0 0x01215120.

- Respells: `??0CSalSwBaseVoice` (0x00C5B1A0), `??0CSalSwFilter` (0x00C6B9A0), `??0CSalSwBuffer` (0x00C5D0A0, + `??_G` 0x00C5D0C0),
  `??0CSalSw2DVoice` (0x00C3F760), `??0CSalSwVoice` (0x00C3F600, + `??_G` 0x00C3F640), `??0CSalSw3DVoice` (0x00C555E0),
  `??0CSalIIRFilter` (0x00C6BFF0). Funclets follow their parents. 0x00C3F970 / 0x00C3EBB0 keep their selves (calls-only ports).
- One run instead of three: 0x00C5B1A0 has three callers and its old spelling was bound through one of them, so one name per address pulls them all in.
- Headers: add-only opt-ins on engine/CSalSwBaseVoice.h, CSalSwFilter.h, CSalSw2DVoice.h (PPID.txt). Table: 15 deletes, 9 adds.
  Catalog: /EHsc on the thin rows 0x00C3F600 / 0x00C3F640. Descriptive: 18 lines (the u1 lines of 0x012B5C60 / 0x012B8AE0 reworded).
- T3: nf370 0x00C3F600 and nf334 0x00C3F760 are resolved and removed (R-NFB25-4).
- 0x012B8AE0 and 0x012B5C60 lose their stand-in second names (D-NFB26-3 closed). 0x00C3F600 and 0x01215220 leave agree_pdb: they were
  counted there on propagated labels.

Left open: `??_7CSalSw2DVoice@@6B@` 0x012B5D70 slots 0 (0x00C3F6B0), 25 (0x00C5CDC0) and 26 (0x00C5CA00, not a landed row); slot 24 of the 3D
table (0x00C54F30, F-NFB26-2). B's rows 0x00C724F0 / 0x00C5B7C0 were not regraded (no header they include changed; PPID.txt).
Inferred: the EH frames of the three voice constructors come from the fork's build flags (basis slot-position, R-NFB26-1); why 0x00C3F600 has no retail reference.

## Landing notes (coordinator)
pk stage: 23 findings, all read and waived, the same four kinds as nfb26_u1 (GATES.txt keeps the FAIL line):
- 8 x `__ehhandler$??0...` (static, 10 bytes): present in HEAD's objects under the old function names (`??0CSoftwareVoice`, `??0CAIStateGroupBase`,
  `??0CLandscapeBackgroundTreeNode_00c555e0`); a rename.
- 8 x NOREAD / ADDR_CONFLICT(EQ) on funclet rows (`??1CSalSwBuffer`, `??3CCodaObjectBase`): EQ at the real address, funclet artefact.
- 4 x `??0CSalSw2DVoice` EQ_AMBIG on the thin rows: EQ at its own address 0x00C3F760; the other target is its funclet row 0x01215220 (NF532-4 identity waiver).
- 3 x `??_GCSalSw3DVoice` (30 bytes) against 0x00C3F0B0: that address is `??_E`; the scalar copy is the one the linker's alias replaces.
The witness stage was run alone afterwards: control 10 of 10, no derived line.
