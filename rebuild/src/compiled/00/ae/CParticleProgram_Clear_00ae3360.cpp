// CParticleProgram::Clear() -- empty the cloth particle program: clear the export-particle map, the render triangle / quad / vertex arrays, the constraint stream, both group arrays and the particle / vertex index arrays, zero the non-simulated particles and give the program's memory block back to its pool
// Leaf: ?Clear@CParticleProgram@@QAEXXZ
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE3360, 360 bytes, thiscall, plain `ret`.
// Identity (proven): `?Clear@CParticleProgram@@QAEXXZ` is in both the Ego_r.pdb and FableWin.pdb name sets and is the
//   spelling the landed ~CParticleProgram 0x00AE3670 binds for its call to this address (0x00AE367A); the other caller is
//   0x00AE3663. Every member touched sits at its Ego_r/retail offset (CParticleProgram, retail 0x140 bytes). The manifest
//   label "construct" is wrong.
// Callees: std::vector<std::pair<CCharString,unsigned long> >::erase 0x00AE6A20 (ExportParticles, out of line);
//   std::__copy<C3DTriangle2*,C3DTriangle2*,int> 0x00A744B0 (fastcall, RenderTris' erase); memmove 0x00BFEAE6 (the
//   trivial erase of the two CArray<long>); CMemoryDataOutputStream::Clear 0x00996B60 (Constraints);
//   std::vector<C3DGroup2>::erase 0x00AE7F30 (SimGroups / NonSimGroups, out of line);
//   CMovableResourceMemoryPool::FreeResource 0x00A62ED0 (a `jmp` to CHandleBasedMemoryPool::Free).
// Layout: engine/CParticleProgram.h.
// Shape: each `clear()` is STLport 4.6 `erase(begin(), end())`: `__copy_ptrs(end, _M_finish, begin, _TrivialAss())`
//   (the trivially assignable long arrays through __copy_trivial / memmove with its `last == first` test on _M_finish
//   twice, the user-class element arrays through the random-access __copy loop), then the trivial _Destroy and the
//   _M_finish store. C3DQuad2 / C3DClothRenderVertex copies inline, C3DTriangle2's stays a call.
#define FABLE_RETAIL_CPARTICLEPROGRAM_READ_PASS24
#define FABLE_RETAIL_CPARTICLEPROGRAM_PASS22_CLEARGROUPS
#define FABLE_RETAIL_CPARTICLEPROGRAM_CLEAR_DECL
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM_RESERVE
#define FABLE_RETAIL_CPARTICLEPROGRAM
#define FABLE_RETAIL_CPARTICLEPROGRAM_RENDERACCESS
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL_FREERESOURCE
#define FABLE_RETAIL_C3DGROUP2
#include "fable_string.h"
class CDataInputStream;
#include "engine/CParticleProgram.h"
#include "engine/CMovableResourceMemoryPool.h"

void CParticleProgram::Clear()
{
    BezierEnable = false;
    AveragePatchSize = 0.0f;
    ExportParticles.clear();
    RenderTris.clear();
    RenderQuads.clear();
    RenderVertices.clear();
    Constraints.Clear();
    SimGroups.clear();
    NonSimGroups.clear();
    ParticleIndices.clear();
    VertexIndices.clear();
    NonSimCount = 0;
    NonSimPositions = 0;
    if (MemoryHandle != -1) {
        MemoryPool->FreeResource(MemoryHandle);
        MemoryHandle = -1;
    }
}
