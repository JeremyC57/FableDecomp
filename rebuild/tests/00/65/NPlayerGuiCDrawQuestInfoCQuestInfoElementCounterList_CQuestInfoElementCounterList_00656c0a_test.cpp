// Behaviour test for 0x00656C0A NPlayerGui::CDrawQuestInfo::CQuestInfoElementCounterList::CQuestInfoElementCounterList (P4A_VFT1): links the row object. The base element's
// constructor and the class's virtuals are defined here; the object is built in static storage (no destructor runs). Checks: the base
// gets the scale, the members take the arguments and zeros, the vptr is the class's own and slot 3 (GetType) is the class's.
#define FABLE_RETAIL_CDRAWQUESTINFO_COUNTERLIST_CTOR
#define FABLE_RETAIL_QUEST_INFO_ADD_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23
#include "engine/EGameAction.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_COUNTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include <stdio.h>
#include <new>
// The base element's implicit destructor (an unreferenced COMDAT in the row object) calls the out-of-line vector destructor.
namespace std { template<> _Vector_base<CEnginePrimitiveHandle,allocator<CEnginePrimitiveHandle> >::~_Vector_base() { } template<> vector<CEnginePrimitiveHandle>::~vector() { } }
static float g_scale = 0; static int g_base = 0; static const void* g_baseVptr = 0;
NPlayerGui::CDrawQuestInfo::CQuestInfoElement::CQuestInfoElement(float scale) { g_scale = scale; ++g_base; g_baseVptr = *(const void* const*)this; }
bool NPlayerGui::CDrawQuestInfo::CQuestInfoElement::Update() { return false; }
void NPlayerGui::CDrawQuestInfo::CQuestInfoElement::Clear() { }
float NPlayerGui::CDrawQuestInfo::CQuestInfoElementCounterList::DrawAt(const C2DVector&, const CEnginePrimitivePrepareInfo&) { return 0.0f; }
NPlayerGui::CDrawQuestInfo::EElementType NPlayerGui::CDrawQuestInfo::CQuestInfoElementCounterList::GetType() const { return (EElementType)42; }
static double g_obj[(sizeof(NPlayerGui::CDrawQuestInfo::CQuestInfoElementCounterList) + 7) / 8];
static double g_counterStore[4];
int main(void)
{
    NPlayerGui::CDrawQuestInfo::CQuestInfoElementCounterList* p = new (g_obj) NPlayerGui::CDrawQuestInfo::CQuestInfoElementCounterList(4, 9, 2.5f);
    NPlayerGui::CDrawQuestInfo::CQuestInfoElement* b = p;
    int ok = (void*)p == (void*)g_obj && g_base == 1 && g_scale == 2.5f && p->Graphic == 4 && p->Value == 0 && p->MaxValue == 9;
    ok = ok && *(const void* const*)g_obj != g_baseVptr && (int)b->GetType() == 42;
    if (ok) { printf("00656c0a_TEST PASS\n"); return 0; }
    printf("00656c0a_TEST FAIL\n");
    return 1;
}
