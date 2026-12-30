"""edit.py: lanes/CD2/in/C_NMIX_24 from nm24/in_accepted (never changed) plus what was decided or landed afterwards. Everything else stays letter for letter"""
import os,shutil,hashlib,glob,re,json
S='SCRATCH/'; L=S+'lanes/CD2/'; X=L+'nm24/'; A=X+'in_accepted/'; I=L+'in/C_NMIX_24/'; T=X+'ov/t/'
rd=lambda p:open(p,encoding='utf-8',newline='').read()
def w(p,t): open(p,'w',encoding='utf-8',newline='').write(t)
def cp(a,b): os.makedirs(os.path.dirname(b),exist_ok=True); w(b,rd(a))
for d in('src','tests','hdr'):
    shutil.rmtree(I+d,1); os.makedirs(I+d); [cp(f,I+d+'/'+os.path.basename(f)) for f in glob.glob((X+'hdr_laid' if d=='hdr' else A+d)+'/*')]
for f in sorted(os.listdir(A)):
    if os.path.isfile(A+f): cp(A+f,I+f)
def ed(p,*r):
    t=rd(p)
    for a,b in r: assert t.count(a)==1,(p,a,t.count(a)); t=t.replace(a,b)
    w(p,t)
def ins(a,l):      # a line behind // Leaf:
    t=rd(I+'src/%s.cpp'%a).split('\n'); k=[i for i,x in enumerate(t) if x.startswith('// Leaf:')]; assert len(k)==1; t.insert(k[0]+1,l); w(I+'src/%s.cpp'%a,'\n'.join(t))
# headers that have landed with another kit meanwhile go out (CTCSoundAtmosphere.h of C_NTEXT_1)
n=lambda p:open(p,'rb').read().replace(b'\r\n',b'\n'); gone=[]
for f in sorted(os.listdir(I+'hdr')):
    p=T+'rebuild/include/engine/'+f
    if os.path.exists(p) and n(p)==n(I+'hdr/'+f): os.remove(I+'hdr/'+f); gone.append(f)
for f in('NEW','HDRPATH'): w(I+f,''.join(l+'\n' for l in rd(I+f).split('\n') if l and not any(g in l for g in gone)))
# flags lines (YES of 29 Dec 17:29)
F='00f3b970 00f3ba70 00f3cf50 00f3d200 00f3d830 00f3d980 00f3ea50 00f3f3a0 00f3f5a0 00f3f820 00f3f890'.split()
for a in F: ins(a,'// Flags: /Gr /GS /d2inlT70')
ins('00ae3920','// Flags: /Gr'); ed(I+'src/00ae81f0.cpp',('// Flags: /Gr\n',''))
# new pragmas guarded
def g(a,l): ed(I+'src/%s.cpp'%a,(l,'#ifdef _MSC_VER\n'+l+'\n#endif'))
s='#pragma optimize("s", on)   // '
g('007b9f60',s+'for the deleting destructor of the pointer that VC7.1 writes at the end of the unit: its home 0x0065D7BA is size code')
for a in('008686e0','008687a0'): g(a,s+'the unused copies of 0x004292C0 and 0x005BA9BE at the end of the unit are size code, as their homes')
g('0065f056','#pragma optimize("", on)\n#pragma optimize("t", on)   // the unused copies of 0x0050C060 and 0x0050F890 at the end of the unit are speed code, as their homes')
# 00717f90: the mode for the deleting destructor caught the own function too (alignment 1; Fable.exe has it at a multiple of 16 behind 0xCC)
t=rd(I+'src/00717f90.cpp'); k=t.index('class CThingObject;\n'); w(I+'src/00717f90.cpp',t[:k]+'''class CThingObject;
// Fidelity: scaffolding, not retail. VC7.1 writes the pointer's deleting destructor in the mode that stands behind the constructor: its home 0x0065D7BA is
// size code, while this constructor is speed code at a multiple of 16. The header engine/CIntelligentPointer_SizeDeletingDtor.h would make both size code.
template<> inline CIntelligentPointer<CThingObject>::CIntelligentPointer() {}
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template CIntelligentPointer<CThingObject>::CIntelligentPointer();
''')
# 00ae3920: the test that C_NCURE_18 landed, with the kit's additions
cp(X+'own/00ae3920_test.cpp',I+'tests/00ae3920.cpp')
cp(X+'own/0065d795.cpp',I+'src/0065d795.cpp')
for a in('0090c2d0','00969470'): ed(I+'src/%s.cpp'%a,('GetTC(&member)','GetTC(TCI_VILLAGE_MEMBER, &member)'))      # GetTC<CTCVillageMember> leaves no unused copy that differs from its home 0x00660DD8
if 1:      # 00ae80f0 joins: only a copy of its object still named CArray<C3DVertexBlend2>'s copy constructor at 0x00AE5D80
    cp(X+'own/00ae80f0.cpp',I+'src/00ae80f0.cpp'); r=sorted(rd(I+'rows.txt').split()+['00ae80f0']); w(I+'rows.txt',chr(10).join(r)+chr(10))
    t=rd(I+'HAND.tsv').split(chr(10)); l=[x for x in t if x.startswith('00ae7530\t??0?$CArray@')]; assert len(l)==1; t.insert(t.index(l[0])+1,l[0].replace('00ae7530','00ae80f0',1)); w(I+'HAND.tsv',chr(10).join(t))
    m=rd(I+'MODEL.tsv').split(chr(10)); w(I+'MODEL.tsv',chr(10).join(m[:1]+sorted([x for x in m[1:] if x]+['00ae80f0']))+chr(10))
    nm=rd(I+'names.txt').split(chr(10)); w(I+'names.txt',chr(10).join(sorted([x for x in nm if x]+['00ae80f0=?reserve@?$vector@VC3DGroup2@@V?$allocator@VC3DGroup2@@@std@@@std@@QAEXI@Z']))+chr(10))
    cp(X+'own/00ae80f0_test.cpp',I+'tests/00ae80f0.cpp')
#EDITS
# the full ?A0x numbers: old ones of HEAD's census names, new ones of the objects at hand (own/anon.json, written by anon.py)
if os.path.exists(X+'own/anon.json'):
    J=json.load(open(X+'own/anon.json')); L_=rd(I+'HAND.tsv').split('\n')
    for i,l in enumerate(L_):
        q=l.split('\t')
        if len(q)>3 and q[0] in J['new'] and q[0]==q[3]: q[1]=q[1].replace('?A0x@','?A0x%s@'%J['old'].get(q[0],'')); q[2]=q[2].replace('?A0x@','?A0x%s@'%J['new'][q[0]]); L_[i]='\t'.join(q)
        elif len(q)>3 and q[0] in J['refs'] and re.search(r'\?A0x[0-9a-f]{8}',q[2]): q[2]=re.sub(r'\?A0x[0-9a-f]{8}','?A0x'+J['refs'][q[0]],q[2]); L_[i]='\t'.join(q)
    w(I+'HAND.tsv','\n'.join(L_))
    for a,h in J['new'].items():
        t=rd(I+'src/%s.cpp'%a).split('\n'); k=[i for i,x in enumerate(t) if x.startswith('// Leaf:')][0]; t[k]=t[k].replace('?A0x@','?A0x%s@'%h); w(I+'src/%s.cpp'%a,'\n'.join(t))
for f in('NOHOME_BOOK.lines','RESIDUAL_ADD.txt','EXPECTED_ADD.tsv','DIFFCOPY_OK.txt','TABLE_ADD.tsv'):
    if os.path.exists(X+'own/'+f):
        if f=='NOHOME_BOOK.lines': w(I+'NOHOME_BOOK.tsv','symbol\tshape\tsource\tnote\n'+rd(X+'own/'+f)); cp(X+'own/'+f,I+'NOHOME.add')
        else: cp(X+'own/'+f,I+f)
rows=rd(I+'rows.txt').split(); h=lambda p:hashlib.sha1(open(p,'rb').read()).hexdigest(); out=[]; B=[]
for f in sorted(os.listdir(I+'hdr')):
    p=T+'rebuild/include/engine/'+f
    if os.path.exists(p): B.append('/rebuild/include/engine/%s\t%s'%(f,h(p)))
for r in rows:
    s=glob.glob(T+'rebuild/src/compiled/%s/%s/*_%s.cpp'%(r[:2],r[2:4],r)); q=glob.glob(T+'rebuild/tests/%s/%s/*_%s_test.cpp'%(r[:2],r[2:4],r)); assert len(s)==1 and len(q)==1,(r,s,q); B.append(r+'\t'+h(s[0]))
    for d,z in(('src',s[0]),('tests',q[0])):
        f=I+d+'/%s.cpp'%r
        if os.path.exists(f) and n(f)==n(z): os.remove(f); out.append(d+' '+r)
w(I+'BASE.tsv','\n'.join(B)+'\n'); print(len(rows),'rows; headers landed elsewhere:',gone,'; out, equal to HEAD:',out,'src',len(os.listdir(I+'src')),'tests',len(os.listdir(I+'tests')),'hdr',len(os.listdir(I+'hdr')))
