// NPlayerGui::CDraw2DText::Draw(const CEnginePrimitivePrepareInfo&) -- hand every queued 2D text primitive to the renderer (one primitive handle each), then empty the queue
// Leaf: ?Draw@CDraw2DText@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006541D1, length 135 bytes; frame-pointer size TU (HEAD's pragmas, placed after the
//   includes: HEAD had stlport/fable_containers.h above them, so the header's inline bodies compile in the default mode like their owner rows;
//   above the includes, the /Os _List_iterator_base copies read NEQ at 0x0041C780 / 0x0041C7A0 / 0x0041C7C0).
// Callees: vector<CEnginePrimitiveHandle>::resize @ 0x00443F90, CEnginePrimitive2DText::CEnginePrimitive2DText(const CEnginePrimitive2DText&)
//   @ 0x00655048, the renderer's AddPrimitive (slot 23, `call [eax+5Ch]`, on the prepare info's +0x34 pointer), CWideString::~CWideString()
//   @ 0x0099B510 (the copy's only non-trivial member), the list's clear() @ 0x00440770.
// Names: Ego_r.pdb + FableWin.pdb ?Draw@CDraw2DText@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z (self unchanged).
// Port (NF519, 2026-11-30; F518-1, the K1 / 0x00646567 form): was a row-local CDraw2DText with a VC6-style list model CRetailTextList
//   (and local CWideString / CEnginePrimitiveHandle / CEnginePrimitive2DText), whose clear() bound 0x00440770 as the stand-in
//   ?clear@CRetailTextList@NPlayerGui@@QAEXXZ. Now HP22's engine/NPlayerGui_CDraw2DText.h (Ego_r CDraw2DText::TextPrimitives is
//   list<CEnginePrimitive2DText>, +0x28) on CDrawBase's retail branch (HANDLES, IMPLICIT_DTOR, VSLOTS): the list's clear() out of line
//   (STLP_LIST_CLEAR_OUTOFLINE, as 0x00443140 / 0x00646567), so the call binds the std spelling 0x00440770 carries. The renderer and the
//   prepare info keep HEAD's row-local models (unchanged debt).
// Shape: the list is reached through a pointer local; size() walks the nodes (STLport 4.6 list: no stored count; the count is a named
//   local taken BEFORE the handle-vector pointer local, else the lea is hoisted above the walk); each node is copied into a frame
//   primitive whose destructor runs per pass.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST        // the retail size() (STLport 4.6 distance loop, inlined)
#include "stlport/fable_containers.h"
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDraw2DText.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

class CEnginePrimitiveRenderer { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
    virtual void AddPrimitive(CEnginePrimitiveHandle* handle, const CEnginePrimitive2DText* primitive, long flags);   // slot 23
};

class CEnginePrimitivePrepareInfo { public:
    unsigned char             _pad[0x34];
    CEnginePrimitiveRenderer* Renderer;            // +0x34
};

void NPlayerGui::CDraw2DText::Draw(const CEnginePrimitivePrepareInfo& info)
{
    std::list<CEnginePrimitive2DText>* texts = &TextPrimitives;
    if (!texts->empty()) {
        Drawing = true;
        unsigned long count = texts->size();
        std::vector<CEnginePrimitiveHandle>* handles = &PrimitiveHandles;
        handles->resize(count);
        unsigned long i = 0;
        for (std::list<CEnginePrimitive2DText>::iterator n = texts->begin(); n != texts->end(); ++n, ++i) {
            CEnginePrimitive2DText primitive(*n);
            info.Renderer->AddPrimitive(&(*handles)[i], &primitive, 0x40);
        }
        texts->clear();
    }
}
