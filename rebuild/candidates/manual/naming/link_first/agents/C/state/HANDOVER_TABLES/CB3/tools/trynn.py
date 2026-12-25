# trynn.py ROWS SRCDIR HEADOBJ OUTDIR: compiles each draft, own function against HEAD's object (bytes and names), then run usedcopies.py on OUTDIR
import os,sys,re,subprocess
LT=os.environ['LT'];os.chdir(os.environ['W']); sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']; import decl_check as DC, census_pairs as CP
ent=CP.catalog('.'); rf,D,H,O=sys.argv[1:5]; os.makedirs(O,exist_ok=True); S={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if '\t' in l}
def own(o,me):
    sc,sy=DC.read(o); K=DC._key(sc); i=[K[k] for k in K if k[2]==me]
    if not i: return None
    s=sc[i[0]]; return bytes(next(s[k] for k in ('data','raw','bytes') if k in s)),tuple((of,re.sub(r'^\$.*','$',sy[j]['name']),ty) for of,j,ty in s['rel'])
for r in open(rf).read().split():
    if not S.get(r):
        m=re.findall(r'^// Leaf:\s*(\S+)',open('rebuild/src/compiled/'+ent[r]['Source'],errors='replace').read(),re.M); S[r]=m[0] if m else 'x'
    o=f'{O}/{r}.obj'
    if not os.path.exists(o):
        c=f'{O}/{r}.cpp'; open(c,'w',errors='surrogateescape').write(open(f'{D}/{r}.cpp',errors='surrogateescape').read().replace('"../src/','"'+os.getcwd()+'/rebuild/src/'))
        e=subprocess.run(['nice','-n','15','timeout','90','python3','-I',LT+'/c32x/fx/cc.py',c,o]+[f for f in (ent[r].get('CompilerFlags') or '').split() if f not in('none','(none)')],capture_output=True,text=True)
        if not os.path.exists(o): print(r,'NOCOMPILE',' '.join(re.findall(r'error C\d+:[^\n]{0,120}',e.stdout+e.stderr)[:2]),flush=True); continue
    a,b=own(f'{H}/{r}.obj',S.get(r)),own(o,S.get(r)); print(r,'NOSELF' if a is None else 'SAME' if a==b else 'NAMES '+str([x for x in zip(a[1],b[1]) if x[0]!=x[1]][:2])[:300] if b and a[0]==b[0] else 'OWN DIFFERS',flush=True)
