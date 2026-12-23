"""inflight.py [write] : addresses of p7_inflight/B7.txt + LANE_B7.txt that no open kit of mine has (dry run lists them); with 'write' both files keep only open rows and lines with headers/plans of open kits"""
import re,sys,os,glob
B='LANEROOT/p9_b7/'; I='LANEROOT/p7_inflight/'
OPEN='kc4 k7ab khl khn k9m kx ksi kfl k35s kms kre kc2 kst kip ksm kcc kit7 kvt2 ko4 kss kr4 k34x k32x k40x k41x k42x k43x k44x'.split()
A={}
for k in OPEN:
    for f in('A.txt','lines.tsv','ROWS.txt','HAND.tsv'):
        p=B+k+'/'+f
        if os.path.exists(p):
            for x in re.findall(r'\b0[0-9a-f]{7}\b',open(p).read()): A.setdefault(x,k)
    for p in glob.glob(B+k+'/p/*.cpp'): A.setdefault(os.path.basename(p)[:8],k)
A.update({'0049c9b0':'ksi','006691c0':'ksi','00cd2ae2':'kfl','00f37970':'kfl'})
print({k:sum(1 for x in A.values() if x==k) for k in OPEN})
for f in('LANE_B7.txt','B7.txt'):
    t=open(I+f).read().split('\n'); S=[l for l in t if re.fullmatch(r'0[0-9a-f]{7}\s*',l)]; d=[l for l in S if l.strip() not in A]
    print(f,len(t),'plain',len(S),'closed',len(d)); print(' '.join(d))
    if 'write' in sys.argv:
        open(B+'state_'+f+'.bak','w').write('\n'.join(t)); D=set(d); open(I+f,'w').write('\n'.join(l for l in t if l not in D))
if 'write' in sys.argv: open(I+'B7.txt','a').write('009f9a50 0064a3ed 00655eea 0084b010 008954a0 00471f60 0099af10 0099b6b0 0099be70 0099bf30 0099bff0 0099c120: leftovers of my list, no kit yet\n')
