// CTCCameraPointScriptedSpline::AddAnimIndexToAvailableAnimList(long anim_index) -- adds an animation index to the spline's ValidAnimList
// Leaf: ?AddAnimIndexToAvailableAnimList@CTCCameraPointScriptedSpline@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0075DCF0, 30 bytes, `ret 4`.
// Callee: set<long> tree insert_unique 0x00512DA0 on this+0xC0 (the pair<iterator,bool> result through a hidden pointer, discarded).
// Identity (DEF69, PRIORITY nfb21 / D-DEF64-6): was the propagated label CTCLook::IsTurningBody (self ?IsTurningBody@CTCLook@@QAE_NUArg@@@Z, calling a
//   made-up ?Compute@SubObj@@QAE_NPAULoc@@PAUArg@@@Z). Evidence: (1) +0xC0 is CTCCameraPointScriptedSpline::ValidAnimList, a set<long> (Ego_r.pdb
//   layout; engine/CTCCameraPointScriptedSpline.h asserts the retail offset), and the neighbours 0x0075D8B0 IsCombatSplineValidForAnimAndThing and
//   0x0075DDF0 UpdateSplines are the same class; (2) Ego_r.pdb 0x0076D630 and FableWin.pdb 0x025CAEB0 both carry
//   ?AddAnimIndexToAvailableAnimList@CTCCameraPointScriptedSpline@@QAEXJ@Z, the class's only void(long) member (Ego_r order: just before RemoveAnimIndices / UpdateSplines).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_SET                      // STLport set insert(const value_type&)
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_ISCOMBATSPLINE
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_VALIDANIMLIST
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_ADDANIMINDEX
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CTCCameraPointScriptedSpline.h"

void CTCCameraPointScriptedSpline::AddAnimIndexToAvailableAnimList(long anim_index)
{
    ValidAnimList.insert(anim_index);
}
