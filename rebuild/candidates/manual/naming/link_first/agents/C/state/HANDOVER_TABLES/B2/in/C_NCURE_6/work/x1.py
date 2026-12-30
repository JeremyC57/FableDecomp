N='SCRATCH/lanes/CB3/nc6/'
t=open(N+'hdr.py').read()
a="""    // Opt-in (row 0x0064FA0F''')])"""
assert t.count(a)==1
b="""    // Opt-in (row 0x0064FA0F'''),('''#if defined(FABLE_RETAIL_QUEST_INFO_ADD_PASS33) || defined(FABLE_RETAIL_CDRAWQUESTINFO_ADDCOUNTER_SPRITE)
''','''#if defined(FABLE_RETAIL_QUEST_INFO_ADD_PASS33) || defined(FABLE_RETAIL_CDRAWQUESTINFO_ADDCOUNTER_SPRITE) || defined(FABLE_RETAIL_CDRAWQUESTINFO_ADD_ELEMENTS)
''')])"""
open(N+'hdr.py','w').write(t.replace(a,b))
t=open(N+'t/00656202.cpp').read()
h=t[:t.index('#define FABLE_RETAIL')]
open(N+'t/00656202.cpp','w').write(h+'''#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE   // Inline-budget: erase calls __destroy_aux 0x0043F850 itself; without it VC7.1 calls _Destroy (52 for 55 bytes)
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
namespace NParticleEngine { class CParticleEmitter; }
typedef CIntelligentPointer<NParticleEngine::CParticleEmitter> CEmitterPointer;
// The copy 0x0043F850 that Fable.exe keeps was compiled for speed (loop head aligned), this unit is compiled for size: a specialization with the header's
// text takes the mode in force here, a template instance would take the mode at the end of the file. Its body is in sight, so VC7.1 sees that the tag is not kept.
namespace std {
template<> inline void FABLE_FASTCALL __destroy_aux(CEmitterPointer* first, CEmitterPointer* last, const __false_type&)
{
    for (; first != last; ++first)
        _Destroy(&*first);
}
}
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
typedef std::vector<CEmitterPointer> CEmitterVector;
template CEmitterVector::iterator CEmitterVector::erase(CEmitterVector::iterator, CEmitterVector::iterator);
''')
