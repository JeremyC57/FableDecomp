# libproof.py <out.tsv> <addr>... : verify_and_land.library_proof for toolchain_library rows (lib_verify.py against FABLE_EXE)
import sys, os, re
ROOT = os.environ['FABLE_ROOT']; sys.path.insert(0, ROOT + '/tools/decomp_pipeline'); sys.dont_write_bytecode = True
os.environ['LANDVERIFY_WORK'] = os.environ['S'] + '/census/work/lib'
import verify_and_land as V
os.chdir(ROOT)
ps = open("rebuild/build_candidates.ps1", encoding="utf-8-sig").read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if "Address" in kv: ent[kv["Address"].lower()] = kv
out = open(sys.argv[1], 'w')
for a in sys.argv[2:]:
    src = V.vc71(open("rebuild/src/compiled/" + ent[a]["Source"], encoding="utf-8").read())
    st, why = V.library_proof(a, src)
    out.write(f'{a}\t{st}\t{why.replace(chr(9)," ").replace(chr(10)," ")[:300]}\n'); out.flush()
