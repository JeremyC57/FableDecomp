import sys
W = sys.argv[1]
DEFS = """#define FABLE_RETAIL_QUEST_INFO_ADD_PASS33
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
"""
rows = [
 dict(a="00656ba2", f="NPlayerGuiCDrawQuestInfoCQuestInfoElementCounter_CQuestInfoElementCounter_00656ba2", c="CQuestInfoElementCounter",
      vt="0125A4F0", leaf="??0CQuestInfoElementCounter@CDrawQuestInfo@NPlayerGui@@QAE@ABVCCounter@@JM@Z", er="0069900F", fw="020EA7F7",
      sig="const CCounter& counter, long graphic, float scale", init="PCounter(&counter), Graphic(graphic), Value(0), MaxValue(0)",
      was="??0CQuestInfoElementCounter@NPlayerGui@@QAE@JJM@Z (long count, long total, float height)", extra="", wit="0x0064F9A7 AddCounter",
      slots="slot 0 DrawAt 0x006509F8, slot 1 CQuestInfoElement::Update 0x006567B8, slot 2 CQuestInfoElement::Clear 0x00644FE5, slot 3 GetType 0x00656BD4",
      desc="base element(scale), the counter's address and the graphic stored, Value and MaxValue zeroed, own vtable",
      targs="(const CCounter&)*(const CCounter*)g_counterStore, 7, 12.5f", tchk="p->PCounter == (const CCounter*)g_counterStore && p->Graphic == 7 && p->Value == 0 && p->MaxValue == 0"),
 dict(a="00656bd8", f="NPlayerGuiCDrawQuestInfoCQuestInfoElementCounter_CQuestInfoElementCounter_00656bd8", c="CQuestInfoElementCounter",
      vt="0125A4F0", leaf="??0CQuestInfoElementCounter@CDrawQuestInfo@NPlayerGui@@QAE@JJM@Z", er="00699046", fw="020EA94A",
      sig="long graphic, long maximum, float scale", init="PCounter(0), Graphic(graphic), Value(0), MaxValue(maximum)",
      was="??0CQuestInfoElementCounter@NPlayerGui@@QAE@KKM@Z (unsigned long, unsigned long, float; types were descriptive)", extra="", wit="0x0064FA0F",
      slots="slot 0 DrawAt 0x006509F8, slot 1 CQuestInfoElement::Update 0x006567B8, slot 2 CQuestInfoElement::Clear 0x00644FE5, slot 3 GetType 0x00656BD4",
      desc="base element(scale), no counter, the graphic and the maximum stored, Value zeroed, own vtable",
      targs="6, 2, 8.0f", tchk="p->PCounter == 0 && p->Graphic == 6 && p->Value == 0 && p->MaxValue == 2"),
 dict(a="00656c0a", f="NPlayerGuiCDrawQuestInfoCQuestInfoElementCounterList_CQuestInfoElementCounterList_00656c0a", c="CQuestInfoElementCounterList",
      vt="0125A504", leaf="??0CQuestInfoElementCounterList@CDrawQuestInfo@NPlayerGui@@QAE@JJM@Z", er="0069907D", fw="020EAA8E",
      sig="long graphic, long maxValue, float scale", init="Graphic(graphic), Value(0), MaxValue(maxValue)",
      was="??0CQuestInfoElementCounterList@NPlayerGui@@QAE@JJM@Z", extra="#define FABLE_RETAIL_CDRAWQUESTINFO_COUNTERLIST_CTOR\n", wit="0x0064FA77",
      slots="slot 0 DrawAt 0x00650C1D, slot 1 CQuestInfoElement::Update 0x006567B8, slot 2 CQuestInfoElement::Clear 0x00644FE5, slot 3 GetType 0x00656C38",
      desc="base element(scale), the graphic and the maximum stored around a zeroed Value, own vtable",
      targs="4, 9, 2.5f", tchk="p->Graphic == 4 && p->Value == 0 && p->MaxValue == 9"),
]
for r in rows:
    a = r["a"]; A = a.upper(); c = r["c"]
    src = f"""#pragma optimize("s", on)
// NPlayerGui::CDrawQuestInfo::{c}::{c}({r['sig']}) -- {r['desc']}
// Leaf: {r['leaf']}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{A}; size-optimised TU as before (`and dword ptr [..],0` zero stores; the row's pragma is HEAD's).
// Callees: CQuestInfoElement::CQuestInfoElement(float) ??0CQuestInfoElement@CDrawQuestInfo@NPlayerGui@@QAE@M@Z @ 0x00656795 (float pushed
//   as a copy: `fld [esp+0Ch] ; push ecx ; fstp [esp]`).
// Names (P4A_VFT1, PLAN4 ruling R3): the constructor is Ego_r.pdb (0x{r['er']}) / FableWin.pdb (0x{r['fw']}) public {r['leaf']}, and the
//   table already binds that spelling here (witness {r['wit']}). The class scope is NPlayerGui::CDrawQuestInfo::{c} in both PDBs'
//   type records (TPI unique name V{c}@CDrawQuestInfo@NPlayerGui@@) and in retail RTTI .?AV{c}@CDrawQuestInfo@NPlayerGui@@
//   (vftable 0x{r['vt']}), so the vftable is ??_7{c}@CDrawQuestInfo@NPlayerGui@@6B@.
// Vftable slots (rtti-vtables-full.tsv, all landed under these names): {r['slots']}.
// Layout and members: engine/NPlayerGui_CDrawQuestInfo.h (Ego_r member names; the base element is 0x1c bytes in retail).
// Was a local model (struct CQuestInfoElement / {c} with a placeholder v00 and descriptive members) emitting
//   {r['was']} and ??_7{c}@NPlayerGui@@6B@.
{r['extra']}{DEFS}#include "engine/NPlayerGui_CDrawQuestInfo.h"
namespace NPlayerGui {{
CDrawQuestInfo::{c}::{c}({r['sig']})
    : CQuestInfoElement(scale), {r['init']}
{{
}}
}}
"""
    test = f"""// Behaviour test for 0x{A} NPlayerGui::CDrawQuestInfo::{c}::{c} (P4A_VFT1): links the row object. The base element's
// constructor and the class's virtuals are defined here; the object is built in static storage (no destructor runs). Checks: the base
// gets the scale, the members take the arguments and zeros, the vptr is the class's own and slot 3 (GetType) is the class's.
{r['extra']}{DEFS}#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include <stdio.h>
#include <new>
// The base element's implicit destructor (an unreferenced COMDAT in the row object) calls the out-of-line vector destructor.
namespace std {{ template<> _Vector_base<CEnginePrimitiveHandle,allocator<CEnginePrimitiveHandle> >::~_Vector_base() {{ }} template<> vector<CEnginePrimitiveHandle>::~vector() {{ }} }}
static float g_scale = 0; static int g_base = 0; static const void* g_baseVptr = 0;
NPlayerGui::CDrawQuestInfo::CQuestInfoElement::CQuestInfoElement(float scale) {{ g_scale = scale; ++g_base; g_baseVptr = *(const void* const*)this; }}
bool NPlayerGui::CDrawQuestInfo::CQuestInfoElement::Update() {{ return false; }}
void NPlayerGui::CDrawQuestInfo::CQuestInfoElement::Clear() {{ }}
float NPlayerGui::CDrawQuestInfo::{c}::DrawAt(const C2DVector&, const CEnginePrimitivePrepareInfo&) {{ return 0.0f; }}
NPlayerGui::CDrawQuestInfo::EElementType NPlayerGui::CDrawQuestInfo::{c}::GetType() const {{ return (EElementType)42; }}
static double g_obj[(sizeof(NPlayerGui::CDrawQuestInfo::{c}) + 7) / 8];
static double g_counterStore[4];
int main(void)
{{
    NPlayerGui::CDrawQuestInfo::{c}* p = new (g_obj) NPlayerGui::CDrawQuestInfo::{c}({r['targs']});
    NPlayerGui::CDrawQuestInfo::CQuestInfoElement* b = p;
    int ok = (void*)p == (void*)g_obj && g_base == 1 && g_scale == {r['targs'].split(', ')[-1]} && {r['tchk']};
    ok = ok && *(const void* const*)g_obj != g_baseVptr && (int)b->GetType() == 42;
    if (ok) {{ printf("{a}_TEST PASS\\n"); return 0; }}
    printf("{a}_TEST FAIL\\n");
    return 1;
}}
"""
    open(f"{W}/rebuild/src/compiled/00/65/{r['f']}.cpp", "w", newline="\n").write(src)
    open(f"{W}/rebuild/tests/00/65/{r['f']}_test.cpp", "w", newline="\n").write(test)
    print("wrote", a)
