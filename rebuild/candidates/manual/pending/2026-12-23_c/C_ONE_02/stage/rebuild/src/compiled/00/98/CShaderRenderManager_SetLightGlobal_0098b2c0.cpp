// CShaderRenderManager::SetLightGlobal(unsigned long index, const C4DVector& value) -- grow the light-global constants if needed, set one of them and mark them dirty
// Leaf: ?SetLightGlobal@CShaderRenderManager@@QAEXKABVC4DVector@@@Z
// Name: Ego_r.pdb and FableWin.pdb, public.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098B2C0, 201 bytes, `ret 8`.
// Callees: vector<C4DVector>::erase 0x0098CF70, vector<C4DVector>::_M_fill_insert 0x0098D360; the new elements are (0,0,0,1).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CSHADERRENDERMANAGER
#include "engine/CShaderRenderManager.h"

void CShaderRenderManager::SetLightGlobal(unsigned long index, const C4DVector& value)
{
    unsigned long count = index + 1;
    if (count <= LightGlobals.size())
        count = LightGlobals.size();
    LightGlobals.resize(count, C4DVector(0.0f,0.0f,0.0f,1.0f));
    LightGlobals[index] = value;
    UpdateFlags |= 0x400;
}
