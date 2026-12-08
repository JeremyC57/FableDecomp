# witness.py <run> <lvwdir> <after reloc_bindings.tsv>: every post-landing table line witnessed by a run row must be a symbol (defined or
# referenced) of the row's new object; prints LOST lines and a summary.
import sys,os,subprocess,glob
run,lvw,rb=sys.argv[1:4]
rows=[l.strip() for l in open(run+"/rows.txt") if l.strip()]
syms={}
for a in rows:
    o=[p for p in glob.glob(f"{lvw}/**/{a}.obj",recursive=True)][0]
    syms[a]=set(l.split()[-1] for l in subprocess.run(["llvm-nm",o],capture_output=True,text=True).stdout.splitlines() if l.strip())
n=0;bad=0
for l in open(rb):
    q=l.rstrip("\n").split("\t")
    if len(q)>2 and q[2] in syms:
        n+=1
        if q[0] not in syms[q[2]]: bad+=1; print("LOST",q[0][:120],q[1],q[2])
print(f"witness: {n} lines witnessed by run rows, {bad} not a symbol of the new object")
