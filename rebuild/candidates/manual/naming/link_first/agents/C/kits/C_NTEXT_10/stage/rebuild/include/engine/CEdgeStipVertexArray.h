#ifndef FABLE_ENGINE_CEDGESTIPVERTEXARRAY_H
#define FABLE_ENGINE_CEDGESTIPVERTEXARRAY_H
// Retail layout (hand-written, chunk 706): Ego_r.pdb class template CEdgeStipVertexArray<T> (class key V in
// ghidra_out/pdb_class_keys.tsv; the Lionhead spelling "Stip" is kept), 8 bytes: Data +0x00, Count +0x04 (struct_layouts_egor.tsv,
// every instantiation over the CPatchTesselationEdgeStrip vertex structs). No member functions are modelled yet.
template <class T> class CEdgeStipVertexArray {
public:
    T*   Data;                                                // +0x00
    long Count;                                               // +0x04
#ifdef FABLE_RETAIL_CEDGESTIPVERTEXARRAY_ACCESSORS
    // Retail opt-in (chunk 785, rows 0x00BE4660 / 0x00BE4FE0 CWaterPatchTesselatorBase<T>::TesselateEdge): Ego_r.pdb
    // ??A?$CEdgeStipVertexArray@U..@@QAEAAU..@J@Z / QBEABU..@J@Z and ?Size@..@@QBEJXZ; no out-of-line copy in retail (the
    // water tesselators index Data with `imul 3Ch` / `lea [i*5]*4` in place).
    T& operator[](long index) { return Data[index]; }
    const T& operator[](long index) const { return Data[index]; }
    long Size() const { return Count; }
#endif
#ifdef FABLE_RETAIL_CEDGESTIPVERTEXARRAY_RESIZE
    // Opt-in (rows 0x00BFBE40, 0x00BFBF40, 0x00BFC040, 0x00BFC140): in both PDBs, out of line in retail. The body stands below the class.
    bool Resize(long count, class CMovableResource* resource);
#endif
};

#ifdef FABLE_RETAIL_CEDGESTIPVERTEXARRAY_RESIZE
// The one body of the four instances (CVertex 0x00BFBE40, CFanBaseVertex 0x00BFBF40, CWaterVertex 0x00BFC040, CWaterFanBaseVertex 0x00BFC140):
// a new block of the landscape memory manager, the common part copied, the old block given back.
#ifndef FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER                // AllocVirtual 0x00BD9AF0, FreeVirtual 0x00BD9B90
#endif
#ifndef FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER // NEngineInternal::GPLandscapeRenderer 0x01436EA8
#endif
#include <string.h>
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineLandscapeRenderer.h"
template <class T> bool CEdgeStipVertexArray<T>::Resize(long count, CMovableResource* resource)
{
    if (Count != count) {
        if (count) {
            long copied = count < Count ? count : Count;
            CEngineLandscapeMemoryManager* manager = NEngineInternal::GPLandscapeRenderer->MemoryManager;
            T* data = static_cast<T*>(manager->AllocVirtual(count * sizeof(T), resource));
            if (!data)
                return false;
            if (copied > 0)
                memcpy(data, Data, copied * sizeof(T));
            if (Data)
                NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(Data);
            Count = count;
            Data = data;
        } else {
            NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(Data);
            Data = 0;
            Count = 0;
        }
    }
    return true;
}
#endif

#endif // FABLE_ENGINE_CEDGESTIPVERTEXARRAY_H
