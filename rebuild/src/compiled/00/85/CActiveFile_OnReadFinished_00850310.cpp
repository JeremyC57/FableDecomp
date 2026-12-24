// CActiveFile::OnReadFinished  @ 0x00850310  (__fastcall, void)
// Leaf: ?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@H@Z
// push esi; mov esi,ecx; call 0x850280; mov esi,[esi]; test/je;
// push esi; call 0xbfea14 (free); add esp,4; pop esi; ret

#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
namespace std { template <class T1, class T2> struct pair; }
namespace std { template <class T1, class T2> class list; }
class C3DVector;
namespace std { template <class T1> class allocator; }
extern "C" void __cdecl free(void* p);                 // 0x00BFEA14 MSVCR71 free (import thunk)

struct CActiveFile
{
    void* m_buf;   // +0x00
};

void __fastcall CActiveFile_OnReadFinished(CActiveFile* self, int /*edx*/)
{
    ((std::_List_base<std::pair<float,std::list<C3DVector,std::allocator<C3DVector> > >,std::allocator<std::pair<float,std::list<C3DVector,std::allocator<C3DVector> > > > >*)self)->clear();
    void* p = self->m_buf;
    if (p)
        free(p);
}