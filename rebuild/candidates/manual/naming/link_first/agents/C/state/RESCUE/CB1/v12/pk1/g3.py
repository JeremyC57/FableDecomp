exec(open(__import__('os').environ['L']+'/v12/pk1/w.py').read())
hdr=lambda n,s: open(D+'inc/'+n,'w').write(s)
hdr('engine/LHA_CAllocator.h','''#ifndef FABLE_ENGINE_LHA_CALLOCATOR_H
#define FABLE_ENGINE_LHA_CALLOCATOR_H
// LHA::CAllocator: the memory interface that the game hands to the audio library (RTTI .?AVCAllocator@LHA@@, class table 0x0129D264).
// Ego_r.pdb and FableWin.pdb: virtual destructor, Malloc and Free, in this order; no members.
namespace LHA {
class CAllocator {
public:
    virtual ~CAllocator() { }                       // slot 0
    virtual void* Malloc(unsigned int size) = 0;    // slot 1
    virtual void Free(void* block) = 0;             // slot 2
};
}
#endif
''')
hdr('libpk/CDefaultAllocator.h','''#ifndef FABLE_LIBPK_CDEFAULTALLOCATOR_H
#define FABLE_LIBPK_CDEFAULTALLOCATOR_H
// CDefaultAllocator: the audio library's own allocator, used where the game gives none (0x00C16690, 0x00C166B0, 0x00C166D0). Descriptive class name: libpk has
// no PDB and no RTTI. The base and the two method names are LHA::CAllocator's (PDB). Class table 0x012B2AB8: 0x00C16730, 0x00C16700, 0x00C16720.
#include "engine/LHA_CAllocator.h"
class CDefaultAllocator : public LHA::CAllocator {
public:
    CDefaultAllocator();                            // 0x00C166F0
#ifndef FABLE_RETAIL_CDEFAULTALLOCATOR_IMPLICIT_DTOR
    virtual ~CDefaultAllocator();                   // 0x00C16620: compiler-generated; Fable.exe calls it out of line
#endif
    virtual void* Malloc(unsigned int size);        // slot 1: 0x00C16700
    virtual void Free(void* block);                 // slot 2: 0x00C16720
};
extern CDefaultAllocator g_DefaultAllocator;        // 0x0143BB34, descriptive
#endif
''')
R=lambda a,n:'// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes.\n'%(a.upper(),n)
T='// Table (kit C_PKTABLES_1): 0x012B2AB8 has three slots, 0x00C16730, 0x00C16700 and 0x00C16720; the class comes from libpk/CDefaultAllocator.h now.\n'
w('00c166f0','// CDefaultAllocator::CDefaultAllocator() -- stores the class table\n// Leaf: ??0CDefaultAllocator@@QAE@XZ\n'+nm('00c166f0')+R('00c166f0',9)+T+'''#include "libpk/CDefaultAllocator.h"

CDefaultAllocator::CDefaultAllocator()
{
}
''')
M='''// Callees: MSVCR71 malloc / free through the import table (0x01440158 / 0x01440154).
#include <stddef.h>
extern "C" __declspec(dllimport) void* __cdecl malloc(size_t size);
extern "C" __declspec(dllimport) void __cdecl free(void* block);
#include "libpk/CDefaultAllocator.h"

'''
N='// Name: the virtual functions of the base LHA::CAllocator are Malloc and Free in Ego_r.pdb and FableWin.pdb; the class name is descriptive.\n'
w('00c16700','// CDefaultAllocator::Malloc(unsigned int size) -- slot 1: the C library\'s malloc\n// Leaf: ?Malloc@CDefaultAllocator@@UAEPAXI@Z\n'+nm('00c16700')+R('00c16700',17)+N+M+'''void* CDefaultAllocator::Malloc(unsigned int size)
{
    return malloc(size);
}
''')
w('00c16720','// CDefaultAllocator::Free(void* block) -- slot 2: the C library\'s free\n// Leaf: ?Free@CDefaultAllocator@@UAEXPAX@Z\n'+nm('00c16720')+R('00c16720',15)+N+M+'''void CDefaultAllocator::Free(void* block)
{
    free(block);
}
''')
w('00c16620','// CDefaultAllocator::~CDefaultAllocator() -- compiler-generated: puts the base\'s class table 0x0129D264 back\n// Leaf: ??1CDefaultAllocator@@UAE@XZ\n'+nm('00c16620')+R('00c16620',7)+'''// Called by the deleting destructor 0x00C16730 and by the exit function 0x0122ADF0 of the library's allocator object.
#define FABLE_RETAIL_CDEFAULTALLOCATOR_IMPLICIT_DTOR
#include "libpk/CDefaultAllocator.h"

namespace {   // Fidelity: scaffolding, not retail (the smallest use of the implicit destructor, so that this object emits it; never called)
void Destroy(CDefaultAllocator* object) { object->CDefaultAllocator::~CDefaultAllocator(); }
}
''')
rel=path('00c166f0').split('rebuild/')[1]
w('00c16730',"// CDefaultAllocator::`scalar deleting destructor'(unsigned int) -- compiler-generated, slot 0 of the class table 0x012B2AB8: calls ~CDefaultAllocator 0x00C16620\n// Leaf: ??_GCDefaultAllocator@@UAEPAXI@Z\n"+nm('00c16730')+R('00c16730',30)+'// Thin row: the file of the constructor 0x00C166F0, included below, emits the class table with this function; no code of its own.\n#include "../%s"\n'%rel)
for a in ('00c16690','00c166b0','00c166d0'):
    s=open(path(a)).read()
    s=s.replace('class CDefaultAllocator_00c166f0;                               // vtable 0x012B2AB8, derives from LHA::CAllocator\n','#include "libpk/CDefaultAllocator.h"\n').replace('namespace LHA { class CAllocator; }\n','')
    s=re.sub(r'extern CDefaultAllocator_00c166f0 g_DefaultAllocator_0143bb34;.*\n','',s).replace('(LHA::CAllocator*)&g_DefaultAllocator_0143bb34','&g_DefaultAllocator').replace('CDefaultAllocator_00c166f0','CDefaultAllocator').replace('Allocate 0x00C16700','Malloc 0x00C16700')
    w(a,s)
print(open(D+'src/00c166b0.cpp').read())
