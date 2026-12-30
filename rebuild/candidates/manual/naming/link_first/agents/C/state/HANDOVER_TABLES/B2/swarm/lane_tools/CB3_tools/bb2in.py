# bb2in.py: new texts of C_BASEDTOR_2 -> in/C_BASEDTOR_2/new/<row>.cpp, patches p/<row>.<EDIT>.patch, EDITS.tsv
import os,sys,re,difflib
L=os.environ['L']; KK=sys.argv[1]; I=L+'/in/'+KK; FR='004016b0 00402510 00409730 0049dd50 004fbde0 00506d40 006f92a0 009b08c0 00a3a410 004473a0 00560d00 006f9f90'.split(); sys.path[:0]=[os.environ['LT']+'/naming_batch']; import census_pairs as CP; ent=CP.catalog('.'); os.makedirs(I+'/new',exist_ok=True); os.makedirs(I+'/p',exist_ok=True)
H='#include "engine/CBaseClassNonCopyable.h"\n'; D='CBaseClassNonCopyable::~CBaseClassNonCopyable();'; E=['row\tedit\tfile']; T={}
def rd(a): return open('rebuild/src/compiled/'+ent[a]['Source'],encoding='latin-1',newline='').read()
def one(t,a,b):
    assert t.count(a)==1,(t.count(a),a); return t.replace(a,b)
for a,c in(('00af2360','struct CParticleUpdateParamCallback'),('00b8b600','struct CEnginePrimitiveRenderUtil'),('00b4b6c0','class CEnginePrimitiveManager2DParticleGroup'),('00bb1df0','class CParticleSimulationRenderData')):
    t=rd(a); t=one(t,c+' {',H+c+' : public CBaseClassNonCopyable {'); t=one(t,'void Dtor(); ',''); T[a]=('V_BASE',one(t,'this->Dtor();','this->'+D))
for a,c in(('00b0f3a0','CRandomAcceleration'),('00bbd480','CEngineSubPrimitiveParticleGroup')):
    t=rd(a); t=one(t,f'struct {c}\n',H+f'struct {c} : public CBaseClassNonCopyable\n'); t=re.sub(r'\n    void Destroy\(\);[^\n]*','',t); t=one(t,'    Destroy();','    '+D)
    # the head comment names addresses of another program
    v,f,ad,n=('0x0129FC08','0x00AF8620','0x00B0F3A0','NParticleEngine::CRandomAcceleration') if a=='00b0f3a0' else ('0x012A5BB0','0x00BEB550','0x00BBD480',c)
    i=t.index(H); t=f"// {n}::`scalar deleting destructor'(unsigned int flags) -- run the base destructor, then free the object when bit 0 of flags is set\n// Retail: Fable.exe (TLC, VC7.1) @ {ad}, slot 0 of the class table {v}. Callees: ~CBaseClassNonCopyable 0x0099A300, the class's operator delete {f}.\n"+t[i:]
    t=re.sub(r'(void FreeSelf\(\);) *// @0x4c73b0',lambda m:m[1]+f'                // {f}',t); assert '0x4c73b0' not in t and '0x838a00' not in t; T[a]=('V_BASE',t)
t=rd('00bb6cc0'); t=one(t,'class CEnginePrimitiveManagerWeatherMask { public:\n    void* vftable;\n};\n\nvoid __fastcall CEnginePrimitiveManagerWeatherMask_dtor(CEnginePrimitiveManagerWeatherMask* mask);\n',H+'class CEnginePrimitiveManagerWeatherMask : public CBaseClassNonCopyable {\n    friend void* __fastcall CEnginePrimitiveManagerWeatherMask_scalar_deleting_destructor(CEnginePrimitiveManagerWeatherMask* mask, int edx_unused, unsigned int flags);   // the base destructor is protected\n};\n\n')
T['00bb6cc0']=('V_BASE',one(t,'    CEnginePrimitiveManagerWeatherMask_dtor(mask);','    mask->'+D))
DEL='    static void __fastcall operator delete(void* object);   // 0x00BEB550\n'; t=rd('00bace50'); T['00bace50']=('V_OPDELETE',one(t,'public:\n    CEngineSubPrimitiveBase(','public:\n'+DEL+'    CEngineSubPrimitiveBase('))
S='../src/compiled/'
def thin(a,dn,w,v,src,call,ctor): T[a]=('V_THIN',f"// {dn}::`scalar deleting destructor'(unsigned int flags) -- run the destructor, then free the object when bit 0 of flags is set\n// Leaf: {w}\n// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}.\n// Identity: slot 0 of the class table {v} in Fable.exe, whose type descriptor names {dn}; the name is in {src}. It calls {call}.\n// Unit (Option S): the compiler generates this function beside the class table and it has no text of its own. The unit of the constructor\n//   0x{ctor.upper()} emits it.\n#include \"{S}{ent[ctor]['Source']}\"\n")
thin('00bb1760','CEngineSubPrimitive2DSprite','??_GCEngineSubPrimitive2DSprite@@UAEPAXI@Z','0x012A5438','@1','0x0099A300 and 0x00BEB550','00bace50')
thin('00a46420','C3DSkeletalMorphParameter','??_GC3DSkeletalMorphParameter@@UAEPAXI@Z','0x0129D490','@2','0x00A45D20, 0x0099A300 and 0x00BFE9BC','00a44d80')
def pdbs(w): return ', '.join(n for n,f in(('Ego_r.pdb','egor_pdb_names'),('FableWin.pdb','fablewin_pdb_names'),('Ego_d.pdb','egod_carved_names')) if any(w in l for l in open(f'ghidra_out/{f}.tsv',encoding='latin-1')))
for a,k in(('00bb1760','@1'),('00a46420','@2')): w=re.search(r'Leaf: (\S+)',T[a][1])[1]; g=pdbs(w); T[a]=(T[a][0],T[a][1].replace('is in '+k,'is in '+g)); print(a,g)
t=rd('004016b0'); i=t.index('class CDiskFileWin32 {'); j=t.index('void* __fastcall CDiskFileWin32_scalar')
t="""// CDiskFileWin32::`scalar deleting destructor'(unsigned int flags) -- run the destructor, then free the object when bit 0 of flags is set
// Retail: Fable.exe (TLC, VC7.1) @ 0x004016B0, 51 bytes, slot 0 of the class table 0x0122D06C. Callees: CDiskFileWin32::Close 0x0099A920, ~CWideString 0x0099B510,
//   ~CBaseClassNonCopyable 0x0099A300, operator delete 0x00BFE9BC.
// Shape: the inline ~CDiskFileWin32 of engine/CDiskFileWin32.h is expanded here: store the class table, Close(), destroy Pathname (+0x18), run the base destructor
//   (~CAFile is implicit and has no code of its own). `flags` is tested after it. `edx` is the unused second register of __fastcall, so `flags` stands on the stack.
// Name: retail's is ??_GCDiskFileWin32@@UAEPAXI@Z; the row keeps its name until every copy of that function in the landed objects is equal.
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CDISKFILEWIN32
#include "engine/CDiskFileWin32.h"
void operator delete(void*);

"""+t[j:]
i=t.index('{\n    (void)edx;'); t=t[:i]+"""{
    (void)edx;
    win32->CDiskFileWin32::~CDiskFileWin32();
    // Bit 0: the caller used `delete`, so release the storage as well.
    if (flags & 1) {
        operator delete(win32);
    }
    return win32;
}
"""; T['004016b0']=('V_FILEHEADER',t)
for a in('00402510','00409730','004fbde0','006f92a0','009b08c0','00a3a410','004473a0','00560d00','006f9f90'):
    t=rd(a); u=re.sub(r'(?m)^#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY[^\n]*\n','',t); assert u!=t; T[a]=('V_FILEDTOR',u)
for a in('0049dd50','00506d40'):
    t=rd(a); i=t.index('#include <stddef.h>'); j=t.index('class CWorld { public:' if a=='0049dd50' else 'class CASuspendableProcess;'); p=t[i:j]
    if a=='00506d40': m=re.search(r'namespace NResourceDirectoryNames \{\n.*?\n\}\n',p,re.S)[0]; x=m+'\n'
    else: x=''
    u=t[j:]
    if a=='00506d40': k=u.index('class CCharStringData;'); k2=u.index('struct CKeyPairCompareLess'); u=u[k2:]
    else: u=one(u,'FILE_ACCESS_WRITE','FILE_ACCESS_CREATE')
    q='#define FABLE_RETAIL_CAFILE_COPYFILE\n' if a=='0049dd50' else ''
    T[a]=('V_FILEHEADER',t[:i]+'#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CWIDESTRING\n#define FABLE_RETAIL_CAFILE\n'+q+'#define FABLE_RETAIL_CDISKFILEWIN32\n#include "fable_string.h"\n#include "engine/CDiskFileWin32.h"\n'+x+u)
T['009a0b00']=('V_FONTBANK',"""// CFontBank::~CFontBank() -- store the class table, destroy the bank name string (+8), run the base destructor
// Leaf: ??1CFontBank@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009A0B00. It stores 0x0129AB38, the class table whose type descriptor names CFontBank, calls ~CCharString 0x0099EAE0 and goes on
//   to ~CBaseClassNonCopyable 0x0099A300. The destructors of the derived classes CStreamingFontBank and CStaticFontBank call it.
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_BASE
#include "engine/CFontBank.h"

CFontBank::~CFontBank()
{
}
""")
T['00bb1760']=(T['00bb1760'][0],T['00bb1760'][1].replace('#include','#pragma optimize("s", on)   // as before: 28 bytes, the tests of `flags` and of the pointer in the short form\n#include',1))
u=rd('00a45d20'); u=one(u,'// CCountedPointer<CUnprovenPointee_00a45d20>::~CCountedPointer() --','// CCountedPointer<C3DSkeletalMorphParameter::CShared>::~CCountedPointer() --'); u=one(u,'// Leaf: ??1?$CCountedPointer@VCUnprovenPointee_00a45d20@@@@QAE@XZ','// Leaf: ??1?$CCountedPointer@VCShared@C3DSkeletalMorphParameter@@@@QAE@XZ')
u=one(u,'// T unresolved: no typed caller with PDB evidence names the pointee, so a stand-in pointee class carries it (CUnproven<Kind>_<addr>, EXTRA_RULES 2026-10-28).\n','// Name: FableWin.pdb. Caller: the deleting destructor of C3DSkeletalMorphParameter 0x00A46420 (slot 0 of the class table 0x0129D490) destroys the member at\n//   +0x0C with it, and that member is a CCountedPointer<C3DSkeletalMorphParameter::CShared> in Ego_r.pdb.\n')
u=one(u,'#include "engine/CCountedPointer.h"\nclass CUnprovenPointee_00a45d20;\n','#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30\n#define FABLE_RETAIL_C3DSKELETALMORPHPARAMETER_CSHARED\n#include "fable_string.h"\n#include "engine/C3DSkeletalMorph.h"   // the pointee class; includes engine/CCountedPointer.h\n'); u=one(u,'CCountedPointer<CUnprovenPointee_00a45d20>::','CCountedPointer<C3DSkeletalMorphParameter::CShared>::'); T['00a45d20']=('V_POINTEE',u)
# comments that say something else than the text now does
def cm(a,x,y): T[a]=(T[a][0],one(T[a][1],x,y))
cm('00402510','(~CAFile and ~list<CStringParserCommentBoundaries> declaration-only,','(~CAFile too, 0x00401620; ~list<CStringParserCommentBoundaries> declaration-only,')
cm('0049dd50','~CAFile 0x0099A300 (manifest label "CBase").','then ~CBaseClassNonCopyable 0x0099A300 (~CAFile is implicit and expanded).')
cm('00506d40','~CAFile 0x0099A300).','~CBaseClassNonCopyable 0x0099A300; ~CAFile is implicit and expanded).')
cm('004016b0','(~CAFile is implicit and has no code of its own)','(~CAFile is implicit and expanded; its own function is 0x00401620)')
T={a:v for a,v in T.items() if a not in('009a0b00','00bb1760','00bace50') and (a in FR)==(KK=='C_CAFILE_1')}
for a,(e,u) in sorted(T.items()):
    t=rd(a); s='rebuild/src/compiled/'+ent[a]['Source']; open(f'{I}/new/{a}.cpp','w',encoding='latin-1',newline='').write(u)
    d=''.join(x if x.endswith('\n') else x+'\n\\ No newline at end of file\n' for x in difflib.unified_diff(t.splitlines(1),u.splitlines(1),'a/'+s,'b/'+s)); p=f'{I}/p/{a}.{e}.patch'; open(p,'w',encoding='latin-1',newline='').write(d); E.append(f'{a}\t{e}\t{p}')
open(I+'/EDITS.tsv','w').write('\n'.join(E)+'\n'); open(I+'/rows.txt','w').write('row\n'+'\n'.join(sorted(T))+'\n'); print(len(T),'rows')

# HAND.tsv: called names that change in the own function (or its own name), read from both objects; run again after bbtest.sh made the objects
import decl_check as DC
self_={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv').read().splitlines() if l.count('\t')}; Hd=['owner\told\tnew\ttarget']; Kt=['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']
import struct
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; S_=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
def rv(v):
    for _,vs,va,rs,rp in S_:
        if va<=v-0x400000<va+max(vs,rs): return v-0x400000-va+rp
def secs(p):
    s,y=DC.read(p); return {y_:(bytes(s[i]['raw']),[(o,t_,y[j]['name']) for o,j,t_ in s[i]['rel']]) for k,i in DC._key(s).items() if k[1].startswith('.text') for y_ in [k[2]]}
for a in sorted(T):
    h,q=f'{L}/nv/f_{a}.obj',f'{L}/nv/bb_{a}.obj'
    if not(os.path.exists(h) and os.path.exists(q)): continue
    A,B=secs(h),secs(q); lf=re.search(r'(?m)^// Leaf: (\S+)',T[a][1]); new=lf[1] if lf else None; oldl=self_.get(a); 
    def pick(X,n): 
        c=[k for k in X if isinstance(k,str) and n and (k==n or k.startswith(n))]; return c[0] if c else None
    nn=pick(B,new) or pick(B,oldl); on=pick(A,nn) or pick(A,oldl) 
    if not on:
        va=int(a,16); c=[k for k in A if isinstance(k,str) and len(A[k][1])==len(B[nn][1]) and len(A[k][0].rstrip(b'\x90'))==len(B[nn][0].rstrip(b'\x90'))]; on=c[0]
    if on!=nn: Hd.append(f'{a}\t{on}\t{nn}\t{a}'); Kt.append(f'{a}\tBASEDTOR\tself\tself\thand_port\t{nn}\t{a}\t')
    for (o1,t1,x),(o2,t2,y_) in zip(A[on][1],B[nn][1]):
        if x!=y_:
            b=d[rv(int(a,16)+o1):][:4]; v=struct.unpack('<I',b)[0]; tg=v if t1==6 else (int(a,16)+o1+4+v)&0xffffffff; Hd.append(f'{a}\t{x}\t{y_}\t{tg:08x}')
open(I+'/HAND.tsv','w').write('\n'.join(dict.fromkeys(Hd))+'\n'); open(I+'/KIT.tsv','w').write('\n'.join(Kt)+'\n'); open(I+'/MODEL.tsv','w').write(open(I+'/rows.txt').read()); open(I+'/NOTAPPLIED.tsv','w').write('')
print(open(I+'/HAND.tsv').read()); print(open(I+'/KIT.tsv').read())
