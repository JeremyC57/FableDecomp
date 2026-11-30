#!/usr/bin/env python3
"""purity511.py <batch> [overlay include dir]: crawl/purity.py classify() of every batch row, HEAD text (orig/rows, repo includes) v new
text (rows/, FABLE_HDR_OVERLAY-style include dirs: the overlay first, then rebuild/include). Prints address, HEAD grade, new grade."""
import sys, os
from pathlib import Path
sys.dont_write_bytecode = True
sys.path.insert(0, "/home/user/FableDecomp/tools/decomp_pipeline/crawl"); import purity as P
W = Path(__file__).resolve().parent.parent; b = sys.argv[1]; ov = sys.argv[2] if len(sys.argv) > 2 else ""
B = W / "batches" / b; inc = Path("/home/user/FableDecomp/rebuild/include")
for a in (B / "rows.txt").read_text().split() + [x.stem for x in (B / "rows").glob("*.cpp") if x.stem not in (B / "rows.txt").read_text().split()]:
    h = P.classify((B / "orig/rows" / (a + ".cpp")).read_text(encoding="utf-8"), [inc])
    n = P.classify((B / "rows" / (a + ".cpp")).read_text(encoding="utf-8"), ([Path(ov)] if ov else []) + [inc])
    print(a, h, n, "SAME" if h == n else "CHANGED")
