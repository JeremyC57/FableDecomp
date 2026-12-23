import re,os,glob,csv
B='rebuild/candidates/manual/naming/link_first/agents/B'; S='/opt/fable_lane'
A=re.compile(r'\b(0[01][0-9a-f]{6})\b')
strong={l.split('\t')[0] for l in open(B+'/STRONG_LIST.tsv').read().splitlines()[1:]}
split={l.split('\t')[0] for l in open('rebuild/candidates/manual/naming/link_first/SPLIT_2026-12-22.tsv').read().splitlines()[1:] if l.split('\t')[1]=='B'}
def rows(d):
    r=set()
    for n in('ROWS.txt','rows.txt','FILES.tsv','KIT.tsv','LEAFEQ.tsv','KIT_ROWS.tsv'):
        p=d+'/'+n
        if os.path.isfile(p): r|=set(A.findall(re.sub(r'_([0-9a-f]{8})\.',r' \1 .',open(p,errors='replace').read().lower())))
    return r
wait={'B_LINKREPAIR_2','B_REFPAIRS_1','B_REVERB_2'}; done=set(); w=set()
for d in glob.glob(B+'/kits/*'):
    (w if os.path.basename(d) in wait else done).update(rows(d))
open_=set()
for k in 'b4/k_d4 b4/k_sa b4/k_v3 b6/k44 b6/k47 b6/k53 b7/krw b7/kmv b7/k31b b7/k3b b7/kvt b7/kfc b7/kc1 b7/kss b7/kst b7/kc2 b7/kow b7/k35s'.split():
    open_|=rows(f'{S}/p9_{k}')
sh=set(); 
for p in glob.glob(S+'/sr/sheets/*/*'):
    if os.path.isfile(p) and os.path.getsize(p)<3e5 and 'WRONG_BODY' not in p and 'SR' not in p.split('/')[-2][:2]: sh|=set(A.findall(open(p,errors='replace').read().lower()))
for n,X in(('strong',strong),('split B',split)):
    d=X&done; ww=(X-d)&w; o=(X-d-ww)&open_; s=(X-d-ww-o)&sh; r=X-d-ww-o-s
    print(n,len(X),'in shipped+landed kits',len(d),'waiting at A',len(ww),'in open kits',len(o),'only a sheet',len(s),'neither',len(r)); print('   ',sorted(r)[:200])
print(len(done),len(glob.glob(B+'/kits/*')))
print('--- strong rows: caller in a landed/shipped kit but the home not')
n=0; tot={}
for l in open(B+'/STRONG_LIST.tsv').read().splitlines()[1:]:
    q=l.split('\t'); h,c=q[0],q[4]
    k='home' if h in done else 'caller' if set(A.findall(c)) & done else 'waiting' if ({h}|set(A.findall(c)))&w else 'open kit' if ({h}|set(A.findall(c)))&open_ else 'sheet' if h in sh else 'none'
    tot[k]=tot.get(k,0)+1
print(tot)
ss={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv').read().splitlines() if '\t' in l}
