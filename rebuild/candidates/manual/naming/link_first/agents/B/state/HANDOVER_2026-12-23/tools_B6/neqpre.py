"""neqpre.py kNN OBJROOT : (env3) step 5's question on the trial objects: pick-any copies that read NEQ in the new object (table address) and are new under their name or have other bytes than HEAD's,
without a line in kNN/pkd.tsv. OBJROOT holds n/ADDR.obj and h/ADDR.obj"""
import sys,os,glob,re,subprocess
ROOT=os.environ['W']; sys.path[:0]=[ROOT+'/tools/decomp_pipeline',ROOT+'/tools/decomp_pipeline/linux_lane/lane_tools/pk_all']; sys.dont_write_bytecode=True
import pk_all as P
B='LANEROOT/p9_b6/'; k,O=sys.argv[1],sys.argv[2]; T=P.tables(); CMP=ROOT+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py'
an=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
pkd={tuple(l.split('\t')[:2]) for l in open(B+k+'/pkd.tsv').read().split('\n')[1:] if '\t' in l} if os.path.exists(B+k+'/pkd.tsv') else set()
H=[l.split('\t') for l in open(B+k+'/HAND.tsv').read().split('\n')[1:] if l.count('\t')>2]; n=bad=0
if os.path.exists(B+k+'/neq_ok.txt'): pkd|={tuple(l.split('\t')[:2]) for l in open(B+k+'/neq_ok.txt').read().split('\n') if '\t' in l}   # looked at by hand: address, symbol, reason
self={}
for l in open(ROOT+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8'): q=l.split('\t'); self[q[0]]=q[1]
moved={h[2] for h in H if h[0]==h[3].strip()}   # names whose home this kit sets: read by the self checks (newself6b), not by the old table
for a in sorted(os.path.basename(f)[:8] for f in glob.glob(B+k+'/thin/*.cpp')):
    r={}; ns=[h for h in H if h[0]==a and h[3].strip()==a]; lf={'n':ns[0][2] if ns else self.get(a,''),'h':ns[0][1] if ns else self.get(a,'')}
    for d in 'nh':
        o=f'{O}/{d}/{a}.obj'
        if not os.path.exists(o): print(a,'no object',d); r[d]={}; continue
        try: q=P.check(o,a,leaf=lf[d] or None,row_length=T[2].get(a),reach_vtables=True)
        except Exception as e: print(a,d,'error',str(e)[:120]); r[d]={}; continue
        r[d]={l['symbol']:l for l in q['lines'] if l['status'].startswith('NEQ')}
    n+=1; m={h[1]:h[2] for h in H if h[0]==a}; hs={m.get(s,s):s for s in r['h']}
    for s,l in r['n'].items():
        if (a,s) in pkd: continue
        if s in moved: continue
        if an(s) in {an(x) for x in hs}:
            if s not in hs: continue
            c=subprocess.run(['python3',CMP,s,f'{O}/n/{a}.obj',f'{O}/h/{a}.obj'],capture_output=True,text=True).stdout.strip().split('\n')[-1]
            if c=='IDENTICAL' or hs[s]!=s: continue
            w='CHANGED'
        else: w='GAINED'
        bad+=1; print('STOP',a,w,'used' if 'y' in str(l['leafref'])+str(l['reach']) else 'unused',l['size'],'v',l.get('address') or l.get('home') or '',s)
print('neqpre',k,n,'rows',bad,'STOP'); sys.exit(1 if bad else 0)
