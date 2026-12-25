import re,glob,sys
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4/'; H=L+'in/O_SHADER/hdr/'; O=L+'in/O_SHADER/src/'; R=S+'/wt_coord/rebuild/include/engine/'
def pin(t0,t):   # asserts of the old text keep their old line numbers
    old=[i+1 for i,l in enumerate(t0.split('\n')) if re.match(r'\s*FABLE_STATIC_ASSERT\(',l)]; it=iter(old)
    return re.sub(r'(?m)^(\s*)FABLE_STATIC_ASSERT\(',lambda m:f'{m[1]}FABLE_STATIC_ASSERT_AT({next(it)}, ',t)
def ed(h,P):
    t0=open(R+h).read().replace('\r\n','\n'); t=t0
    for a,b in P: assert t.count(a)==1,(h,a[:60],t.count(a)); t=t.replace(a,b)
    open(H+h,'w').write(pin(t0,t))
for C,UP,cto,ctn,ad,dc,dva in(('CVertexShader','CVERTEXSHADER','const CArray<unsigned long>& code, const _D3DVERTEXELEMENT9* declaration, const CCharString& name, const CCharString& constantLayout','0x00A63020, Ego_r.pdb 0x00BCEE30 ??0CVertexShader@@AAE@ABV?$CArray@K@@PBU_D3DVERTEXELEMENT9@@ABVCCharString@@2@Z','0x009BE1E0','0x009C1AE0','x'),
 ('CPixelShader','CPIXELSHADER','IDirect3DPixelShader9* shader, const CArray<long>& constIndices, const CCharString& name','0x00A5ECB0, Ego_r.pdb 0x00BCF8A0 ??0CPixelShader@@AAE@PAUIDirect3DPixelShader9@@ABV?$CArray@J@@ABVCCharString@@@Z','0x00987E20','0x0098C3D0','x')):
    V=C=='CVertexShader'; fr='class CShaderResource' if V else 'class CShaderRenderManager'
    P=[(f"private:\n    virtual unsigned long CountReferences();     ",f"""private:
#ifdef FABLE_RETAIL_{UP}_CREATE_CTOR
    // Opt-in: the private creating constructor ({ctn}). Declaration only.
    {C}({cto});
    friend {fr};
#endif
    virtual unsigned long CountReferences();     """),
    (f"    virtual ~{C}()       ",f"""#ifdef FABLE_RETAIL_{UP}_DTOR_DECL
    // Opt-in (row {ad}): the destructor declared only; the row defines it.
    virtual ~{C}();
#elif defined(FABLE_RETAIL_{UP}_DTOR_LOCAL_COPY)
    // Opt-in: the same release through a local copy of Data. Always expanded, so the unit's deleting destructor equals its home {dc}.
    FABLE_FORCEINLINE virtual ~{C}()
    {{
        {C}Data* data = Data;
        if (data) {{
            if (--data->ReferenceCount == 0)
                delete data;
        }}
    }}
#else
    virtual ~{C}()       """),
    (f"            Data->Release();\n    }}\n#ifndef FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE","            Data->Release();\n    }\n#endif\n#ifndef FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE")]
    if V:
        P+=[("class CVertexShaderData {\n","""#ifdef FABLE_RETAIL_CVERTEXSHADERDATA
// Opt-in (row 0x00A63020): RTTI .?AVCVertexShaderData@@ : CBaseClassNonCopyable : CBaseClass; same layout (the base has no members).
#include "engine/CBaseClassNonCopyable.h"
class CVertexShaderData : public CBaseClassNonCopyable {
#else
class CVertexShaderData {
#endif
"""),
        ("private:\n    void AddReference() { ++ReferenceCount; }                            // ?AddReference@CVertexShaderData","""private:
#ifdef FABLE_RETAIL_CVERTEXSHADERDATA
    // Ego_r.pdb 0x00BCEDD0 ??0CVertexShaderData@@AAE@PAUIDirect3DVertexDeclaration9@@PAUIDirect3DVertexShader9@@PBU_D3DVERTEXELEMENT9@@ABVCCharString@@3@Z,
    // expanded by retail in 0x00A63020; the two names are not stored.
#ifdef FABLE_RETAIL_CVERTEXSHADERDATA_CTOR_DECL
    CVertexShaderData(IDirect3DVertexDeclaration9* declaration, IDirect3DVertexShader9* shader, const _D3DVERTEXELEMENT9* format, const CCharString& name, const CCharString& constantLayout);   // 0x00A62FC0
#else
    CVertexShaderData(IDirect3DVertexDeclaration9* declaration, IDirect3DVertexShader9* shader, const _D3DVERTEXELEMENT9* format, const CCharString&, const CCharString&)
        : VertexDeclaration(declaration), VertexShader(shader), FormatDecl(const_cast<_D3DVERTEXELEMENT9*>(format)), ReferenceCount(1) { }
#endif
#endif
    void AddReference() { ++ReferenceCount; }                            // ?AddReference@CVertexShaderData""")]
    else:
        P+=[("private:\n    void AddReference() { ++ReferenceCount; }                            // ?AddReference@CPixelShaderData","""private:
#ifdef FABLE_RETAIL_CPIXELSHADER_CREATE_CTOR
    // Ego_r.pdb 0x00BCF820 ??0CPixelShaderData@@AAE@PAUIDirect3DPixelShader9@@ABV?$CArray@J@@ABVCCharString@@@Z. Declaration only.
    CPixelShaderData(IDirect3DPixelShader9* shader, const CArray<long>& constIndices, const CCharString& name);   // 0x00A5EC40
#endif
    void AddReference() { ++ReferenceCount; }                            // ?AddReference@CPixelShaderData""")]
    D=C+'Data'; du=UP+'DATA'
    cx=next(l for l in open(R+C+'.h').read().replace('\r\n','\n').split('\n') if l.startswith(f'    {C}();'))
    P+=[(cx+'\n',f'''#ifdef FABLE_RETAIL_{UP}_CTOR_INLINE
    {C}() : Data(0) {{ }}                                       // Opt-in: expanded where retail expands it
#else
'''+cx+'\n#endif\n')]
    P+=[(f"    friend class {C};\n",f"""    friend class {C};
#ifdef FABLE_RETAIL_{du}_DTOR_BODY
    FABLE_FORCEINLINE virtual ~{D}();                             // the body stands below
#else
"""),(f"FABLE_STATIC_ASSERT(sizeof({D}) == 0x14);\n",f"""FABLE_STATIC_ASSERT(sizeof({D}) == 0x14);
#ifdef FABLE_RETAIL_{du}_DTOR_BODY
// Opt-in: the destructor as retail expands it in the deleting destructor {'0x00A630D0' if V else '0x00A5ED00'}, so that a unit which writes the class table writes the same copy of it.
// IUnknown is the interface of engine/Direct3DSurface9.h; Release is its slot 2.
#include "engine/Direct3DSurface9.h"
"""+("""struct IDirect3DVertexDeclaration9 : public IUnknown { };
struct IDirect3DVertexShader9 : public IUnknown { };
FABLE_FORCEINLINE CVertexShaderData::~CVertexShaderData()
{
    if (VertexShader)
        VertexShader->Release();
    if (VertexDeclaration)
        VertexDeclaration->Release();
}
""" if V else """struct IDirect3DPixelShader9 : public IUnknown { };
void __cdecl operator delete[](void* block);                         // 0x00BFEB1C
FABLE_FORCEINLINE CPixelShaderData::~CPixelShaderData()
{
    if (PixelShader)
        PixelShader->Release();
    delete[] ConstIndices;
}
""")+"#endif\n")]
    t1=f"    virtual ~{D}();                                         // slot 0"
    x=open(R+C+'.h').read().replace('\r\n','\n'); l=next(l for l in x.split('\n') if l.startswith(f'    virtual ~{D}();')); P+=[(l+'\n',l+'\n#endif\n')]
    ed(C+'.h',P)
def cut(r,anchor,defs,inc,sub=(),body=None,hs=()):
    t=open(glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]).read().replace('\r\n','\n')
    head=t[:re.search(r'(?m)^(#|class |struct |namespace )',t).start()]
    for a,b in hs: assert a in head,(r,a); head=head.replace(a,b)
    b=body if body is not None else t[t.index('\n'+anchor)+1:]
    for x,y in sub: assert x in b,(r,x); b=b.replace(x,y)
    open(O+r+'.cpp','w').write(head+''.join(f'#define {d}\n' for d in defs)+''.join(f'#include "{i}"\n' for i in inc)+'\n'+b.rstrip()+'\n')
GD='FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE'
cut('00987d10','',[],['engine/CShaderBase.h'],body="""// Scaffolding, not retail: CShaderBase is abstract, so the unit destroys it through a derived class of its own. The implicit ??_G of that
// class names the base's class table, and with it VC7.1 writes the base's deleting destructor.
namespace {
class CAnyShader : public CShaderBase {
    virtual unsigned long CountReferences() { return 0; }
};
void* MakeOne()
{
    return new CAnyShader;
}
}""")
for r,C in(('00987e20','CPixelShader'),('009be1e0','CVertexShader')):
    cut(r,f'{C}::~{C}()',[f'FABLE_RETAIL_CVERTEXSHADER'][:1 if C[1]=='V' else 0]+[f'FABLE_RETAIL_{C.upper()}_DTOR_DECL',GD],[f'engine/{C}.h'],[(f'{C}Data* data = m_pData',f'{C}Data* data = Data'),('data->m_refCount','data->ReferenceCount')])
for r,C in(('0098c3d0','CPixelShader'),('009c1ae0','CVertexShader')):
    cut(r,'',[f'FABLE_RETAIL_CVERTEXSHADER'][:1 if C[1]=='V' else 0]+[f'FABLE_RETAIL_{C.upper()}_DTOR_LOCAL_COPY',GD],['fable_compiler.h',f'engine/{C}.h'],body=f"""namespace {{
void DestroyOne({C}* shader) {{ shader->{C}::~{C}(); }}   // scaffolding, not retail: the expanded destructor names the class table, so this unit writes it and ??_G
}}""")
cut('00a5ecb0','CPixelShader::CPixelShader(',['FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CPIXELSHADER_CREATE_CTOR','FABLE_RETAIL_CPIXELSHADER_DTOR_LOCAL_COPY',GD],['fable_compiler.h','fable_string.h','engine/CArray.h','engine/CPixelShader.h'])
cut('00a62fb0','CVertexShader::CVertexShader()',['FABLE_RETAIL_CVERTEXSHADER','FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_COPY',GD],['fable_compiler.h','engine/CVertexShader.h'])
for r in '00b38590 00b6cbd0 00ba8c70 00bb1900 00bc9a00 00bd7ef0'.split():
    t=open(L+f'tt/ls2/{r}.cpp').read()
    t=t.replace('#define FABLE_RETAIL_CVERTEXSHADER\n','#define FABLE_RETAIL_CVERTEXSHADER\n#define FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_COPY\n#define FABLE_RETAIL_CPIXELSHADER_DTOR_LOCAL_COPY\n',1).replace('#include "fable_string.h"\n','#include "fable_compiler.h"\n#include "fable_string.h"\n',1); u=re.sub(r'(?s)//[^\n]*|/\*.*?\*/','',t)
    if 'CPixelShader ' not in u and 'CPixelShader>' not in u: t=t.replace('#include "engine/CPixelShader.h"\n','').replace('#define FABLE_RETAIL_CPIXELSHADER_DTOR_LOCAL_COPY\n','')
    if 'CVertexShader ' not in u and 'CVertexShader>' not in u: t=t.replace('#include "engine/CVertexShader.h"\n','').replace('#define FABLE_RETAIL_CVERTEXSHADER\n#define FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_COPY\n','')
    if 'CCharString ' not in u.replace('class CCharString','') : t=t.replace('#include "fable_string.h"\n','').replace('#define FABLE_RETAIL_CCHARSTRING\n','')
    if r=='00b6cbd0': t=re.sub(r'(?m)^#define FABLE_RETAIL_C\w+SHADER_DTOR_LOCAL_COPY\n|^#include "fable_compiler.h"\n','',t)   # with the forced destructor this row differs
    open(O+r+'.cpp','w').write(t.rstrip()+'\n')

cut('00a5ec40','inline long* CopyTrivial',['FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CPIXELSHADERDATA','FABLE_RETAIL_CPIXELSHADERDATA_DTOR_BODY','FABLE_RETAIL_CPIXELSHADER_CREATE_CTOR',GD],['fable_compiler.h','fable_string.h','engine/CArray.h','engine/CPixelShader.h'])
x=open(O+'00a5ec40.cpp').read(); i=x.index('struct CPixelShaderData :'); j=x.index('CPixelShaderData::CPixelShaderData(',x.index('friend class CPixelShader;',i)); open(O+'00a5ec40.cpp','w').write(x[:i]+x[j:])
for r,c,rc,n,v in(('00a630d0','CVertexShaderData','00a62fc0','??_GCVertexShaderData@@EAEPAXI@Z','0x0129DA50'),('00a5ed00','CPixelShaderData','00a5ec40','??_GCPixelShaderData@@EAEPAXI@Z','0x0129D58C')):
    f=glob.glob(f'rebuild/src/compiled/*/*/*_{rc}.cpp')[0][len('rebuild/'):]
    open(O+r+'.cpp','w').write(f"""// {c}::`scalar deleting destructor'(unsigned int)
// Leaf: {n}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{r.upper()}, slot 0 of the class table {v}.
// TU: VC7.1 writes it with the class table, in the unit of the constructor 0x{rc.upper()}, included below with no code of its own (Option S).
#include "../{f}"
""")

sys.path.insert(0,L+'r'); import locshare as Q
def share(r,rm,defs,inc,at,sub=()):
    t=open(glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]).read().replace('\r\n','\n')
    B={n:(a,b) for n,a,b in Q.blocks(t)}
    for n in rm: assert n in B,(r,n)
    for a,b in sorted((B[n] for n in rm),reverse=True): t=t[:a]+t[b:]
    for x,y in sub: assert x in t,(r,x); t=t.replace(x,y)
    m=re.search(r'(?m)^(#|class |struct |namespace |extern )',t); i=m.start()
    inc=[x for x in inc if f'#include "{x}"' not in t]
    t=t[:i]+''.join(f'#define {d}\n' for d in defs if f'#define {d}\n' not in t)+t[i:]
    k=t.index(at); t=t[:k]+''.join(f'#include "{x}"\n' for x in inc)+t[k:]
    open(O+r+'.cpp','w').write(re.sub(r'\n{3,}','\n\n',t).rstrip()+'\n')
VD=['FABLE_RETAIL_CVERTEXSHADER','FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_COPY']; PD=['FABLE_RETAIL_CPIXELSHADER_DTOR_LOCAL_COPY']; CS='FABLE_RETAIL_CCHARSTRING'
share('00a5d510',['CCharString','CVertexShaderData','CShaderBase','CVertexShader'],[CS]+VD+['FABLE_RETAIL_CVERTEXSHADER_COPYCTOR','FABLE_RETAIL_CVERTEXSHADER_CREATE_CTOR',GD],['fable_compiler.h','fable_string.h','engine/CVertexShader.h'],'struct _D3DVERTEXELEMENT9;')
share('00a5d620',['CCharString','CRefCount','CShaderDataRoot','CShaderData','CShaderBase','CPixelShader'],[CS,'FABLE_RETAIL_CPIXELSHADER_COPYCTOR',GD],['fable_compiler.h','fable_string.h','engine/CPixelShader.h'],'#include "engine/CArray.h"')
share('0098a9a0',['CPixelShaderData','CShaderBase','CPixelShader'],['FABLE_RETAIL_CPIXELSHADER_COPYCTOR','FABLE_RETAIL_CPIXELSHADER_CREATE_CTOR',GD],['engine/CPixelShader.h'],'#include <stdlib.h>')
share('0098abf0',['CPixelShaderData','CShaderBase','CPixelShader'],PD+['FABLE_RETAIL_CPIXELSHADER_CTOR_INLINE',GD],['fable_compiler.h','engine/CPixelShader.h'],'class CIndexedArray_CCharString')
share('009c2fd0',['CVertexShaderData','CShaderBase','CVertexShader'],VD+['FABLE_RETAIL_CVERTEXSHADER_CTOR_INLINE',GD],['fable_compiler.h','engine/CVertexShader.h'],'class CDisplayManager;')
f=glob.glob('rebuild/src/compiled/*/*/*_0098abf0.cpp')[0][len('rebuild/'):]
open(O+'0098de90.cpp','w').write(f"""// CShaderRenderManager::`scalar deleting destructor'(unsigned int)
// Leaf: ??_GCShaderRenderManager@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0098DE90, 30 bytes, slot 0 of the class table 0x0129A080.
// Name: Ego_r.pdb 0x00AE8AB0 and FableWin.pdb 0x0302FC20 have the vector form ??_ECShaderRenderManager@@UAEPAXI@Z of the same virtual destructor. The landed
// row was a hand-written member function `ScalarDeletingDestructor`.
// TU: VC7.1 writes it with the class table, in the unit of the destructor 0x0098ABF0, included below with no code of its own (Option S).
#include "../{f}"
""")
VC=VD+['FABLE_RETAIL_CVERTEXSHADER_COPYCTOR',GD]; VI=['fable_compiler.h','engine/CVertexShader.h']
share('00b6c120',['CVertexShaderData','CShaderBase','CVertexShader'],VC,VI,'namespace std {')
share('00b6c5d0',['CVertexShaderData','CShaderBase','CVertexShader'],VC,VI,'namespace std {')
share('00b6bb10',['CVertexShaderData','CVertexShader'],VC,VI,'struct __false_type')
IB=['FABLE_RETAIL_CINDEXBUFFER']; IP=IB+['FABLE_RETAIL_CINDEXBUFFER_PRIMITIVE_TYPE_PASS26']; VB=['FABLE_RETAIL_CVERTEXBUFFERWIN32']
cut('00ac1ec0','CIndexBuffer::CIndexBuffer(',IB,['engine/CIndexBuffer.h'])
cut('00ac2010','CIndexBuffer::CIndexBuffer(',IP,['engine/EIndexBufferFormat.h','engine/EIndexBufferPool.h','engine/IDirect3DDevice9.h','engine/CIndexBuffer.h'],
 [('EPrimitiveType count)\n','EPrimitiveType primitiveType)\n'),('    : PAllocatedBuffer(0)\n',''),('    m_pBuffer = 0;','    PAllocatedBuffer = 0;\n    PD3DIndexBuffer = 0;'),
  ('GFGetSystemManager()->m_pRender->m_pDevice->CreateIndexBuffer(length, usage, format, pool, &m_pBuffer, 0);','GFGetSystemManager()->PDisplayManager->D3DDevice->CreateIndexBuffer(length, usage, format, pool, &PD3DIndexBuffer, 0);'),
  ('m_length','ByteLength'),('m_count = count','PrimitiveType = primitiveType')])
x=open(O+'00ac2010.cpp').read(); i=x.index('CIndexBuffer::CIndexBuffer('  ,x.index('#include')); open(O+'00ac2010.cpp','w').write(x[:i]+'''struct CIndexBufferDisplayView { unsigned char BeforeDevice[0x58]; IDirect3DDevice9* D3DDevice; };
class CSystemManager { public: unsigned char BeforeDisplay[0x60]; CIndexBufferDisplayView* PDisplayManager; };
CSystemManager* __fastcall GFGetSystemManager();                         // 0x009A4EC0

'''+x[i:])
cut('00ac2070','',IB,['engine/CIndexBuffer.h'],body="""namespace {
void DestroyOne(CIndexBuffer* buffer) { buffer->CIndexBuffer::~CIndexBuffer(); }   // scaffolding, not retail: the expanded destructor names the class table, so this unit writes it and ??_G
}""")
share('00bb99a0',['CBaseClassNonCopyable','CPixelShaderData','CVertexShaderData','CShaderBase','CPixelShader','CVertexShader','CVertexBufferWin32','CMovableResource','CIndexBuffer'],VD+PD+VB+IB+[GD],['engine/CPixelShader.h','engine/CVertexShader.h','engine/CVertexBufferWin32.h','engine/CIndexBuffer.h'],'class CEnginePrimitiveManagerParticleDecalGroup :')
PB=['FABLE_RETAIL_VERTEX_BUFFER_POOL_BUILD_OWNER_PASS32']+VB+['FABLE_RETAIL_CVERTEXBUFFERBASE_ISBUSY_SIZEOF','FABLE_RETAIL_CENGINETREEFILER_NODEHEADER_STRUCT','FABLE_RETAIL_CENGINETREEFILER_INLINES','FABLE_RETAIL_CENGINETREEFILER_FINDNODE_INDEX','FABLE_RETAIL_CENGINEVERTEXBUFFERPOOL_INLINES','FABLE_RETAIL_VERTEX_BUFFER_POOL_GETBUFFER_OWNER_PASS32']
PI=['engine/CVertexBufferWin32.h','engine/EVertexType.h','engine/CEngineVertexBufferPool.h']
cut('00bf3250','',PB,PI,body="""namespace {
void* MakeOne() { return new CEngineDynamic3DResource<CVertexBufferWin32,3>; }   // scaffolding, not retail: makes the unit write the constructor
}""")
cut('009e27e0','CVertexBufferBase::CVertexBufferBase(',[],['engine/CVertexBufferBase.h'])
ed('CVertexBufferBase.h',[('    CVertexBufferBase()                                                  // ??0','''#ifdef FABLE_RETAIL_CVERTEXBUFFERBASE_CTOR_DECL
    CVertexBufferBase();                                                 // Opt-in (row 0x009E27E0): declared only, the row defines it
#else
    CVertexBufferBase()                                                  // ??0'''),('        : Length(0), Type((EVertexType)0) { }\n#endif\n','        : Length(0), Type((EVertexType)0) { }\n#endif\n#endif\n')])
cut('009e27e0','CVertexBufferBase::CVertexBufferBase(',['FABLE_RETAIL_CVERTEXBUFFERBASE_CTOR_DECL'],['engine/CVertexBufferBase.h'],[('Type(0)','Type((EVertexType)0)')])
ed('CEngineParticleSimulationRenderData.h',[('    virtual ~CEngineParticleSimulationRenderData();\n','''#ifdef FABLE_RETAIL_CENGINEPARTICLESIMULATIONRENDERDATA_IMPLICIT_DTOR
    // Opt-in (rows 0x00BB63A0, 0x00BB6520): the destructor is the implicit one.
#else
    virtual ~CEngineParticleSimulationRenderData();
#endif
''')])
PS=VB+['FABLE_RETAIL_CPARTICLESIMULATIONRENDERDATA_VIRTUAL_MODEL','FABLE_RETAIL_CENGINEPARTICLESIMULATIONRENDERDATA_IMPLICIT_DTOR']
cut('00bb63a0','CEngineParticleSimulationRenderData::CEngineParticleSimulationRenderData(',PS,['engine/CEngineParticleSimulationRenderData.h'])
cut('00bb6520','CEngineParticleSimulationRenderData::CEngineParticleSimulationRenderData(',PS,['engine/CEngineParticleSimulationRenderData.h'])
cut('00bdaf80','CShaderConstantRange::CShaderConstantRange(',['FABLE_RETAIL_CSHADERCONSTANTRANGE_IMPLICIT_COPY'],['engine/CShaderConstantRange.h'],[('(long first, long count)','(long offset, unsigned long count)'),('CShaderConstantRangeBase(first), m_count(count)','Offset(offset), Count(count)')])
