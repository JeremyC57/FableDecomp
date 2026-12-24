"""claims.py ITEM... : newest claim lines per account of each item (local file + origin/FullDecomp + origin/FullDecomp-B)"""
import sys,subprocess,tempfile
R='/home/user/FableDecomp'; sys.path.insert(0,R+'/tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator')
import claims_of
C='rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'; paths=[R+'/'+C]
for ref in ('origin/FullDecomp','origin/FullDecomp-B','origin/FullDecomp-C'):
    t=tempfile.NamedTemporaryFile('w',suffix='.tsv',delete=False); t.write(subprocess.run(['git','-C',R,'show',ref+':'+C],capture_output=True,text=True).stdout); t.close(); paths.append(t.name)
want={claims_of.norm(x) for x in sys.argv[1:]}; st={}
for q in claims_of.lines(paths):
    for x in claims_of.ITEM.findall(q[2]):
        k=claims_of.norm(x)
        if k in want: st.setdefault(k,{})[q[1]]=(q[0],q[4].strip(),q[5][:80])
import collections; free=[];mine=[];oth=[]
for k in sorted(want):
    s=st.get(k,{}); c=s.get('C'); o={a:v for a,v in s.items() if a!='C' and v[1]=='claimed' and v[0]>='2026-12-20'}
    if o: oth.append((k,o,c))
    elif c and c[1]=='claimed': mine.append(k)
    else: free.append(k)
print('C holds',len(mine)); print('no claim',len(free),','.join(free)); 
for x in oth: print('OTHER',*x)
