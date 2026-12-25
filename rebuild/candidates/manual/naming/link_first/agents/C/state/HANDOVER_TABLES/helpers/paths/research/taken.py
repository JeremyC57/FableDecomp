# items C claimed whose newest line, in the claims file of a given git ref, is a claim of another account (args: git refs)
import sys,subprocess,tempfile
R='/home/user/FableDecomp'; sys.path.insert(0,R+'/tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator')
import claims_of
C='rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'
def last(path):
    d={}
    for q in claims_of.lines([path]):
        for x in claims_of.ITEM.findall(q[2]): d[claims_of.norm(x)]=q
    return d
mine=set()
for q in claims_of.lines([R+'/'+C]):
    if q[1]=='C':
        for x in claims_of.ITEM.findall(q[2]): (mine.add if q[4].strip()=='claimed' else mine.discard)(claims_of.norm(x))
hit={}
for ref in sys.argv[1:]:
    t=tempfile.NamedTemporaryFile('w',suffix='.tsv',delete=False); t.write(subprocess.run(['git','-C',R,'show',ref+':'+C],capture_output=True,text=True,check=True).stdout); t.close()
    d=last(t.name)
    for k in mine:
        q=d.get(k)
        if q and q[1]!='C' and q[0]>='2026-12-23' and q[4].strip()=='claimed': hit[k]=q
for k in sorted(hit): print(k,hit[k][1],hit[k][5][:110])
