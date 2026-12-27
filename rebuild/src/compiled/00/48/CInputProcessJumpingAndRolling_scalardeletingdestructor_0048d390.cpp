// CInputProcessJumpingAndRolling::`scalar deleting destructor'(unsigned int) -- destroys the two lists, calls ~CAInputProcess, then operator delete when bit 0 of the flags is set
// Leaf: ??_GCInputProcessJumpingAndRolling@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048D390, 48 bytes, thiscall, `ret 4`; slot 0 of the class table 0x01238050 (RTTI: CInputProcessJumpingAndRolling : CInputProcessGameBase : CAInputProcess).
// Callees: ~_List_base<C3DVector> 0x0048CA60, ~_List_base<pair<C2DVector,long> > 0x0048CA00, CAInputProcess::~CAInputProcess 0x00A0D3D0, operator delete 0x00BFE9BC.
// No class table is stored: the destructor of the class and that of its base CInputProcessGameBase are made by the compiler.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#define FABLE_RETAIL_CINPUTPROCESSJUMPINGANDROLLING_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY           // ~_List_base: 0x0048CA00, 0x0048CA60
#include "engine/CInputProcessJumpingAndRolling.h"

namespace {
// The class table, and with it the deleting destructor, is written where the class is constructed.
CInputProcessJumpingAndRolling* EmitTable_0048d390(const CInputProcessGameBaseInit& init)
{
    return new CInputProcessJumpingAndRolling(init);
}
}
