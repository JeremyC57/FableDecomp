"""inctext.py: every catalog row that sees one of the 16 changed headers of the kit (through other headers and through rows that take in another row's .cpp) and is no row of the kit:
the text after the preprocessor (clang -E, the row's defines; line markers and empty lines left out, a __LINE__ in the text would show) with HEAD's headers and with the kit's. Rows of the kit count apart. -> d2/out/inctext.tsv"""
import os,re,sys,subprocess,collections,hashlib,shutil
L=os.environ['L']; W=os.environ['W']; LT=os.environ['LT']; os.chdir(W); sys.path[:0]=[LT+'/naming_batch']; import census_pairs as CP
ent=CP.catalog('.'); C='rebuild/src/compiled/'; I='rebuild/include/'; src={v['Source'].replace('\\','/'):k for k,v in ent.items()}; KH=L+'/in/C_CTCTAB_6/hdr/'; NEW=[os.path.basename(x.strip()) for x in open(L+'/in/C_CTCTAB_6/NEW')]
inc=re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]',re.M); txt={}
for root in(I,C):
    for d,_,fs in os.walk(root):
        for f in fs:
            if f.endswith(('.h','.hpp','.inl','.cpp')): p=os.path.join(d,f); txt[p]=inc.findall(open(p,encoding='utf-8',errors='replace').read())
low={p.lower():p for p in txt}; up=collections.defaultdict(set)
for p,v in txt.items():
    for i in v:
        i=i.replace('\\','/')
        for c in(os.path.normpath(os.path.join(os.path.dirname(p),i)),os.path.normpath(I+i)):
            if c.lower() in low: up[low[c.lower()]].add(p); break
def reach(h):
    via={h}; q=[h]
    while q:
        for p in up[q.pop()]:
            if p not in via: via.add(p); q.append(p)
    return {src[p[len(C):]] for p in via if p.startswith(C) and p[len(C):] in src}
H=[h for h in sorted(os.listdir(KH)) if h not in NEW]; R={h:reach(I+'engine/'+h) for h in H}; kit=set(open(L+'/d6/rows6.txt').read().split()); al=set().union(*R.values())
for h in H: print(h,len(R[h]),'rows,',len(R[h]-kit),'outside the kit')
for h in NEW: print(h,'new,',len(reach(I+'engine/'+h)),'rows name it at HEAD')
print('together',len(al),'rows,',len(al-kit),'outside the kit; files with CRLF at HEAD:',[h for h in H if b'\r\n' in open(I+'engine/'+h,'rb').read()])
if '--list' in sys.argv: sys.exit()
ov=L+'/d6/ov/'; shutil.rmtree(ov,ignore_errors=True); os.makedirs(ov+'engine')
for h in H+NEW: shutil.copy(KH+h,ov+'engine/')
def pp(r,new):
    s=C+ent[r]['Source'].replace('\\','/'); fl=(ent[r].get('CompilerFlags') or '').split(); d=[x.replace('/D','-D') for x in fl if x[:2] in('/D','-D')]; u=[x for x in fl if x in('/MT','/MD')]
    a=['clang','-E','-x','c++','-m32','-fms-extensions','-fms-compatibility','-fms-compatibility-version=13.10','-w','-Wno-everything','-nostdinc','-nostdinc++','-undef','-D_MSC_VER=1310','-D_WIN32','-D_M_IX86=600','-D__cplusplus=199711L','-D_INTEGRAL_MAX_BITS=64']+d+['-D_MT']*bool(u)
    q=subprocess.run(a+(['-I',ov] if new else [])+['-I',I,'-I',STUB,s],capture_output=True,text=True,errors='replace'); t=q.stdout; fl=set(re.findall(r'^# \d+ "[^"]*/engine/([^"/]+)"',t,re.M)); t='\n'.join(x for x in t.split('\n') if x.strip() and not re.match(r'# \d+ "',x))
    return t,fl,sorted(set(re.findall(r"fatal error: ('[^']+' file not found)",q.stderr)))
STUB=L+'/d6/stub/'; os.makedirs(STUB,exist_ok=True)
sysh=sorted({i for v in txt.values() for i in v if '/' not in i and not os.path.exists(I+i) and i.endswith('.h')}|{'new'}); 
for i in sysh: open(STUB+i.lower(),'w').write('') if not os.path.exists(STUB+i.lower()) else None
out=open(L+'/d6/out/inctext.tsv','w'); n=collections.Counter()
for r in sorted(al-kit):
    (a,_,e1),(b,f2,e2)=pp(r,0),pp(r,1); v='FAIL '+str(e1 or e2) if e1 or e2 or len(a)<20 else 'same' if a==b else 'DIFFERENT'; seen=bool(f2&set(H)); n['header read']+=seen; n[v[:9]]+=1; out.write(f'{r}\t{v}\t{"header read" if seen else "header not read with these switches"}\t{len(a)}\n')
    if v!='same': print(r,v)
print(dict(n))
