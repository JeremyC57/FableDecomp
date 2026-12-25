"""movfix.py KIT: EXPECTED_MOVES.tsv against the tracker run of the pre-check (runb_KIT/base.json, after.json). A line is corrected only when its cause is known:
 D  agree_descriptive: the symbol stands in the descriptive registry (HEAD's file or the kit's DESCRIPTIVE.tsv) at that address
 S  agree_std: one spelling left and it is std:: / generated
 P  agree_pdb: one spelling left and it stands in a PDB name set
 F  split_fixable: the own name stands in a PDB name set, another spelling is left in rows outside the kit (open work, printed)
Everything else is printed as UNEXPLAINED and the file stays as it is (exit 1)."""
import sys,json,csv,os,re
NA=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)   # the anonymous-namespace hash is another one in every file
L=os.environ['L']; K=sys.argv[1]; R=f'{L}/runb_{K}/'; D=[f'{L}/b/{K}/',os.environ['KITS']+f'/{K}/']; G='/home/user/FableDecomp/ghidra_out/'
b,a=(json.load(open(R+f)) for f in('base.json','after.json')); st=lambda r:(r or{}).get('status','-')
mv={x:(st(b.get(x)),st(a.get(x))) for x in set(a)|set(b) if st(b.get(x))!=st(a.get(x))}
exp={r['address'].lower():(r['from'],r['to']) for r in csv.DictReader(open(D[0]+'EXPECTED_MOVES.tsv'),delimiter='\t')}
PDB=[set(l.rstrip('\n').split('\t')[1] for l in open(G+f,errors='replace') if '\t' in l) for f in('egor_pdb_names.tsv','fablewin_pdb_names.tsv')]
PDB=[{NA(x) for x in p} for p in PDB]; PDB.append(set(NA(x) for l in open(G+'egod_carved_names.tsv',errors='replace') for x in l.rstrip('\n').split('\t')))
reg={}
for l in open(os.environ['W']+'/rebuild/oracles/descriptive_names.tsv'):
    c=l.rstrip('\n').split('\t'); 
    if len(c)>1: reg.setdefault(c[0].lower().replace('0x',''),set()).add(c[1])
for l in open(D[0]+'DESCRIPTIVE.tsv').read().splitlines()[1:] if os.path.exists(D[0]+'DESCRIPTIVE.tsv') else []:
    c=l.split('\t'); 
    if c[0] in('add','replace'): reg.setdefault(c[1].lower(),set()).add(c[2])
WHY=[]; rows=set(open(D[0]+'rows.txt').read().split()); bad=[]; n={}
for x in sorted(set(mv)|set(exp)):
    if mv.get(x)==exp.get(x): continue
    r=a.get(x) or {}; s=r.get('self_leaf') or ''; t=st(r); one=r.get('n_spellings')==1; why=''
    if x not in mv: bad.append((x,'predicted, did not move',exp[x],t)); continue
    if t=='agree_descriptive' and one and s in reg.get(x,()): why='D'
    elif t=='agree_std' and one and ('@std@@' in s or s.startswith('??_')): why='S'
    elif t=='agree_pdb' and one and any(NA(s) in p for p in PDB): why='P'
    elif t=='split_fixable' and any(NA(s) in p for p in PDB): why='F'; print('F open',x,'own name of a PDB; left outside the kit:',[q for q in r['names'] if q!=s], r['spellings'][-60:])
    if why: n[why]=n.get(why,0)+1; WHY.append((x,why,'->'.join(exp.get(x) or ('no line',)),'->'.join(mv[x]),r['spellings'][-200:] if why=='F' else ''))
    else: bad.append((x,exp.get(x),mv[x],r.get('n_spellings'),s[:120]))
g=[x for x in a if x in b and (a[x].get('n_spellings') or 0)>(b[x].get('n_spellings') or 0)]
print('moves',len(mv),'predicted',len(exp),'corrected by cause',n,'unexplained',len(bad),'addresses that gain a spelling',len(g),g[:5])
for y in bad: print('UNEXPLAINED',*y)
if bad or g: sys.exit(1)
open(f'{L}/{K}.why.tsv','w').write('address\tcause\tpredicted\tnow\tleft\n'+''.join('\t'.join(y)+'\n' for y in WHY))   # one line per corrected line, for the README's table
for d in D:
    if os.path.isdir(d): open(d+'EXPECTED_MOVES.tsv','w').write('address\tfrom\tto\n'+''.join(f'{x}\t{v[0]}\t{v[1]}\n' for x,v in sorted(mv.items())))
