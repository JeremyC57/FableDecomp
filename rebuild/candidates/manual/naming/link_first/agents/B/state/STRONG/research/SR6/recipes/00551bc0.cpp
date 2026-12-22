// Leaf: ?ConstructVerticalLine@CTable@NUISystem@@MAEXV?$CCountedPointer@VCComponent@NUISystem@@@@0AAVC2DVector@@KK@Z
#define FABLE_RETAIL_COMPONENT_COUNTED_POINTER_OWNERS_PASS32
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTABLE_CONSTRUCT
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#include "engine/NUISystem_CTable.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CUIState.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_algorithm.h"
namespace NUISystem {
void CTable::ConstructVerticalLine(CCountedPointer<CComponent> sprite, CCountedPointer<CComponent> separation, C2DVector& position, unsigned long count, unsigned long separationOffset)
{
    C2DVector at = position;
    CCountedPointer<CComponent> line(CManager::GetInstance()->CreateComponent(sprite->GetDefIndex()));
    line->GetStates()[0].Zoom.Y = (float)count;
    line->Initialise();
    line->SetPosition(at);
    line->GetStates()[0].Position = at;
    Children.push_back(line);
    at.Y += sprite->GetSize().Y;
    for (unsigned long i = 0; i < count; ++i) {
        unsigned long key = i - separationOffset;
        if (separation.Data && std::find(PHorizontalSeparations->begin(), PHorizontalSeparations->end(), key) != PHorizontalSeparations->end()) {
            CComponent* component = CManager::GetInstance()->CreateComponent(separation->GetDefIndex());
#pragma inline_depth(0)
            CCountedPointer<CComponent> child(component);
#pragma inline_depth()
            child->Initialise();
            child->SetPosition(at);
            child->GetStates()[0].Position = at;
            Children.push_back(child);
            at.Y += separation->GetSize().Y;
        }
    }
}
}
