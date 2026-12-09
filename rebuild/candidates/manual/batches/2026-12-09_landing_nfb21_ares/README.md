# Landing nfb21_ares (2026-12-09): the CAudioResources respells, sub-run 1 of the libpk sndown unit (R-NFB20-2 (b))

Agent NFB21 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB21.md`), coordinator account A. Agent README: AGENT_README.md.

- Respells (3 descriptive lines, `style`):
  - 0x00C1C230 `??1CTripleResource_00c1c230@@QAE@XZ` -> `??1CAudioResources@@QAE@XZ`;
  - 0x00C135B0 -> `??_GCAudioResources@@QAEPAXI@Z` (pick-any, symeq EQ);
  - 0x00C1BED0 `?Add@CTarget_00c10b30@@QAEXPAX@Z` -> `?SetHeadroomBits@CAudioResources@@QAEXI@Z` (F-NFB20-1).
- Binder ports: 0x00C10B30 and 0x00C13470. Four funclets are regraded unchanged.
- Header: libpk/CAudioResources.h gets the add-only opt-ins FABLE_RETAIL_CAUDIORESOURCES_DTOR and
  FABLE_RETAIL_CAUDIORESOURCES_SETHEADROOMBITS. ppid (coordinator): 9 files, differ_raw 0.
- Table:
  - 3 deletes: the made-up `??_7CTripleResource_00c1c230`, `??1CTripleResource_00c1c230` and `?Add@CTarget_00c10b30` lines;
  - 2 adds: `??1CAudioResources@@QAE@XZ 00c1c230 00c13470` and `?SetHeadroomBits@CAudioResources@@QAEXI@Z 00c1bed0 00c10b30`.
- Gates:
  - pre PASS; lander 9 landed, 0 held; multi-target 21 -> 21;
  - tracker exactly the 4 expected moves: 3 standin -> agree_descriptive, and 012b3290 split_unknown -> agree_std;
  - pk --leaf OK, 0 NEQ; re-witness 10 of 10; post PASS.
- Strict: 0x00C1C230 / 0x00C1BED0 go from LEAF_MISMATCH to RELOCATION_MATCH. 0x00C13470 stays HEADER_POLICY, as at HEAD, until the stacked
  run sndown.
