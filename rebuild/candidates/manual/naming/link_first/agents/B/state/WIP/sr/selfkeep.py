# selfkeep.py KIT... : a TABLE_CHANGES delete/replace of a spelling that the target's own landed row has as its self at FullDecomp, while the kit does not edit that row
# builders: set SELFKEEP_REPO to your own clone (with origin/FullDecomp fetched); only main reads /home/user/FableDecomp
import csv,subprocess,sys,re,os
R=os.environ.get('SELFKEEP_REPO','/home/user/FableDecomp'); t=subprocess.run(['git','-C',R,'show','origin/FullDecomp:rebuild/oracles/self_symbols.tsv'],capture_output=True,text=True,errors='replace').stdout.split('\n')
S={}
for l in t:
    q=l.split('\t'); m=[i for i,x in enumerate(q) if re.fullmatch(r'(0x)?[0-9a-fA-F]{8}',x)]
    if m: S.setdefault(q[m[0]].lower().replace('0x',''),set()).update(x for x in q if x[:1] in '?_@')
n=lambda s:re.sub('A0x[0-9a-f]{8}','A0x',s)
for k in sys.argv[1:]:
    K='/opt/fable_lane/codex_review/kits/'+k; src=' '.join(f for _,_,fs in os.walk(K+'/stage/rebuild/src') for f in fs); hit=c=0
    for r in csv.DictReader(open(K+'/TABLE_CHANGES.tsv'),delimiter='\t'):
        if r['action'] not in('delete','replace'): continue
        c+=1; a=r['target'].lower()
        if n(r['symbol']) in {n(x) for x in S.get(a,())} and a not in src: hit+=1; print('  SELF KEPT',k,a,r['symbol'][:120])
    print(k,'lines',c,'hits',hit)
