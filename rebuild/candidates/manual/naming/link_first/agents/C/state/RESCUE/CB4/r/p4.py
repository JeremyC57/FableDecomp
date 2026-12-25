import re,glob
W='/tmp/claude-0/s/912842151751/scratchpad/'; I=W+'lanes/CB4/in/O_P4/'; T=W+'wt_cb4_t/rebuild/'
def hd(n): return open(T+'include/engine/%s.h'%n).read()
def wr(n,t): open(I+'hdr/%s.h'%n,'w').write(t)
def one(t,a,b): assert t.count(a)==1,(a,t.count(a)); return t.replace(a,b)
# CShaderConstantRange: inline bodies
t=hd('CShaderConstantRange'); n0=[i for i,l in enumerate(t.split('\n'),1) if 'FABLE_STATIC_ASSERT(' in l]; print('assert line',n0)
t=one(t,'''    CShaderConstantRange();                                              // ??0CShaderConstantRange@@QAE@XZ
    CShaderConstantRange(long offset, unsigned long count);              // ??0CShaderConstantRange@@QAE@JK@Z
''','''#ifdef FABLE_RETAIL_CSHADERCONSTANTRANGE_CTORS_INLINE
    // Opt-in (rows 0x00BDAFF0, 0x00BDB080, 0x00BDB260, 0x00BDB400): both constructors are expanded there. Bodies only.
    CShaderConstantRange() : Offset(0), Count(0) { }
    CShaderConstantRange(long offset, unsigned long count) : Offset(offset), Count(count) { }
#else
    CShaderConstantRange();                                              // ??0CShaderConstantRange@@QAE@XZ
    CShaderConstantRange(long offset, unsigned long count);              // ??0CShaderConstantRange@@QAE@JK@Z
#endif
''')
t=one(t,'''    CShaderConstantRange& operator=(const CShaderConstantRange& other);  // ??4CShaderConstantRange@@QAEAAV0@ABV0@@Z
''','''#ifndef FABLE_RETAIL_CSHADERCONSTANTRANGE_CTORS_INLINE   // the same rows expand the assignment: the implicit one, Offset and Count
    CShaderConstantRange& operator=(const CShaderConstantRange& other);  // ??4CShaderConstantRange@@QAEAAV0@ABV0@@Z
#endif
''')
t=one(t,'FABLE_STATIC_ASSERT(sizeof(CShaderConstantRange) == 0xc);','FABLE_STATIC_ASSERT_AT(%d, sizeof(CShaderConstantRange) == 0xc);'%n0[0]); wr('CShaderConstantRange',t)
# layout setters
t=hd('CVertexShaderConstantLayout')
S=['User','LightSize','LightArray','LightAttenuations','LightGlobals','BoneMatrices','ShadowedSpotlightFalloffTransform','ShadowedSpotlightAttenuation','ShadowedSpotlightColour']
i=t.index('    void SetReserved(const CShaderConstantRange&);'); j=t.index('    void SetReservedPresets('); b=t[i:j]; c=b
for s in S:
    ty='unsigned long' if s=='LightSize' else 'const CShaderConstantRange&'; v='size' if s=='LightSize' else 'range'
    c=one(c,'    void Set%s(%s);\n'%(s,ty),'    void Set%s(%s %s) { %s = %s; }\n'%(s,ty,v,s,v))
t=t[:i]+'#ifdef FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT_SETTERS_INLINE\n    // Opt-in (rows 0x00BDAFF0, 0x00BDB080, 0x00BDB260, 0x00BDB400): the setters that the derived constructors expand. Bodies only.\n'+c+'#else\n'+b+'#endif\n'+t[j:]; wr('CVertexShaderConstantLayout',t)
# derived classes: RTTI bases, implicit destructors
for n,base in (('Basic',None),('Lights','Basic'),('LightsBones','Lights'),('Particles','Lights'),('RepeatedMesh','Basic')):
    C='CEngineVSConstantLayout'+n; t=hd(C); L0=t.split('\n')
    m='class %s : public CVertexShaderConstantLayout {\n'%C; d=[l for l in L0 if l.startswith('    virtual ~%s();'%C)][0]+'\n'
    t=re.sub(r'FABLE_STATIC_ASSERT\((.*)\);',lambda k:'FABLE_STATIC_ASSERT_AT(%d, %s);'%(open(T+'include/engine/%s.h'%C).read()[:k.start()].count('\n')+1,k[1]),t)
    if base:
        t=one(t,m,'''#ifdef FABLE_RETAIL_CENGINEVSCONSTANTLAYOUT_BASES
// Opt-in (rows 0x00BDAFF0, 0x00BDB080, 0x00BDB260, 0x00BDB400): the direct base that the type descriptor in Fable.exe names; its constructor is the one that is called.
#ifndef FABLE_RETAIL_CENGINEVSCONSTANTLAYOUT%s
#define FABLE_RETAIL_CENGINEVSCONSTANTLAYOUT%s
#endif
#include "engine/CEngineVSConstantLayout%s.h"
class %s : public CEngineVSConstantLayout%s {
#else
%s#endif
'''%(base.upper(),base.upper(),base,C,base,m))
    t=one(t,d,'''#ifndef FABLE_RETAIL_CENGINEVSCONSTANTLAYOUT_BASES   // implicit in retail: no class table is stored, the deleting destructor calls %s
%s#endif
'''%('0x00B3EB90, which calls' if n=='RepeatedMesh' else 'the base destructor 0x0098D710',d) if n!='RepeatedMesh' else '''#ifndef FABLE_RETAIL_CENGINEVSCONSTANTLAYOUT_BASES   // implicit in retail: 0x00B3EB90 stores no class table
%s#endif
'''%d); wr(C,t)
SW='''#define FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT
#define FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT_SETTERS_INLINE
#define FABLE_RETAIL_CSHADERCONSTANTRANGE_IMPLICIT_COPY
#define FABLE_RETAIL_CSHADERCONSTANTRANGE_CTORS_INLINE
#define FABLE_RETAIL_CENGINEVSCONSTANTLAYOUT_BASES
#define FABLE_RETAIL_CENGINEVSCONSTANTLAYOUT%s
#include "engine/CEngineVSConstantLayout%s.h"

'''
B={'00bdaff0':('Particles','    SetUser(CShaderConstantRange(0x26, 0x3a));\n','0x012A7CC8','CEngineVSConstantLayoutLights 0x00BDB400','00bdb060'),
'00bdb080':('RepeatedMesh','''    LightingResults = CShaderConstantRange(0x33, 0x10);
    MainLightLightingResults = CShaderConstantRange(0x43, 0x10);
    ObjectMatricies = CShaderConstantRange(0x13, 0x10);
    ObjectOffsets = CShaderConstantRange(0x23, 0x10);
    SetUser(CShaderConstantRange(0x53, 0xd));
''','0x012A7CE4','CEngineVSConstantLayoutBasic 0x00BDBB70','00bdb220'),
'00bdb260':('LightsBones','    SetBoneMatrices(CShaderConstantRange(0x26, 0x36));\n    SetUser(CShaderConstantRange(0x5c, 4));\n','0x012A7D04','CEngineVSConstantLayoutLights 0x00BDB400','00bdb310'),
'00bdb400':('Lights','''    SetShadowedSpotlightFalloffTransform(CShaderConstantRange(0xf, 3));
    SetShadowedSpotlightAttenuation(CShaderConstantRange(0x24, 1));
    SetShadowedSpotlightColour(CShaderConstantRange(0x25, 1));
    SetLightArray(CShaderConstantRange(0x13, 0xc));
    SetLightAttenuations(CShaderConstantRange(0x1f, 4));
    SetLightGlobals(CShaderConstantRange(0x23, 1));
    SetLightSize(2);
    SetUser(CShaderConstantRange(0x26, 0x3a));
''','0x012A7D24','CEngineVSConstantLayoutBasic 0x00BDBB70','00bdb5a0')}
nm=[]
def path(a): return glob.glob(T+'src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0].split('/rebuild/')[1]
def thin(a,leaf,first,unit,why): 
    open(I+'src/%s.cpp'%a,'w').write('%s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s.\n// TU: %s 0x%s, included below with no code of its own (Option S).\n#include "../%s"\n'%(first,leaf,a.upper(),why,unit.upper(),path(unit)))
for a,(n,body,tab,call,g) in B.items():
    C='CEngineVSConstantLayout'+n; old=open(T.replace('/rebuild/','/')+'rebuild/'+path(a)).read().split('\n')
    top=[l for l in old if l.startswith('//')][:1]
    open(I+'src/%s.cpp'%a,'w').write('// %s::%s() -- run the base constructor, then name the registers this layout uses\n// Leaf: ??0%s@@QAE@XZ\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s. Name: Ego_r.pdb and FableWin.pdb. Class table %s; the base is the one of the type descriptor.\n// Callees: %s, CBaseClass 0x0099A2D0 and ~CBaseClass 0x0099A2E0 for each temporary range.\n'%(C,C,C,a.upper(),tab,call)+SW%(n.upper(),n)+'%s::%s()\n{\n%s}\n'%(C,C,body))
    thin(g,'??_G%s@@UAEPAXI@Z'%C,"// %s::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table %s: run the destructor, then free the object when flag bit 0 is set"%(C,tab),a,'VC7.1 writes it beside the class table, in the unit of the constructor'); nm.append((g,'??_G%s@@UAEPAXI@Z'%C))
thin('00b3eb90','??1CEngineVSConstantLayoutRepeatedMesh@@UAE@XZ','// CEngineVSConstantLayoutRepeatedMesh::~CEngineVSConstantLayoutRepeatedMesh() -- the compiler\'s own destructor: the four ranges +0x170 to +0x14C, then the base destructor 0x0098D710','00bdb080','VC7.1 writes it for the deleting destructor 0x00BDB220, in the unit of the constructor'); nm.append(('00b3eb90','??1CEngineVSConstantLayoutRepeatedMesh@@UAE@XZ'))
open(I+'names.txt','w').write(''.join('%s=%s\n'%q for q in nm))
