"""held.py -> tmp/held.tsv: address, account, why (claims: newest line of an address wins, comma lists and ranges read by coordinator/claims_of.py; B's line plans)."""
import sys,glob,os,re; sys.path.insert(0,__file__.rsplit('/',1)[0])
from rig import *
R='/home/user/FableDecomp'; sys.path.insert(0,R+'/tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator')
import claims_of as K
new=K.newest([R+'/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv']); H={}
for x,q in new.items():
    if q[4].strip()=='claimed': H[x]=(q[1],'claim %s %s'%(q[0],q[5][:90].replace('\t',' ')))
for p in glob.glob(R+'/rebuild/candidates/manual/naming/link_first/agents/B/plans/lines/*.tsv'):
    for l in open(p,errors='replace'):
        for x in set(re.findall(r'(?<![0-9A-Za-z])(?:0x)?(00[0-9a-f]{6})(?![0-9A-Za-z])',l.split('\t')[0].lower()+' '+(l.split('\t')[1] if '\t' in l else '').lower())): H.setdefault(x,('B','plan '+os.path.basename(p)))
if __name__=='__main__':
    with open(ME+'/tmp/held.tsv','w') as g:
        for x,(a,w) in sorted(H.items()): g.write(f'{x}\t{a}\t{w}\n')
    from collections import Counter; print(Counter((a,w.split()[0]) for a,w in H.values()))
    T=[l.split('\t') for l in open(ME+'/tmp/copies.tsv')]
    print('rows with copies held',len({t[2] for t in T if t[2] in H}),'homes held',len({t[1] for t in T if t[1] in H}), Counter(H[a][0] for a in {t[2] for t in T if t[2] in H}))
    print('rows changed since',len({t[2] for t in T}&set(open(ME+'/tmp/changed_since.txt').read().split())))
