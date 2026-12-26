"""bycode.py KEEPFOLDER OBJDIR [ADDR...] : finds each row's function in OBJDIR/ADDR.head.obj and .new.obj by its bytes in Fable.exe (relocation fields left out; the name in self_symbols or the full // Leaf: line first), prints rows not equal,
--leaf: also writes the whole symbol into the // Leaf: line of the worktree text. Writes KEEPFOLDER/HAND.tsv: owner old new target for every relocation of the function whose name differs, and the own-name line when the name itself differs and self_symbols has none"""
import sys,os,re,struct,glob,subprocess
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
LEAF="--leaf" in sys.argv
if LEAF: sys.argv.remove("--leaf")
d,O=sys.argv[1]+'/',sys.argv[2]+'/'; rows=sys.argv[3:] or open(d+'rows.txt').read().split()
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; n=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]; SC=[struct.unpack_from('<IIII',E,so+40*i+8) for i in range(n)]
def rd(a,l):
    for vs,va,rs,rp in SC:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return E[rp+a-0x400000-va:][:l]
SS={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if '\t' in l}
def funcs(p):
    D=open(p,'rb').read(); s,y=coff(p); R=[]
    for i,x in y.items():
        if x['sec']>0 and x['name'][0] in '?_@' and not x['name'].startswith(('??_C@','__real','??_7','??_R','__e')):
            k=x['sec']-1; sz,pr=struct.unpack_from('<II',D,20+40*k+16); ch=struct.unpack_from('<I',D,20+40*k+36)[0]
            if ch&0x20: R.append((x['name'],D[pr:pr+sz],{ra:(y[j]['name'],t) for ra,j,t in s[k]['rel'] if 'except_list' not in y[j]['name']},{q for ra,j,t in s[k]['rel'] for q in range(ra,ra+4)}))
    return R
def find(p,a,want):
    F=funcs(p); eq=[]
    for nm,b,rel,m in F:
        r=rd(int(a,16),len(b)) or b''; w=[q for q in range(len(b)) if q not in m and (q>=len(r) or b[q]!=r[q])]
        if not w and len(b)>4: eq.append((nm,len(b),rel))
    ex=[e for e in eq if e[0] in want]
    if ex: return ex[0],''
    if len(eq)==1: return eq[0],''
    return None,('no equal function; emitted '+' '.join(f[0][:60] for f in F if f[0] in want)[:150] if not eq else 'several '+' '.join(e[0][:60] for e in eq)[:300])
H=['owner\told\tnew\ttarget']; ok=0
for a in rows:
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; L=lambda t:(re.search(r'// Leaf: ([?_@]\S+)',t) or [0,None])[1]
    nl=L(open(f,errors='replace').read()); hl=L(subprocess.run(['git','show','HEAD:'+f],capture_output=True).stdout.decode(errors='replace'))
    if not os.path.exists(O+a+'.new.obj'): print('NO OBJECT',a); continue
    B,w=find(O+a+'.new.obj',a,{nl,SS.get(a)}); A,w0=find(O+a+'.head.obj',a,{hl,SS.get(a)})
    if not B: print('DIFF',a,w); continue
    if not A: print('HEAD?',a,w0); continue
    ok+=1
    if LEAF:   # the whole symbol into the // Leaf: line of the worktree's text
        t=open(f,encoding='utf-8',errors='surrogateescape',newline='').read(); m=re.search(r'(?m)^([ \t]*// Leaf:)[ \t]*([^\r\n]*)',t); nw=B[0]
        if m and m[2].strip()!=nw and not (m[2].strip().startswith(nw)): t=t[:m.start()]+m[1]+' '+nw+t[m.end():]; print('leaf',a,m[2][:60],'->',nw[:90])
        elif not m: e='\r\n' if '\r\n' in t else '\n'; t='// Leaf: '+nw+e+t; print('leaf added',a,nw[:90])
        open(f,'w',encoding='utf-8',errors='surrogateescape',newline='').write(t)
    if A[0]!=B[0]:
        print('OWN NAME',a,A[0][:150],'->',B[0][:150],'self line' if a in SS else 'no self line')
        if a not in SS: H.append('\t'.join((a,A[0],B[0],a)))
    if set(A[2])!=set(B[2]): print('LOOK relocations',a,sorted(set(A[2])^set(B[2]))); continue
    for ra in sorted(A[2]):
        if A[2][ra][0]!=B[2][ra][0] and not A[2][ra][0].startswith('$L'):
            v=struct.unpack('<I',rd(int(a,16)+ra,4))[0]; t=(v+int(a,16)+ra+4)&0xffffffff if A[2][ra][1]==20 else v
            l='\t'.join((a,A[2][ra][0],B[2][ra][0],'%08x'%t)); H.append(l) if l not in H else 0
open(d+'HAND.tsv','w').write('\n'.join(H)+'\n'); print(ok,'of',len(rows),'equal,',len(H)-1,'lines')
