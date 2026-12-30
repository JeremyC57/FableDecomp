# efflist.py KIT: per owner the functions (and class tables) that came, left or changed between HEAD's object and the kit's: bytes, or the names they call
import sys,os
sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']; import decl_check as DC
L=os.environ['L'];K=sys.argv[1];O=f'{L}/b/{K}/_work/obj/'
def rd(o):
    sc,sy=DC.read(o); k=DC._key(sc); R={}
    for x,i in k.items():
        s=sc[i]; n=str(x[2])
        if n[:1]!='?' and n[:1]!='_' and n[:1]!='@': continue
        d=bytes(next(s[q] for q in ('data','raw','bytes') if q in s)); R[n]=(d,tuple((of,sy[j]['name'] if not sy[j]['name'].startswith('$') else '$') for of,j,t in s['rel']))
    return R
for l in open(f'{L}/b/{K}/OWNERS.tsv').read().split('\n')[1:]:
    if not l: continue
    a=l.split('\t')[0]; h,n=rd(O+a+'.head.obj'),rd(O+a+'.new.obj')
    for x in sorted(set(h)-set(n)): print(a,'LEFT',len(h[x][0]),x[:170])
    for x in sorted(set(n)-set(h)): print(a,'CAME',len(n[x][0]),x[:170])
    for x in sorted(set(n)&set(h)):
        if n[x]!=h[x]:
            p=[(u[1],v[1]) for u,v in zip(h[x][1],n[x][1]) if u[1]!=v[1]] if len(h[x][1])==len(n[x][1]) else 'other calls'
            print(a,'CHANGED','bytes' if n[x][0]!=h[x][0] else 'names',len(h[x][0]),len(n[x][0]),x[:120],str(p)[:260] if '??_7' not in x else f'{len(p)} slots')
