// Leaf: ?RemoveElement@CDrawQuestInfo@NPlayerGui@@QAEXJ@Z
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ERASE_DECL
#include "stlport/fable_containers.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
// NPlayerGui::CDrawQuestInfo::RemoveElement(long) -- clear and erase the element with the given ID, hide the display when the list becomes empty, then clear this drawer's primitive handles
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00647357, length 96 bytes.
// Callees: CQuestInfoElement::Clear (slot 2, virtual), list::erase(iterator) @ 0x00655EEA, CDrawQuestInfo::DisplayQuestInfo(bool)
// @ 0x00643F13, SGI for_each<CEnginePrimitiveHandle*, mem_fun_ref_t<void, CEnginePrimitiveHandle>> @ 0x0043F360 with
// CEnginePrimitiveHandle::Clear @ 0x0041BE70 (as CTCInventoryWeapons::CloseInventory 0x005CAC8D).
// Layout: PDB CDrawQuestInfo, retail 4 lower from GuiMode on (CDrawBase's PrimitiveHandles vector is 12 bytes), Elements +0x58
// (see the landed UpdateCounter 0x00644E3C / RemoveElementsFromScript 0x00647403).
// Shape: frame-pointer size TU (`optimize("y",off)` + `("s",on)`, as RemoveElementsFromScript); the list is reached through a
// pointer local (edi) and its head is cached in eax for the walk (no call in the loop); the first matching element is
// cleared and erased (the iterator passed by value through `push ecx ; mov eax,esp`, the discarded result homed in the dead
// id slot) and the walk stops; the for_each functor result reuses the same dead slot.
class CRGBColour { public: unsigned char R, G, B, A; };

class CEnginePrimitiveHandle { public:                    // 8 bytes: id + counted primitive pointer
    long  m_id;
    void* m_pPrimitive;
    void Clear();                                  // 0x0041BE70
};

// NF112 (2026-11-20, q6212): SGI for_each / mem_fun_ref_t from the shared stlport/fable_algorithm.h (std::, the STLport
// spelling of 0x0043F360 every other landed caller binds) instead of the local global-namespace model.
#include "stlport/fable_algorithm.h"

#include "engine/CCountedPointer.h"
namespace NPlayerGui {

struct CRetailHandleVector {                       // VC6 Dinkumware vector<CEnginePrimitiveHandle>: three words (12 bytes in the shipped build)
    CEnginePrimitiveHandle* m_pFirst;
    CEnginePrimitiveHandle* m_pLast;
    CEnginePrimitiveHandle* m_pEnd;
    CEnginePrimitiveHandle* begin() { return m_pFirst; }
    CEnginePrimitiveHandle* end() { return m_pLast; }
};




class CDrawQuestInfo { public:                            // PDB 116 bytes; retail members 4 lower from GuiMode on (the CDrawBase vector is 12 bytes)
    class CQuestInfoElement { public:                 // PDB 32 bytes, retail 0x1c
        virtual void v00();                            // slot 0
        virtual bool IsActive();                       // slot 1 (+0x04): false once the element has expired (Update removes it)
        virtual void Clear();                          // slot 2 (+0x08): release the element's primitives
        virtual long GetType();                        // slot 3 (+0x0c): 1 bar, 3 counter, 4 counter list, 5 tick, 6 mini-game bar
        long                ID;                        // +0x04
        long                ScriptID;                  // +0x08
        float               Scale;                     // +0x0c
        CRetailHandleVector PrimitiveHandles;          // +0x10
    };
    typedef std::list<CCountedPointer<CQuestInfoElement> > CElementList;
    void*               _vtable;                   // +0x00 CDrawBase vptr
    unsigned char       _base04[0x18 - 4];         // CDrawBase: PlayerGui .. Bank
    bool                Drawing;                   // +0x18
    CRetailHandleVector PrimitiveHandles;          // +0x1c (CDrawBase)
    long                GuiMode;                   // +0x28 (EPlayerGuiMode)
    float               FadeInTimer;               // +0x2c
    float               MiniModeTimer;             // +0x30
    bool                MiniMode;                  // +0x34
    long                FramesUntilMiniMode;       // +0x38
    long                MiniGameElementIndex;      // +0x3c
    void*               OracleSymbols;             // +0x40 list<long>: one sentinel pointer
    CRetailHandleVector OraclePrimitiveHandles;    // +0x44
    void*               Name;                      // +0x50 CWideString
    void*               Text;                      // +0x54 CWideString
    CElementList        Elements;                  // +0x58
    void DisplayQuestInfo(bool display);           // 0x00643F13
    void RemoveElement(long id);
};

void CDrawQuestInfo::RemoveElement(long id)
{
    CElementList* list = &Elements;
    for (CElementList::iterator it = list->begin(); it != list->end(); ++it) {
        CQuestInfoElement* element = (*it).Data;
        if (element->ID == id) {
            element->Clear();
            list->erase(it);
            break;
        }
    }
    if (list->empty())
        DisplayQuestInfo(false);
    std::for_each(PrimitiveHandles.begin(), PrimitiveHandles.end(), std::mem_fun_ref(&CEnginePrimitiveHandle::Clear));
}

}
#pragma optimize("y", on)   // the state at the end of the unit is the one VC7.1 compiles the template instances with
