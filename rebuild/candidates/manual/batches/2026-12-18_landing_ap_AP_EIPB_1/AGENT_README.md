# AP_EIPB_1: 5 CEngineInternalPrimitiveBase self rows move onto engine/CEngineInternalPrimitiveBase.h and take their PDB spellings, 5 rows, 5 tracker moves

Autoport (codex_review/autoport/autoport.py), unit class:CEngineInternalPrimitiveBase. Kit input `logs/AP_EIPB_1.tsv`; source edits `logs/edits.patch` (written by the tool);
proven and assembled by `respell_batch.py prep / build --headers`.

**Rows.** 0x00B3AA60 SetMeshEffect, 0x00B3AA70 GetMeshEffect, 0x00B3AA90 CollectStats, 0x00B8FDA0 SetChildPrimitive, 0x00B8FDB0 SetChildPrimitive.

**Headers.** No shared header changes.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: 5 CEngineInternalPrimitiveBase self rows move onto engine/CEngineInternalPrimitiveBase.h and take their PDB spellings, 5 tracker moves (autoport kit AP_EIPB_1)`
- Body: `Autoport, unit class:CEngineInternalPrimitiveBase. 0x00B3AA60 SetMeshEffect, 0x00B3AA70 GetMeshEffect, 0x00B3AA90 CollectStats, 0x00B8FDA0 SetChildPrimitive, 0x00B8FDB0 SetChildPrimitive define the members of engine/CEngineInternalPrimitiveBase.h with their PDB signatures (source edits written by the tool, proven by respell_batch). No shared header changes. Built at b1c3998c36: 5 moves expected (rtti_identified -> agree_pdb), 0 lines left.`
