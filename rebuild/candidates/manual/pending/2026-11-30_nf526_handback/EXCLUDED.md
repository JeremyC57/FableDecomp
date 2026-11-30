# Excluded from the repo copy

- `work/`, `rv/`, `hp18tools/`, `hptools/`, `HEADERS_probe/`, `held_rows/`, `rows_i3*`, `rows_p1`, `tracker_ev/` stay in the agent folder.
- Eight link-test DLLs (`batches/A1|A3/evidence/link/{unit,control}_{0,1}.dll`) are kept in scratch.

# Coordinator corrections
- A1 was landed as A1 (0x00477943, 0x00478512) plus A1b (the three rows whose tests moved from `rows/` to `tests/`).
- The catalog relabels use the PDB spelling `` `scalar deleting destructor `` (space, not underscore).
