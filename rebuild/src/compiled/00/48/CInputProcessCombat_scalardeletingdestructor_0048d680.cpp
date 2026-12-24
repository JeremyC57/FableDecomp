// CInputProcessCombat::`scalar deleting destructor'(unsigned int flags) -- compiler-generated: the implicit destructor written out (the deque of the position
//   tracker, then ~CAInputProcess), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCInputProcessCombat@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048D680, 40 bytes, thiscall, `ret 4`; reached only through slot 0 of the class table 0x012380B4.
// Identity: the RTTI locator before that table names .?AVCInputProcessCombat@@. FableWin.pdb: PositionTracker.RecentPositions at +0x28 is a deque<C2DVector>.
// Callees: ~deque<C2DVector> 0x0048D520 (+0x28), CAInputProcess::~CAInputProcess 0x00A0D3D0, operator delete 0x00BFE9BC.
// Class table: engine/CInputProcessCombat.h declares the nine slots (FABLE_RETAIL_INPUTPROCESS_VTABLE).
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#define FABLE_RETAIL_CJOYSTICKPOSITIONTRACKER_DEQUE_MEMBER
#define FABLE_RETAIL_STLP_DEQUE_DTOR_DECL_ONLY
#include "engine/CInputProcessCombat.h"
namespace {
// Fidelity: scaffolding, not retail: builds the class, so that VC7.1 emits its table and with it the row's leaf. Never called.
CInputProcessCombat* EmitTable_0048d680(const CInputProcessGameBaseInit& init)
{
    return new CInputProcessCombat(init);
}
}
