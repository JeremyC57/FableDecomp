#pragma optimize("s", on)
// NPlayerGui::CDrawQuestInfo::Clear() -- clear every element (slot 2) and erase it from the list, then hide the quest info display
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00647319, length 62 bytes.
// Leaf: ?Clear@CDrawQuestInfo@NPlayerGui@@QAEXXZ
// Callees: CQuestInfoElement::Clear (slot 2, virtual), list<CCountedPointer<CQuestInfoElement>>::erase(iterator) @ 0x00655EEA (the iterator by value built in its argument slot, the result iterator through a hidden pointer into the 4-byte local opened by the leading `push ecx`), CDrawQuestInfo::DisplayQuestInfo(bool) @ 0x00643F13 (false).
// Layout: PDB CDrawQuestInfo (116 bytes): GuiMode +0x2c, FadeInTimer +0x30, MiniModeTimer +0x34, MiniMode +0x38, FramesUntilMiniMode +0x3c,
// MiniGameElementIndex +0x40, OracleSymbols +0x44, OraclePrimitiveHandles +0x50, Name +0x60, Text +0x64, Elements +0x68 -- retail 4 lower up to
// the oracle list and 0x10 lower for Elements (+0x58): the CDrawBase vector, the list and the vector are 12/4/12 bytes in the shipped build.
// The element list holds CCountedPointer<CQuestInfoElement> values (object at node +8, block at +0xc); the elements are polymorphic with
// GetType() in slot 3. Derived layouts (PDB, retail 4 lower after the base's handle vector): Bar Colour/FadeColour +0x28/+0x2c, ThingValid +0x38,
// PThing +0x39; Counter Value/MaxValue +0x24/+0x28; CounterList Value/MaxValue +0x20/+0x24; Tick Ticked +0x24; MiniGameBar Type +0x1c, Colour +0x24, Updatable +0x2c.
// Shape: a top-tested `while (!empty())` on a named pointer to the list (`lea esi,[edi+58h]`), the front element re-read from the list for the virtual call and again for the erase argument.
class CRGBColour { public: unsigned char R, G, B, A; };

#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ERASE_DECL
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
namespace NPlayerGui {

struct CRetailHandleVector {                       // VC6 Dinkumware vector<CEnginePrimitiveHandle>: three words (12 bytes in the shipped build)
    void* m_pFirst;
    void* m_pLast;
    void* m_pEnd;
};




class CDrawQuestInfo { public:                            // PDB 116 bytes; retail members 4 lower from GuiMode on (the CDrawBase vector is 12 bytes), see the header comment
    class CQuestInfoElement { public:                         // NPlayerGui::CDrawQuestInfo::CQuestInfoElement (PDB 32 bytes, retail 0x1c)
        virtual void v00();                            // slot 0
        virtual bool IsActive();                       // slot 1 (+0x04): false once the element has expired (Update removes it)
        virtual void Clear();                          // slot 2 (+0x08): release the element's primitives
        virtual long GetType();                        // slot 3 (+0x0c): 1 bar, 3 counter, 4 counter list, 5 tick, 6 mini-game bar
        long                ID;                        // +0x04
        long                ScriptID;                  // +0x08
        float               Scale;                     // +0x0c
        CRetailHandleVector PrimitiveHandles;          // +0x10
    };
    unsigned char       _pad[0x28];                // CDrawBase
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
    std::list<CCountedPointer<CQuestInfoElement> >  Elements;                  // +0x58
    void DisplayQuestInfo(bool display);           // 0x00643F13
    void RemoveElement(long id);                   // 0x00647357
    void Clear();
};

void CDrawQuestInfo::Clear()
{
    std::list<CCountedPointer<CQuestInfoElement> >* list = &Elements;
    while (!Elements.empty()) {
        (*list->begin())->Clear();
        list->erase(list->begin());
    }
    DisplayQuestInfo(false);

}

}
