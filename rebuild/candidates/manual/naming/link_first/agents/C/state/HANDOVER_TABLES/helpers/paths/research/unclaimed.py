# unclaimed.py FILE...: addresses in the files that C does not hold by exact item (claims_of), judged on this repo's claims file; and who else holds them
import sys,re,subprocess
R='/tmp/claude-0/s/912842151751/scratchpad/wt_coord'; sys.path.insert(0,R+'/tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator')
import claims_of
rows=sorted({m.lower() for f in sys.argv[1:] for m in re.findall(r'\b0[01][0-9a-fA-F]{6}\b',open(f).read())}); d={}
for q in claims_of.lines([R+'/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv']):
    for x in claims_of.ITEM.findall(q[2]): d.setdefault(claims_of.norm(x),{})[q[1]]=q[4].strip()
no=[r for r in rows if d.get(r,{}).get('C')!='claimed']; print(len(rows),'rows,',len(no),'not held by C')
for r in no: print(r,d.get(r,{}))
