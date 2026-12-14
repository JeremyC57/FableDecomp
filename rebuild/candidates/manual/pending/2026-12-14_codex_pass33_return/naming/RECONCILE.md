# Reconciliation (2026-12-14)

- Census units: 1351. Applied in a group: 902. On a NOT_APPLIED line: 449.
- In both: 0 []. In neither: 0 []. Listed more than once: 3 ['respell/00c27550', 'respell/00c27890', 'respell/00c27af0'].

- Codex NEW_NAMES.tsv (375 lines): 216 not carried, 85 already at HEAD (repo spelling equals it), 74 carried by a group
- Codex DESCRIPTIVE.tsv (360 lines): 165 not carried, 154 carried by a group, 41 already at HEAD (repo spelling equals it); registry lines now in descriptive_names.tsv for the same (address, symbol): 162
- Codex LABELS.tsv (128 lines): 63 not carried, 60 already at HEAD (repo spelling equals it), 5 carried by a group
- Codex REGISTRY_REMOVE.tsv (20 lines): 12 registered guess still in descriptive_names.tsv, 8 registered guess gone from descriptive_names.tsv
- Codex REGISTRY_REPLACE.tsv (2 lines): 2 registered guess gone from descriptive_names.tsv

LABELS.tsv / NEW_NAMES.tsv lines "not carried" are mostly the 128 new rows of pass 33 themselves (not in-place respells: they land with their rows, not with the naming groups) and the units in NOT_APPLIED.
