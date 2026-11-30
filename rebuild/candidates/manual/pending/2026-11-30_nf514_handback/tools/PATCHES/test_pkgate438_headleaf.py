#!/usr/bin/env python3
"""test_pkgate438_headleaf.py <pkgate438.py> <fixture batch dir> <HEAD obj> <addr> (NF507, item 6): the R506-4 regression test for
pkgate438's HEAD-side leaf. A self-respell batch's rows/<a>.cpp carries the NEW `// Leaf:`; the HEAD object defines only the OLD self.
The HEAD side must grade the OLD self (mapped back through selfren.tsv), never fall back to the object's largest function.
Fixture (NF506 V3, 0x00728470): HEAD object defines ?OnCreate@CTCRandomAppearanceMorph@@QAEXXZ; the batch Leaf is the UAE spelling.
PASS when leaf() on the HEAD object returns the selfren old spelling. The nf491 toolkit copy FAILS (it returns ?GetInterface@CThing...)."""
import sys, os, types
pk, B, obj, a = sys.argv[1:5]
sys.path.insert(0, os.path.dirname(os.path.abspath(pk)))
src = open(pk).read().split("\nout = []")[0]
# run the module head with a fixture batch: W/batches/<b> must resolve, so point the module at the fixture by rewriting B and tag
b = os.path.basename(B.rstrip("/"))
g = {"__file__": pk, "__name__": "pk_test"}
sys.argv = [pk, b, "T"]
src = src.replace("B = W + '/batches/' + b", "B = %r" % B).replace("rows = [a for a in", "rows = [] and [a for a in")
src = src.replace("E = B + '/evidence/pk'; os.makedirs(E, exist_ok=True)", "E = None")
exec(compile(src, pk, "exec"), g)
want = [l.split("\t")[1] for l in open(B + "/selfren.tsv").read().splitlines() if l.startswith(a + "\t")][0]
got = g["leaf"](obj, a)
print("HEAD leaf:", got, "| want:", want)
print("PASS" if got == want else "FAIL")
sys.exit(0 if got == want else 1)
