# selection of every row's own function, HEAD against kit, with the MAY list of the head's home_change.py
import sys,os,re,glob
S='@S@/'; R='/home/user/FableDecomp/'; D=R+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'; sys.dont_write_bytecode=True; sys.path[:0]=[D,os.path.dirname(D)]
import home_change as h
self_={}
for l in open(R+'rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); self_.setdefault(q[0],q[1] if len(q)>1 else '')
ps=open(R+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); SRC={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",b)); SRC[kv.get('Address','').lower()]=kv.get('Source')
def leaf(p):
    m=re.search(r'^// Leaf:\s*(\S+)',open(p,encoding='latin-1').read(),re.M) if p and os.path.exists(p) else None
    return m[1] if m else None
for l in open(S+'lanes/ahead/kits.txt'):
    k,L,f=l.split(); I=S+f'lanes/{L}/in/{k}'; H=S+(f'lanes/CB3/nv/vtp/{k}/h' if L=='CB3' else f'lanes/CD2/{f}/obj/h'); N=H[:-1]+'n'
    out=S+f'lanes/ahead/sel/{k}.measure.tsv'; w=open(out,'w'); fun=[]
    for r in open(I+'/rows.txt').read().split():
        lh=self_.get(r) or leaf(R+'rebuild/src/compiled/'+SRC[r]) or '?'; ln=leaf(I+f'/src/{r}.cpp') or lh
        w.write('\t'.join((r,H+f'/{r}.obj',N+f'/{r}.obj',lh,ln))+'\n')
    w.close(); lines,bad=h.read(I); print('=====',k,'HOME_CHANGE lines',len(lines),'faults',[b for b in bad])
    so=sys.stdout; sys.stdout=open(S+f'lanes/ahead/sel/{k}.report.txt','w')
    try: rc=h.report(I,out)
    finally: sys.stdout.close(); sys.stdout=so
    T=open(S+f'lanes/ahead/sel/{k}.report.txt').read().splitlines(); print('rc',rc); [print('  ',x[:230]) for x in T if 'summary' in x or 'has no line' in x or 'not measured' in x or 'stated in' in x or 'ANY ->' in x or 'no change' in x]
