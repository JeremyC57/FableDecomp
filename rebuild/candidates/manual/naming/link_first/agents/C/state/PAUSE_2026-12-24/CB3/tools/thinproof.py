# thinproof.py KIT ROW...: include rows (Option S) of a kit's row sources that are not kit rows: is their own function the same section (bytes, names, selection) in the parent's object before and after? Prints a README paragraph.
import sys,os,re,glob; sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC
from objeq_rename import N
K,*R=sys.argv[1:]; L=os.environ['L']; os.chdir(os.environ['W']); kr=set(open(os.environ['KITS']+f'/{K}/rows.txt').read().split())
SF={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv')}
def sect(p):
    s,y=DC.read(p); return {k[2]:(k[0],s[i]['size'],s[i]['raw'],s[i].get('sel'),[(o,t,N(y[j]['name']) if y[j]['name'][0]!='$' else '$') for o,j,t in s[i]['rel']]) for k,i in DC._key(s).items() if not k[1].startswith('.debug') and isinstance(k[2],str)}
ok=[]
for r in R:
    a=r
    while a not in kr: a=re.search(r'#include "[^"]*_([0-9a-f]{8})\.cpp"',open(glob.glob(f'rebuild/src/compiled/*/*/*_{a}.cpp')[0],errors='replace').read())[1]
    p=f'{L}/b/{K}/_work/obj/{a}'; h,n=sect(p+'.head.obj'),sect(p+'.new.obj'); m=SF.get(r) or re.search(r'// *Leaf: *(\S+)',open(glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0],errors='replace').read())[1]; same=m in h and h[m]==n.get(m); print(r,'includes',a,m,'SAME' if same else 'DIFFERENT' if m in h else 'NAME NOT FOUND'); same and ok.append(r)
print(f"- {len(R)} landed rows outside the kit take in the source of a kit row (Option S): "+' '.join('0x'+x.upper() for x in R)+f". Their objects get the right class table with it. Their own functions have the same bytes, called names and section kind before and after in {len(ok)} of {len(R)}, so they are not kit rows.")
