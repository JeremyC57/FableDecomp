# claim.py NOTE ROWS: appends a claim line of C if no row is held by A or B at either remote branch; prints rows C already holds
import sys,subprocess,tempfile
R='/tmp/claude-0/s/912842151751/scratchpad/wt_coord'; sys.path.insert(0,R+'/tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator')
import claims_of
C='rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'; note,rows=sys.argv[1],[x.strip() for x in sys.argv[2].split(',')]
assert len(set(rows))==len(rows),'duplicate rows'
P=[R+'/'+C]
for ref in ('origin/FullDecomp','origin/FullDecomp-B'):
    t=tempfile.NamedTemporaryFile('w',suffix='.tsv',delete=False); t.write(subprocess.run(['git','-C',R,'show',ref+':'+C],capture_output=True,text=True,check=True).stdout); t.close(); P.append(t.name)
held={};ours=set(); OWN={P[1]:'A',P[2]:'B'}   # an account's claims and releases are judged on its own branch, where it writes them first
for p in P:
    d={}
    for q in claims_of.lines([p]):
        for x in claims_of.ITEM.findall(q[2]): d.setdefault(claims_of.norm(x),{})[q[1]]=q
    for r in rows:
        for a,q in d.get(r,{}).items():
            if q[4].strip()=='claimed':
                if a=='C': ours.add(r)
                elif OWN.get(p) in (a,None) and p in OWN: held[r]=(a,q[0],q[5][:90])
for r,h in held.items(): print('HELD',r,h)
free=[r for r in rows if r not in held]
print('already C:',sorted(ours)); print('claimed now',len(free),'of',len(rows))
if free: open(R+'/'+C,'a').write('2026-12-24\tC\t%s\tnaming\tclaimed\t%s\n'%(','.join(free),note))
