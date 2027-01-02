"""cp4.py : C_SLOT_4, rows with slot numbers or two member names (first part)"""
import glob,os,re
W=os.environ['W']+'/rebuild/src/compiled/'
def P(a): return glob.glob(W+'*/*/*_%s.cpp'%a)[0]
def R(a): return open(P(a)).read()
def w(a,s): open(P(a),'w',newline='\n').write(s); print(a,len(s))
def sub(s,o,n,c=1):
    assert s.count(o)==c,(o[:60],s.count(o)); return s.replace(o,n)
def cut(s,a,b,n):
    i=s.index(a); j=s.index(b,i); return s[:i]+n+s[j:]
SURF='#define FABLE_RETAIL_CSURFACE\n#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY     // the inline destructor ~CSurface() { Uninitialise(); }\n#include "engine/CSurface.h"                       // ~CSurface is virtual: slot 0 of 0x0122F84C is ??_GCSurface@@UAEPAXI@Z 0x0041C9C0\n'
s=R('0066ccf0'); s=sub(s,'// Leaf: ??1CRegionMinimap\n','// Leaf: ??1CRegionMinimap@@QAE@XZ\n')
s=cut(s,'class CSurface { public:','class CTexture { public:',SURF+'\n'); s=sub(s,'struct IDirect3DSurface9;\n','')
s=sub(s,'''// engine/CSurface.h and engine/CTexture.h are the PDB layouts as pack(1) PODs (the CSurface vptr as a data word, the
// CTexture bitfields as byte arrays); the inline destructors need a polymorphic CSurface, so local models carry the
// same members.
''','''// The surface is the class of engine/CSurface.h with its virtual inline destructor; engine/CTexture.h has the CTexture bitfields as
// byte arrays, so a local model with the inline destructor carries the same members.
''')
w('0066ccf0',s)
s=R('009fbd00'); hd=s[:s.index('// Model from the landed')]; hd=sub(hd,'// Leaf: ??_GCRenderTarget\n','// Leaf: ??_GCRenderTarget@@UAEPAXI@Z\n')
hd='\n'.join(l for l in hd.split('\n') if not l.startswith('// Retry 10b'))
w('009fbd00',hd+'''// Callees: CSurface::Uninitialise @ 0x009F2E20, CBaseClass::~CBaseClass @ 0x0099A2E0, operator delete @ 0x00BFE9BC.
// Option S thin row (owner ruling 2026-11-24): the deleting destructor comes from the class. The landed unit 0x009FAF70 near it in retail
//   (CTexture::GenerateMipmapsWithGPU, with a render target on its stack) emits it as a pick-any COMDAT whose bytes and relocations equal retail's; it is
//   included below with no code of its own, and compiled with that unit's catalog flags, as the constructor's row 0x009F9CD0 does.
#include "../src/compiled/00/9f/CTexture_GenerateMipmapsWithGPU_009faf70.cpp"
''')
w('00a10dc0','''// CRenderTarget::CRenderTarget(CSurface& target, CSurface& zbuffer) -- constructs the two embedded surfaces empty and attaches the given ones
// Leaf: ??0CRenderTarget@@QAE@AAVCSurface@@0@Z
// The classes come from the shared headers: slot 0 of CRenderTarget's table 0x0129C800 is its deleting destructor 0x009FBD00, slot 0 of CSurface's table
//   0x0122F84C is ??_GCSurface@@UAEPAXI@Z 0x0041C9C0.
'''+SURF+'''#include "engine/CRenderTarget.h"

CRenderTarget::CRenderTarget(CSurface& target, CSurface& zbuffer)
{
    RenderToSurface = target;
    ZBufferSurface = zbuffer;
}
''')
s=R('00a98860'); s=cut(s,'struct CBaseClassNonCopyable {','class CScratchBuffer { public:','#include "engine/CBaseClassNonCopyable.h"          // CBaseClassNonCopyable() 0x0099A2F0, the virtual destructor 0x0099A300\n')
s=sub(s,'struct CTemporaryBuffer : CBaseClassNonCopyable {   //','class CTemporaryBuffer : public CBaseClassNonCopyable { public:   //')
s=sub(s,'    virtual void v00();\n','    virtual ~CTemporaryBuffer();               // 0x00A98910 (slot 0 is the deleting destructor 0x00A98980)\n')
s=cut(s,'// NF181 (2026-11-20, q11902)','void* __cdecl operator new[]','')
w('00a98860',s)
s=R('00412c10'); s=sub(s,'@@QAEXJ@Z\n// Retail','@@EAEXJ@Z\n// Retail'); s=sub(s,'''// wrong. Modelled without virtuals (vptr placeholder at +0); the slot is the only reference.
''','''// wrong. The slot is the only reference.
''')
s=s[:s.index('enum EGameAction {};')]+'''#include "engine/CActionInputControl.h"
#include "engine/CPersistContext_TransferableVector.h"

template <class T> void CPersistContext_TransferableVector<T>::Resize(long new_size) { TransVector->resize(new_size); }
template void CPersistContext_TransferableVector<CActionInputControl>::Resize(long);
'''
w('00412c10',s)
w('007cf390','''// CTCCreatureTintEffect::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CTCCreatureTintEffect's vftable 0x0126F13C
// Leaf: ??_GCTCCreatureTintEffect@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007CF390, 30 bytes. It calls ??1CTCCreatureTintEffect@@UAE@XZ 0x007CF0B0 and operator delete 0x00BFE9BC.
// Option S thin row (owner ruling 2026-11-24): the landed unit 0x007CF110 (the constructor) stores the class table and emits this destructor as a pick-any
//   COMDAT whose bytes and relocations equal retail's here; it is included below with no code of its own, and compiled with that unit's catalog flags.
#include "../src/compiled/00/7c/CTCCreatureTintEffect_CTCCreatureTintEffect_007cf110.cpp"
''')
