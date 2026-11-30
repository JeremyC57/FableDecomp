// NPlayerGui::CStatBar::ClearPrimitiveHandles() -- clears every primitive handle (for_each + mem_fun_ref(&CEnginePrimitiveHandle::Clear)) and kills and forgets every live particle effect
// Grade: RELOCATION_MATCH -- the null pointer assigned to each killed effect is a NAMED local (`CIntelligentPointer<CParticleEmitter> none(0); *(Effects.begin() + i) = none;`): retail builds it before reloading begin and passes its frame address, and the shared element offset stays in edi (`mov edi,ebx ; shl edi,3`) across the calls instead of being folded into each lea
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00645F8D, length 131 bytes.
// Leaf: ?ClearPrimitiveHandles@CStatBar@NPlayerGui@@UAEXXZ
// Name (NF538, 2026-11-30; F536-8): Ego_r.pdb and FableWin.pdb both carry ?ClearPrimitiveHandles@CStatBar@NPlayerGui@@UAEXXZ, and
//   engine/NPlayerGui_CStatBar.h / NPlayerGui_CStatBase.h declare this slot (1) as `virtual void ClearPrimitiveHandles();` (retail vftables
//   0x0125A738 / 0x0125A748 / 0x0125A768 slot 1 = 0x00645F8D). Was the registered best guess ?ClearGraphics@CStatBar@NPlayerGui@@UAEXXZ
//   (descriptive_names.tsv), which may not stand over a PDB name. Rename only: the row-local model and the body are unchanged.
// Label: the manifest's "C3DPrimitive2::GetUsedBones" is propagated; the body is virtual slot 1 of
// NPlayerGui::CStatBar (vtable 0x0125A738, rtti-vtables.tsv) and of three sibling stat-bar vtables
// (0x0125A748.., absolute references at 0x0125A73C/4C/5C/6C). The method name is the PDB one (F536-8).
// Callees: 0x0043F360 std::for_each<CEnginePrimitiveHandle*, mem_fun_ref_t> (/Gr `__fastcall`: hidden result
// in ecx, first in edx, last and the 4-byte functor on the stack), 0x0041BE70 CEnginePrimitiveHandle::Clear
// (the member-function pointer pushed as the functor), 0x00A01B50 CBaseIntelligentPointer::GetPItem,
// 0x00AEE8C0 CParticleEmitter::Kill, 0x00655318 CIntelligentPointer<T>(T*), 0x0065533C CIntelligentPointer<T>::operator=,
// 0x00A01C10 ~CBaseIntelligentPointer.
// Layout: PDB CStatBase with retail 12-byte VC6 vectors (landed ctor 0x0064CC11): PrimitiveHandles +0x30,
// Effects +0x3c (8-byte CIntelligentPointer<CParticleEmitter>: vptr + item).
// Shape: frame-pointer size TU (`leave`): `optimize("y",off)` + `("s",on)`. The element is reached as
// `*(begin() + i)` (the scaled index kept in edi, begin() re-read for every use); the reset is an assignment
// from a named null local whose 8-byte slot overlaps the dead for_each result.
#pragma optimize("y", off)
#pragma optimize("s", on)

class CBaseObject;
class CEnginePrimitiveHandle { public:
    void Clear();                                        // 0x0041BE70
    unsigned long m_handle;
};

// NF112 (2026-11-20, q6212): SGI for_each / mem_fun_ref_t from the shared stlport/fable_algorithm.h (std::, the STLport
// spelling of 0x0043F360 every other landed caller binds) instead of the local CMemFunRefClear functor and non-template for_each stand-in.
#include "stlport/fable_algorithm.h"

namespace NParticleEngine {
class CParticleEmitter { public:
    void Kill();                                         // 0x00AEE8C0
};
}

class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    CIntelligentPointer(T* item);                        // 0x00655318
    CIntelligentPointer& operator=(const CIntelligentPointer& other);   // 0x0065533C

    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};

template<class T> struct CRetailVector {                 // VC6 Dinkumware vector: first/last/end
    T* m_pFirst; T* m_pLast; T* m_pEnd;
    T* begin() const { return m_pFirst; }
    unsigned long size() const { return m_pLast - m_pFirst; }
};

namespace NPlayerGui {

class CStatBar { public:
    virtual void v00();
    virtual void ClearPrimitiveHandles();                        // slot 1
    unsigned char                                                       _pad04[0x2c];
    CRetailVector<CEnginePrimitiveHandle>                               PrimitiveHandles;   // +0x30
    CRetailVector<CIntelligentPointer<NParticleEngine::CParticleEmitter> > Effects;         // +0x3c
};

void CStatBar::ClearPrimitiveHandles()
{
    std::for_each(PrimitiveHandles.m_pFirst, PrimitiveHandles.m_pLast, std::mem_fun_ref(&CEnginePrimitiveHandle::Clear));
    for (unsigned long i = 0; i < Effects.size(); ++i) {
        if ((*(Effects.begin() + i)).GetPItem()) {
            ((NParticleEngine::CParticleEmitter*)(*(Effects.begin() + i)).GetPItem())->Kill();
            CIntelligentPointer<NParticleEngine::CParticleEmitter> none(0);
            *(Effects.begin() + i) = none;
        }
    }
}

}