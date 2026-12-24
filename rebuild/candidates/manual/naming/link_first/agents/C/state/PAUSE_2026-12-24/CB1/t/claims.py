# claims.py ADDR|HEADER... : newest claim holder of each item (all refs)
import sys,re,subprocess,tempfile
sys.path.insert(0,'/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator')
import claims_of
C='rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'; paths=['/home/user/FableDecomp/'+C]
for ref in ('origin/FullDecomp','origin/FullDecomp-B','origin/FullDecomp-C'):
    t=tempfile.NamedTemporaryFile('w',suffix='.tsv',delete=False); t.write(subprocess.run(['git','-C','/home/user/FableDecomp','show',ref+':'+C],capture_output=True,text=True).stdout); t.close(); paths.append(t.name)
last={}
for q in claims_of.lines(paths):
    for x in claims_of.ITEM.findall(q[2]):
        k=claims_of.norm(x)
        if k not in last or q[0]>=last[k][0]: last[k]=q
for x in sys.argv[1:]:
    q=last.get(claims_of.norm(x)); print(x, (q[1],q[4].strip(),q[0],q[5][:90]) if q else 'free')
