# runs/rl (DEF47): relabel of the manifest placeholders 0x005CE0E6 / 0x005D1F0C (scope 3)

Two rows, **sources and tests unchanged** (rows/ = orig/), graded so the relabel lands in a run whose rows are graded. Independent.

- relabel.tsv: 0x005CE0E6 `CTCInventoryStats::vfunc_86` -> `ConstructPersonalityList`; 0x005D1F0C `vfunc_89` -> `ConstructPersonalityListPC`
  (module CTCInventoryStats). Both landed leaves already are the Ego_r + FableWin spellings
  `?ConstructPersonalityList(PC)@CTCInventoryStats@@UAEPAVCComponent@NUISystem@@PAV23@@Z`, which the table binds (witness 005cd2fe, landing def46).
- SELF_SYMBOLS adds the two self lines (none at HEAD), equal to the leaves.
- Grades: RELOCATION_MATCH PASS non-strict and strict, at HEAD and in the run (identical: same sources). pk_all: 11 NEQ per object, the same lines
  as HEAD (no new NEQ). relsym 0 problems.
- Tracker: no move. Witness (all six runs): reproduced. No T3 line names either row.
