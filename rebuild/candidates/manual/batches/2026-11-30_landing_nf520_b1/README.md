# NF520 landing, B1: five same_scope PDB-name vftable-slot respells on row-local models (R520-2)

The landing's common checks are in `../2026-11-30_landing_nf520_a1/README.md`.

- **The source:** HP25's SLOT_NAME_FIXES.tsv, kind same_scope: the slot's PDB name is the same member of the same class as the target's
  made-up self. NF520 triaged all 69. The other 63 are in its SLOT_QUEUE.tsv: port_onto_header 17, header_lane 5, held 4, unclassified
  29, not_respell 8.
- **The rows:** 0x0045E2E9 COpinionDeedMaskDef::Transfer, 0x00464B8A CSimVoicesDef::Transfer, 0x0047989B and 0x004E6248 (Transfer),
  and 0x0071A4E0 CActionTalkToThing.
  - Each self moves to the PDB spelling: virtual, with a reference parameter (R489-3) or `const` added.
  - All names are in Ego_r and FableWin.
- **The shape (R520-2):** no engine header exists for these classes. Each row-local model takes `virtual`:
  - the pad is shrunk by 4 so the body's offsets stay (i);
  - the empty COpinionDeedMaskDef takes the vfptr (R488-1);
  - CActionTalkToThing's unreferenced `int dummy` gives way to it (iii, R488-2).

  The layout evidence shows sizeof unchanged, apart from the empty class (1 -> 4), and the leaves are raw-equal. Each class has a DEBT
  line.
- **Held: 0x00477288** (CEngineLocalDetailGeneratorDef::Copy). It would put the vfptr in a row-local CDefClassBase model although
  engine/CDefClassBase.h exists, and no reason was given why the header cannot serve (R520-2 ii). It is a HOLDS line.
- **NF520's gates:**
  - vland HEAD = new; objgate ALL_EQ under the self renames; `.drectve` equal; name_gate no worse.
  - No `??_7` / `??_G` / `??_E` emitted. Strict unchanged HEAD v new.
  - Definer link (NF520's six-row run, including the held 0x00477288): the six PDB slot names go from unresolved to resolved, with 0
    duplicates.
- **Table:**
  - HAND_TABLE_CHANGES.tsv: the five slot lines, each witnessed by its vftable emitter. They were confirmed with the slot reader by
    NF520, and REPRODUCED_SLOT in the coordinator's control.
  - R495_2_REWITNESS.tsv: the three R520-3 `Xfer_` lines.
