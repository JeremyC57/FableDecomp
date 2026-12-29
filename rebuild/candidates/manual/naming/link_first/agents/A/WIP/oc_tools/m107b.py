import re,glob,sys,collections
S,M=sys.argv[1:3]
src=open('tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py').read()
rows=[l.rstrip('\r\n').split('\t') for l in open(M)][1:]
out=[l.rstrip('\n') for l in open(S+'/oc/m107.out',encoding='latin1')]
pub=set(l.strip().split()[-1] for l in open(S+'/oc/pub.txt',encoding='latin1') if l.strip())
assert len(out)==len(rows)
good=[];odd=[]
for r,o in zip(rows,out):
    a,n,form,kit,fn,place=r
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); t=open(f[0],encoding='latin1').read(); leaf=re.search(r'(?m)^// Leaf: (\S+)',t)
    same=(' '+'NScript::'+fn+' |') in o
    m=re.search(r'\| (\S+\.hpp) (\d+-\d+)$',o)
    pl=(place.split(': ')+[''])[1]
    ok=same and m and pl==m[1]+' '+m[2] and n in pub and leaf and leaf[1]==n and "'%s'"%a not in src
    (good if ok else odd).append(r+[o,leaf and leaf[1]])
print(len(good),'good',len(set(g[0] for g in good)))
for x in odd: print(x)
open(S+'/oc/m107.good','w').write('\n'.join(g[0] for g in good))
