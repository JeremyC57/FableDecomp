# second part of the shader family: takes the local models of the shader and buffer classes out of a row and puts the shared headers in
import sys,re,glob
exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/shader1.py').read())
SH={'CPixelShader':(PD+[GD],'engine/CPixelShader.h'),'CVertexShader':(VD+[GD],'engine/CVertexShader.h'),'CVertexBufferWin32':(VB,'engine/CVertexBufferWin32.h'),'CIndexBuffer':(IB,'engine/CIndexBuffer.h'),
 'CMovableResource':(['FABLE_RETAIL_CMOVABLERESOURCE'],'engine/CMovableResource.h'),'CBaseClassNonCopyable':([],'engine/CBaseClassNonCopyable.h'),'CShaderBase':([GD],'engine/CShaderBase.h'),'CVertexBufferBase':([],'engine/CVertexBufferBase.h'),'CSimpleMemoryPool':(['FABLE_RETAIL_CSIMPLEMEMORYPOOL'],'engine/CSimpleMemoryPool.h')}
SUB=('CPixelShaderData','CVertexShaderData','CVertexCompressionParams')
def auto(r,extra=(),keep=(),sub=(),xdef=()):
    t=open(glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]).read().replace('\r\n','\n')
    B={n:(a,b) for n,a,b in Q.blocks(t)}; rm=[n for n in B if (n in SH or n in SUB or n in extra) and n not in keep]
    defs=[];inc=[]
    first=min(B[n][0] for n in rm); 
    for n in rm:
        if n in SH:
            for d in SH[n][0]:
                if d not in defs: defs.append(d)
            inc.append(SH[n][1])
    if any('Shader.h' in x for x in inc): inc=['fable_compiler.h']+inc
    for a,b in sorted((B[n] for n in rm),reverse=True): t=t[:a]+('@@AT@@\n' if a==first else '')+t[b:]
    for d in xdef:
        if d not in defs: defs.append(d)
    for x,y in sub: assert x in t,(r,x); t=t.replace(x,y)
    inc=[x for x in inc if f'#include "{x}"' not in t]
    t=t.replace('@@AT@@\n',''.join(f'#include "{x}"\n' for x in inc))
    m=re.search(r'(?m)^(#|class |struct |namespace |extern |template )',t); i=m.start()
    t=t[:i]+''.join(f'#define {d}\n' for d in defs if f'#define {d}\n' not in t)+t[i:]
    open(O+r+'.cpp','w').write(re.sub(r'\n{3,}','\n\n',t).rstrip()+'\n'); print(r,rm)
for r in '00bbbbc0 00bc2280 00bc5420 00babb50 00bdf720 00bdfb50 00be5fa0 00be8e60 00bb6730 00bba480 00bd9ed0 00bfaa80 00bfac70 00bfbd80 009e1690'.split():
    try: auto(r)
    except Exception as e: print(r,'EXC',repr(e)[:200])
for r in '00babb50 00bba480 00bbbbc0 00bc5420 00bdf720 00bdfb50 00be5fa0 00be8e60 00bd9ed0 00bfaa80 00bfac70 00bfbd80 00bb6730'.split():
    import os; os.replace(O+r+'.cpp',O.replace('O_SHADER','O_PRIMMAN')+r+'.cpp')
cut('009e1690','CVertexShaderConstantLayoutEmpty::CVertexShaderConstantLayoutEmpty(',['FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT'],['engine/CVertexShaderConstantLayoutEmpty.h'])
ed('CVertexShaderConstantLayoutEmpty.h',[('public: virtual ~CVertexShaderConstantLayoutEmpty();\n','''#ifdef FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUTEMPTY_IMPLICIT_DTOR
    // Opt-in (row 0x009E1690): the destructor is the implicit one; retail's deleting destructor 0x009E1850 calls the base's 0x0098D710 directly.
#else
public: virtual ~CVertexShaderConstantLayoutEmpty();
#endif
''')])
cut('009e1690','CVertexShaderConstantLayoutEmpty::CVertexShaderConstantLayoutEmpty(',['FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT','FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUTEMPTY_IMPLICIT_DTOR'],['engine/CVertexShaderConstantLayoutEmpty.h'])
