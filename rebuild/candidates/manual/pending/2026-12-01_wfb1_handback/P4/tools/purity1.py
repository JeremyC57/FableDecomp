"""purity1.py <label> <file...>: crawl/purity.py grade of each source: classify() and baked_data_addresses(); a non-empty baked list on a
genuine-kind source is the `baked_address` grade (purity.py comment block at baked_data_addresses; tools/landed_metrics.py)."""
import sys, os
os.environ.setdefault("PYTHONDONTWRITEBYTECODE", "1"); sys.dont_write_bytecode = True
sys.path.insert(0, "/home/user/FableDecomp/tools/decomp_pipeline/crawl")
import purity
lab = sys.argv[1]
for f in sys.argv[2:]:
    t = open(f, encoding="utf-8", errors="ignore").read()
    k = purity.classify(t); b = purity.baked_data_addresses(t); s = purity.baked_string_addresses(t)
    g = "baked_address" if (b and purity.is_genuine_kind(k)) else ("baked_string" if s and purity.is_genuine_kind(k) else k)
    print(lab, os.path.basename(f), "classify=" + k, "baked=" + ",".join("0x%08X" % v for v in b), "grade=" + g, sep="\t")
