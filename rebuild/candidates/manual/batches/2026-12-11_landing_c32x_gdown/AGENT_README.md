# C32X run gdown: unit OWN:005ed4a0, the strong definers of GetSubDef<CTavernGameDef> (lands before runs/o7)

Four landed CTCTavernGame rows are moved onto the shared header body in the pick-any form (ruling R-LNK2005-HEADER, C32W form). Each
defined `GetSubDef<CTavernGameDef>` (0x005ED4A0) as a same-TU strong `template <>` specialization (COMDAT selection 1). The landed
0x007D2FF0 and Codex row 0x007D00F0 emit the header body as selection 2, so the full-definer link gave LNK2005 on the Codex row.

Rows:
- 0x005EA650 OnInitialActivate
- 0x005EB590 GivePrize
- 0x005EB9E0 FrameUpdate
- 0x005EC270 ProcessInput

Each `template <>` block is replaced, at the same point of the TU, by `#include "engine/CDefClassBase_GetSubDef.h"`: the same statements,
still visible, still called out of line. The comments that described the old copy are updated. The owner 0x005ED4A0 already has the
pick-any form (NF170).

## Gates
- All four rows: RELOCATION_MATCH strict and plain, head and new.
- Landed tests unchanged, PASS. Purity is genuine. PDB sets: egor, fablewin.
- **pk (landing form):**
  - 0x005EA650: 8 EQ / 4 NEQ / 20 NOADDR.
  - 0x005EB590: 15 EQ / 2 NEQ / 67 NOADDR.
  - 0x005EB9E0: 8 EQ / 1 NEQ / 42 NOADDR.
  - 0x005EC270: 4 EQ / 22 NOADDR.
  - Every line is identical to head (same kind, address and symbol); the NEQ lines are pre-existing.
  - Gained-copy check: 0 holds for every row (evidence/GAINED.txt).
- **Full-definer link (evidence/LINK_gdown.txt):**
  - The definers are the 16 landed retail callers of 0x005ED4A0 (xrefs: 18 call sites) plus the owner, compiled at HEAD.
  - Every GetSubDef<CTavernGameDef> copy is now selection 2, 182 bytes, with sha1 fe3f298e37ef (relocation fields zeroed).
  - With runs/gdef, deflink over all symbols of the 19 objects: 0 duplicates.
- Includers: no source or test includes any of the four row files.
- Leaf, self, manifest and tracker: unchanged. Table, catalog, descriptive and debt files: header only.
- T3_PORT_QUEUE (case-insensitive): no line.

## Findings, not fixed here
- **0x005EA000 CTCTavernGame::GetDef:** the landed row is a strong selection 1 definition, while 8 includers emit the header's inline
  GetDef as selection 2 (11 bytes, identical). That is a pre-existing LNK2005 that does not involve 0x007D00F0. It is a one-row header
  port, done in runs/gdef.
- **0x005EA3C0 CTCTavernGame::GetBanter:** emits an 11-byte GetSubDef<CTavernGameDef> (a same-TU stand-in body over local models,
  selection 2, different sha1). No LNK2005, but a pick-any link may choose that wrong body. This needs a shared-header port of the row
  (queued as STANDIN:005ea3c0).

## Landing order
gdown, then o7. gdef can land with gdown or on its own.
