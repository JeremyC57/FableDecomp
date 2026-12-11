# C32X run d6a: Codex row 0x0090EBE0 regated (unit REGATE:D6, 1 of 6)

New row: `CMessageEventManager::FindMostRecentMessage<CFilter_Bind3<IsOfType, ThingSearchFilter<In2DRange>, ThingSearchFilter<IsValidGossipee>>>`,
leaf `??$FindMostRecentMessage@V?$CFilter_Bind3@...@@CMessageEventManager@@QBEPBVCMessageEvent@@ABV?$CFilter_Bind3@...@@@Z`
(Ego_r + FableWin). The source is Codex pass 32's, unchanged.

## What was wrong
- The coordinator's gate was NOT_PORTABLE: Codex's **test** spelt `__forceinline` bare (with a `#define __forceinline inline` fallback).
- **Test port (ovr/0090ebe0_test.cpp):**
  - `#include "fable_compiler.h"` and `FABLE_FORCEINLINE` replace the bare spelling and its fallback define.
  - `#define FABLE_TEST_LINK_SUBJECT` selects Codex's own linked mode, which declares the member template without a body. So the call
    resolves to the row object's instantiation. Without it, the test instantiated its own copy of the body (hostmodel `header-instance`).
    Now hostmodel reads `links-row`.
  - The scenarios are Codex's, unchanged: six list nodes (wrong type, absent originator, missing mask, failed range, first accepted, a later
    unvisited entry) plus the empty list.

## Gates
- RELOCATION_MATCH strict and plain; test PASS (links-row). No warnings.
- Purity genuine/genuine. No banned text.
- PDB sets: egor, fablewin.
- **pk:** 4 EQ / 15 NOADDR. No NEQ.
  - **Gained-copy check** (land_check R524-1 / NF532-4; for a new row, every copy counts as gained): 0 holds (evidence/GAINED.txt).
  - The 15 NOADDR copies are pick-any inline helpers, all reach n / leafref n.
- **Link:** 6 definer objects, 0 duplicates.
- objcheck9: 0 bad.
- **Tracker:** 0 moves. The target is already agree_pdb through the table at the base; landing adds the row.
- **Name:** the manifest label was `FindMessage` (_global), which raised STANDIN_LEAF.
  - The payload now carries module CMessageEventManager and name `FindMostRecentMessage<...>` (qnames.tsv), in the style of the sibling
    instantiations 0x0090E090 / 0x0090E2E0 / 0x0090E4A0.
  - MANIFEST_RELABEL.tsv (generated) carries the relabel, and the regrade has no warning.
- **Callers (evidence/CALLERS_d6a.txt):** the one retail caller, 0x0090E5D0 CAIStateGroupBanditGossip::Update (call at 0x0090E6BF), is
  landed. Its HEAD object emits the same instantiation as a pick-any copy: 208 bytes, the same sha1 as the row's, both selection 2.
  deflink finds 0 duplicates.
- T3_PORT_QUEUE: no line (case-insensitive grep).

## Landing order
Independent. Base a851b52337.
