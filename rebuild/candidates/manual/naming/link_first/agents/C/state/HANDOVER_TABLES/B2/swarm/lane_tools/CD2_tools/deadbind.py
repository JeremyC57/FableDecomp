"""deadbind.py KIT OBJDIR(n) [TREE] : names bound in reloc_bindings.tsv that HEAD's object of a kit row uses, its new object does not, and no other row of the tree uses (census of the present texts): dead lines, unless TABLE_CHANGES deletes them"""
import os,sys,re,struct,hashlib
S='SCRATCH/'; K,O=sys.argv[1:3]; W=sys.argv[3] if len(sys.argv)>3 else S+'lanes/CD2/tree'; os.chdir(W)
sys.path[:0]=['tools/decomp_pipeline/linux_lane/lane_tools/naming_batch','tools/decomp_pipeline/linux_lane/lane_tools/coordinator']; import census_pairs as CP
ent=CP.catalog('.'); R=open(S+f'lanes/CD2/in/{K}/rows.txt').read().split(); C=S+'census/cache/'
def cen(a):
    p=C+a+'.'+hashlib.sha1(open('rebuild/src/compiled/'+ent[a]['Source'].replace('\\','/'),'rb').read()).hexdigest()+'.tsv'
    return {l.split('\t')[0] for l in open(p,errors='replace').read().split('\n') if l and l[0]!='#'} if os.path.exists(p) else None
def syms(p):
    b=open(p,'rb').read(); sp,ns=struct.unpack_from('<II',b,8); st=sp+18*ns; i=0; r=set()
    while i<ns:
        x=b[sp+18*i:sp+18*i+18]; r.add((b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1')); i+=1+x[17]
    return r
B={}
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'): q=l.rstrip('\n').split('\t'); B.setdefault(q[0],[]).append(q[1:3])
new=set(); old={}
for r in R: new|=syms(O+f'/{r}.obj')
# names of an unnamed namespace (?A0x..) depend on the path of the file: left out below; ??_E names stand only in class tables, which the census does not list: check them by hand
for r in R:
    h=cen(r)
    if h is None: print('no census of',r); continue
    for n in h: old.setdefault(n,[]).append(r)
self={l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if l.count('\t')}
wit={n:r for n in B for r in B[n] if len(r)>1 and r[1] in R}
cand={n for n in list(old)+list(wit) if n in B and n not in new and '?A0x' not in n}; miss=0
for a in ent:
    if not cand: break
    if a in R: continue
    h=cen(a)
    if h is None: miss+=1; continue
    cand-=h
D=set(); d=S+f'codex_review/kits/{K}/TABLE_CHANGES.tsv'
if os.path.exists(d): D={l.split('\t')[1] for l in open(d,errors='replace') if l.startswith('delete')}
for n in sorted(cand): print('deleted by the kit' if n in D else 'DEAD',B[n],old.get(n),n[:200],'(a self name)' if n in self else '')
print('==',K,len(cand),'names no longer used,',len(cand-D),'without a delete line; rows without census',miss)
