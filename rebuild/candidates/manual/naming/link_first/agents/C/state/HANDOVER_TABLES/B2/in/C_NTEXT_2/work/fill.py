"""fillin.py: writes in/C_CTCTAB_6 (src, hdr, tests, NEW, rows.txt, MODEL, KIT, HAND, DESCRIPTIVE, LABELS, MANIFEST_RELABEL, VT_GONE, OPEN_CALLERS, CATALOG_EDITS, ORACLE_EDITS) from d6/src, d6/hdr, d6/tests, d6/obj"""
import os,re,shutil,glob,sys,struct
L='SCRATCH/lanes/CD2/'; D=L+'nt2/'; K='C_NTEXT_2'; I=L+f'in/{K}/'; sys.path.insert(0,L+'tools'); from own import own; own(I); shutil.rmtree(I,ignore_errors=True); os.makedirs(I+'src'); os.makedirs(I+'hdr'); os.makedirs(I+'tests')
W=L+'ht/rebuild/'; os.chdir(L+'ht'); LT=L+'ht/tools/decomp_pipeline/linux_lane/lane_tools/'; sys.path[:0]=[LT+'naming_batch',LT+'coordinator']; import decl_check as DC, census_pairs as CP; ent=CP.catalog('.')
R=sorted(f[:8] for f in os.listdir(D+'src'))
for r in R: shutil.copy(D+f'src/{r}.cpp',I+'src/')
for t in glob.glob(D+'tests/*.cpp'): assert os.path.basename(t)[:-4] in R,t; shutil.copy(t,I+'tests/')
open(I+'EDITS.tsv','w').write('row\tedit\tfile\n')
HP={os.path.basename(p):os.path.relpath(p,D+"hdr") for p in glob.glob(D+"hdr/**/*.h",recursive=True)}; H=sorted(HP); open(I+"HDRPATH","w").write("".join(f"{h}\t{HP[h]}\n" for h in H))
for h in H: shutil.copy(D+'hdr/'+HP[h],I+'hdr/')
open(I+'NEW','w').write(''.join(f'rebuild/include/{HP[h]}\n' for h in H if not os.path.exists(W+'include/'+HP[h])))
open(I+'rows.txt','w').write('\n'.join(R)+'\n'); open(I+'MODEL.tsv','w').write('row\n'+'\n'.join(R+open(D+'unwind.txt').read().split())+'\n'); open(I+'KIT.tsv','w').write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n')
slf={}
for l in open(W+'oracles/self_symbols.tsv',errors='replace'): q=l.split('\t'); slf[q[0]]=q[1]
NH=D+'newhead/'   # rows that landed behind the lane's head (newhead/HEAD): their text, self line and descriptive line as they stand there; delete the folder after a refresh to that head or a later one
for l in open(NH+'self_symbols.tsv') if os.path.isdir(NH) else (): q=l.split('\t'); slf[q[0]]=q[1]
hsrc=lambda r: NH+r+'.cpp' if os.path.exists(NH+r+'.cpp') else W+'src/compiled/'+ent[r]['Source']
X=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',X,60)[0]; oh=pe+24+struct.unpack_from('<H',X,pe+20)[0]; SE=[struct.unpack_from('<8s4I',X,oh+40*i) for i in range(struct.unpack_from('<H',X,pe+6)[0])]
def rd(va):
    for _,vs,v,rs,rp in SE:
        if v<=va-0x400000<v+rs: return struct.unpack_from('<i',X,rp+va-0x400000-v)[0]
def sn(a):
    if a in slf: return slf[a]
    s=ent.get(a); n=leaf(open(W+'src/compiled/'+s['Source'],errors='replace').read()) if s else None; return n
def leaf(t):
    m=re.findall(r'^// Leaf:\s*(\S+)',t,re.M); return m[0] if m else None
def own(o,me):
    me=re.sub(r'\?A0x[0-9a-f]{8}','?A0x',me) if me else me   # DC writes the names of the unnamed namespace without the hash
    sc,sy=DC.read(o); Q=DC._key(sc); i=[Q[k] for k in Q if k[2]==me]
    if not i: i=[Q[k] for k in Q if isinstance(k[2],str) and me and not me.startswith('?') and re.match(r'[?_]*'+re.escape(me)+r'@',k[2])]
    if not i and me and me.startswith('?'): i=[Q[k] for k in Q if isinstance(k[2],str) and k[2].startswith(me)]   # a Leaf line of HEAD that is cut off
    if len(i)!=1: return None,None,None
    s=sc[i[0]]; d=next(s[k] for k in('data','raw','bytes') if k in s); nm=[k[2] for k in Q if Q[k]==i[0]][0]
    return nm,bytes(d),sorted((of,sy[j]['name'],ty) for of,j,ty in s['rel'])
P=[]; new={}; NM={}
for r in R:
    n0=leaf(open(I+f'src/{r}.cpp').read()); h=open(hsrc(r),errors='replace').read(); o0=slf.get(r) or leaf(h)
    n0=n0 or o0
    if n0 and o0 and o0.startswith(n0): n0=o0
    a,da,ra=own(D+f'obj/h/{r}.obj',o0); b,db,rb=own(D+f'obj/n/{r}.obj',n0)
    assert a and b and da==db or a and b and len(da)==len(db),(r,o0,n0,a,b)
    NM[r]=b
    if a!=b: P.append((r,a,b,r)); new[r]=(a,b)
    assert [(x[0],x[2]) for x in ra]==[(x[0],x[2]) for x in rb],r
    for (o1,m1,t1),(o2,m2,t2) in zip(ra,rb):
        if m1!=m2 and not (m1[0]=='$' and m2[0]=='$'):
            ad=int.from_bytes(da[o1:o1+4],'little',signed=True); v=rd(int(r,16)+o1); v=(v+int(r,16)+o1+4-ad if t1==20 else v-ad)&0xffffffff; P.append((r,m1,m2,'%08x'%v))
open(I+'names.txt','w').write(''.join(f'{r}={x}\n' for r,x in NM.items()))
P=sorted(set(p for p in P if not re.search(r'@\?A0x[0-9a-f]{8}@',p[1]))); open(I+'HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(p)+'\n' for p in P))
print(len(R),'rows',len(H),'headers',len(P),'pairs',len(new),'own names')
exec(open(D+'names6.py').read(),globals())     # B: descriptive lines to keep/s2d, N: names for the manifest
de=[]
for l in list(open(W+'oracles/descriptive_names.tsv'))+(list(open(NH+'descriptive_names.tsv')) if os.path.isdir(NH) else []):
    q=l.rstrip('\n').split('\t')
    if q[0] in new and q[1]!=new[q[0]][1]: de.append(('delete',q[0],q[1],'the row has its real name now','was:'+q[1]))
de+=[('add',r,new[r][1] if r in new else NM[r],b,t+'; was:'+(new[r][0] if r in new else NM[r])) for r,(b,t) in ADD.items()]
gone_={x[1]:x[2] for x in de if x[0]=='delete'}                              # land_check.sh cannot take a delete and an add for one address: one `replace` line
de=[('replace',)+tuple(x[1:]) if x[0]=='add' and x[1] in gone_ else x for x in de if not (x[0]=='delete' and any(y[0]=='add' and y[1]==x[1] for y in de))]
assert all('was:'+gone_[x[1]] in x[4] for x in de if x[0]=='replace')
open(I+'DESCRIPTIVE.tsv','w').write('action\taddress\tsymbol\tbasis\tnote\n'+''.join('\t'.join(x)+'\n' for x in sorted(de,key=lambda x:x[1])))
M={}
for l in open(W+'manifest/functions.tsv'):
    q=l.split('\t'); M[q[0]]=(q[1],q[2])
def nm(r,n):
    """(module, qualified name) of a decorated name, read by llvm-undname"""
    if r in N: return N[r][0],N[r][0]+'::'+N[r][1]
    import subprocess
    x=subprocess.run(['llvm-undname','--no-calling-convention','--no-return-type','--no-access-specifier','--no-member-type','--no-variable-type',n],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    x=re.sub(r'\b(class|struct|enum|union) ','',x).replace('`scalar deleting dtor\'',"`scalar deleting destructor'").replace(', ',',')
    d=0;c=[];e=len(x)
    k=0
    while k<len(x):
        z=x[k]
        if x.startswith('operator()',k) and d==0: k+=10
        elif x.startswith('operator',k) and d==0: k+=8
        if k<len(x) and x[k]=='<': d+=1
        elif k<len(x) and x[k]=='>' : d-=1
        elif k<len(x) and x[k]=='(' and d==0: e=k; break
        elif x.startswith('::',k) and d==0: c.append(k)
        k+=1
    x=x[:e]; c=[q for q in c if q<e]
    return (x[:c[-1]] if c else '_global'),(x if c else '_global::'+x)
open(I+'LABELS.tsv','w').write('address\tname\tevidence\n'+''.join(f'{a}\t{N[a][0]}::{N[a][1]}\t{N[a][2]}\n' for a in sorted(N)))
open(I+'MANIFEST_RELABEL.tsv','w').write('address\tmodule\tname\tmanifest_name_now\tmanifest_module_now\n'+''.join(f'{a}\t{N[a][0]}\t{N[a][1]}\t{M[a][0]}\t{M[a][1]}\n' for a in sorted(N)))
op=[(r,t,n,sn(t)) for r,o,n,t in P if r!=t and not n.startswith('??_7') and (new.get(t,(0,sn(t)))[1])!=n and not (sn(t) and '@' not in sn(t) and n.lstrip('?').startswith(sn(t).split('::')[-1]))]
open(I+'OPEN_CALLERS.tsv','w').write('caller\thome\tname used\tname of the home\tlater kit\n'+''.join(f'{r}\t{t}\t{n}\t{s}\t{"C_DEFTAB_3G" if t=="004df7ff" else "none yet"}\n' for r,t,n,s in op)); print('open:'); print(*op,sep='\n')
ls=open('rebuild/oracles/auto-re-candidates.tsv').read().splitlines(); hd=ls[0].split('\t'); C={re.sub('^0x','',l.split('\t')[0]).lower().zfill(8):dict(zip(hd,l.split('\t'))) for l in ls[1:]}
ce=[];oe=[]
for r,(o,n) in sorted(new.items()):
    c,q=nm(r,n); mo=ent[r].get('Module',''); x=C.get(r,{}).get('name','')
    if re.sub(r'\s','',mo)!=re.sub(r'\s','',c): ce.append((r,'Module',mo,c))
    if x and re.sub(r'\s','',x)!=re.sub(r'\s','',q) and x.replace('scalar_deleting_','scalar deleting ')!=q: oe.append((r,'name',x,q))
for f,x in(('CATALOG_EDITS',ce),('ORACLE_EDITS',oe)):
    if x: open(I+f+'.tsv','w').write('address\tfield\told\tnew\n'+''.join('\t'.join(y)+'\n' for y in x))
    print(f,len(x)); print(*x,sep='\n')
# class tables of HEAD that a row stops writing, and the row that writes the table now
bnd={}
for l in open(W+'oracles/reloc_bindings.tsv',errors='replace'):
    q=l.split('\t')
    if q[0].startswith('??_7'): bnd.setdefault(q[0],set()).add(q[1])
def tabs(o): sc,sy=DC.read(o); return {s['name'] for s in (sy if isinstance(sy,list) else sy.values()) if s and str(s.get('name','')).startswith('??_7') and s.get('sec',0)>0}
import collections; hv={r:tabs(D+f'obj/h/{r}.obj') for r in R}; nv={r:tabs(D+f'obj/n/{r}.obj') for r in R}; G=[]
for r in R:
    for t in sorted(hv[r]-nv[r]): G.append((r,t,' '.join(sorted(bnd.get(t,['?']))),' '.join(sorted(nv[r]-hv[r]))))
open(D+'gone.tsv','w').write(''.join('\t'.join(x)+'\n' for x in G)); print('GONE',len(G)); print(*G,sep='\n')
V=[]
for r,t,a,n in G:
    k=GONE.get((r,t)) or ((r,n) if len(n.split())==1 else None)
    if not k: print('NO LINE',r,t,a,n); continue
    V.append((r,t)+k)
open(I+'VT_GONE.tsv','w').write('address\thead_table\temitter\temitter_table\n'+''.join('\t'.join(x)+'\n' for x in V))

open(I+'OPTION_S.tsv','w').write('thin\tparent\n'+''.join('%s\t%s\n'%(r,m[1]) for r in R for m in [re.search(r'^#include "\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',open(D+f'src/{r}.cpp').read(),re.M)] if m))
# compiler flags that differ from the catalog
FL=dict(l.rstrip('\n').split('\t') for l in open(D+'flags.tsv')); _P=open(W+'build_candidates.ps1',encoding='utf-8-sig').read(); fe=[]
for r in R:
    b=_P[_P.index("Address = '%s'"%r):]; m=re.search(r"CompilerFlags = '([^']*)'",b[:b.index('}')]); c=m[1] if m else '-'
    if (c if m else '/O2 /Oy')!=FL.get(r,'/O2 /Oy'): fe.append((r,'CompilerFlags',c,FL[r]))
if fe:
    p=I+'CATALOG_EDITS.tsv'; t=open(p).read() if os.path.exists(p) else 'address\tfield\told\tnew\n'; open(p,'w').write(t+''.join('\t'.join(x)+'\n' for x in fe))
print('flags',len(fe))
