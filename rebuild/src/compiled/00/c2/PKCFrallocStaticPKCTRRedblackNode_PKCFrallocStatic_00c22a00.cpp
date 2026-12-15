// PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic() -- free the pool: the class's vftable 0x012B3820 is stored, then the free-pointer
//   ring (+0x14) and the node block (+0x10) go back through operator delete[] (0x00BFEB1C), ring first
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C22A00. Not virtual (the two-slot vftable holds Return / Take only) and declared throw(): the landed
//   owners 0x00C22520 (~CSoundEventSet, seven pools) and 0x00C44F80 (~CAmbientEmitter) write no EH state before calling it.
// Name: the template is the warning header d:\dev\audio\ver_fable_1.5_b\libpk\PKCFrallocStatic.h (VA 0x012B26FC) that the class's
//   constructor 0x00C23C10 loads at 0x00C23C83 after storing this vftable at 0x00C23C32 (two sources); the element PKCTRRedblackNode is one
//   source (descriptive_names.tsv line). Was ?ChangeScene@@YIXPAVCGraphicDataBank@@@Z (a propagated label) with the vftable typed in as a
//   constant, and ??1CBankArray@@QAE@XZ at the two owners; advisor kit r15 (RULINGS 0x00C22A00 family kit) puts it on libpk/PKCFrallocStatic.h,
//   so the vftable store is the class's own (??_7?$PKCFrallocStatic@UPKCTRRedblackNode@@@@6B@).
// Leaf: ??1?$PKCFrallocStatic@UPKCTRRedblackNode@@@@QAE@XZ
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCFrallocStatic.h"
// Retail calls the MSVCR71 array operators (import thunks 0x00BFEB22 new[] / 0x00BFEB1C delete[]); the lane <new> declares neither, and
// without a declaration VC7.1 calls the scalar ones.
void __cdecl operator delete[](void* block);

template<> PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic() throw()
{
    delete[] FreeList;
    delete[] m_pData;
}
