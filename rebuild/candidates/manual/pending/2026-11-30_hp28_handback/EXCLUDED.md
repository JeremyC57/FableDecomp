# Excluded from the repo copy

- `work/` and `rv/` stay in the agent folder; files over 400 KB: 

# Coordinator corrections to the hand-back (applied in this copy and at landing)
- UNITS.tsv: 0x00655B33 joins unit 0x0064F659, and 0x00655B18 joins unit 0x0064D3DA (each ctor lands only with its list-base ctor).
- hp28_questinfo_unit/RESULTS.tsv: cut to its first section (the hand-back repeated the header with a shifted second section; the original is in the coordinator scratch).
- hp28_drawer_ctors_unit: the delete of `??0CIntelligentPointer_CThing@@QAE@PAVCThing@@@Z` -> 0x004A96F0 became a HAND rewitness to 0x005C3947 (old-spelling census, R522-6).
