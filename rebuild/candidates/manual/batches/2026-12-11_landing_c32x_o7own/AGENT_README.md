# C32X run o7own: owners of GetSubDef<CTavernGameShoveHaPennyDef> for the Codex row 0x007D00F0 (unit OWN:007d1260; lands with runs/o7)

Three landed rows are moved onto the shared header body in the pick-any form (ruling R-LNK2005-HEADER, C32W form). Each of them
defined `GetSubDef<CTavernGameShoveHaPennyDef>` as a strong explicit specialization (COMDAT selection 1, NODUPLICATES). Codex row
0x007D00F0 `CTCTavernGameShoveHaPenny::FrameUpdate` emits the header body as a selection 2 COMDAT, so the full-definer link gave LNK2005.
- **0x007D1260** `CDefClassBase::GetSubDef<CTavernGameShoveHaPennyDef>` (owner): shared headers (engine/CDefClassBase_GetSubDef.h,
  CTavernGameDef.h, CTavernGameShoveHaPennyDef.h, CDefinitionManager.h). An anonymous-namespace helper returns the member's address, so
  the object emits the one pick-any COMDAT (marked `// Fidelity: scaffolding, not retail`, the form of 0x008C7A70 / 0x008F0B20).
- **0x007CF7E0** `CTCTavernGameShoveHaPenny::NewRound`: the `template <>` block is gone. The body now comes from the shared header with
  FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE: the old specialization was `__declspec(noinline)`, and the header opt-in is that same body.
- **0x007CF9A0** `CTCTavernGameShoveHaPenny::ProcessInput`: the `template <>` block is gone. The body now comes from the plain shared
  header; the call stays out of line at inline score 174, as the row's note already said.

## Gates
| row | head strict / plain | new strict / plain | test |
|---|---|---|---|
| 0x007D1260 | HEADER_POLICY / MATCH | MATCH / MATCH | PASS (landed test unchanged) |
| 0x007CF7E0 | MATCH / MATCH | MATCH / MATCH | PASS (landed test unchanged) |
| 0x007CF9A0 | MATCH / MATCH | MATCH / MATCH | PASS (landed test unchanged) |

- Purity is genuine for every row. PDB sets: egor, fablewin. Leaf, self and manifest are unchanged (SELF_SYMBOLS / relabel header only).
- **pk (landing form):**
  - 0x007D1260: 13 NOADDR.
  - 0x007CF7E0: 1 EQ / 20 NOADDR.
  - 0x007CF9A0: 3 EQ / 33 NOADDR.
  - These are the same counts as at head. Gained-copy check: 0 holds for all three rows (evidence/GAINED.txt).
- **Full-definer link (evidence/LINK_o7.txt):**
  - The definers are the six retail callers of 0x007D1260 plus the owner. A source grep finds no other definer.
  - After this run, all seven copies are selection 2, 182 bytes, with sha1 fe3f298e37ef (relocation fields zeroed): 0 duplicates.
  - At HEAD, NewRound, ProcessInput and the owner were selection 1, so 0x007D00F0 gave one duplicate.
- Includers: no source or test at base includes any of the three row files (grep of rebuild/src and rebuild/tests).
- Tracker: no move (the TRACKER_SIM header only). Table, catalog, descriptive and debt files: header only.
- T3_PORT_QUEUE (case-insensitive grep): no line for 0x007D1260, 0x007CF7E0 or 0x007CF9A0.

## Landing order
o7own first, then o7, in one landing.
