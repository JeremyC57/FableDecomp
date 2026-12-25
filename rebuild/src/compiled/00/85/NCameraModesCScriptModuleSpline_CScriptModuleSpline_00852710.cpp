// Leaf: ??0CScriptModuleSpline@NCameraModes@@QAE@JJ@Z
// NCameraModes::CScriptModuleSpline::CScriptModuleSpline(long nodeToStartOn, long nodeToEndOn) -- CScriptModuleBase(), then the spline state: index 0, FOV 0.2, roll 0, both finished flags clear, the node range from the arguments
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00852710, length 53 bytes.
// Callees: CScriptModuleBase::CScriptModuleBase @ 0x005ED070. Vtable 0x01275A6C = NCameraModes::CScriptModuleSpline (rtti-vtables.tsv);
// the manifest label "CDataInputStream::CDataInputStream" is propagated from a same-shape body.
// Shape: CScriptModuleBase is 0x4C bytes; the zero floats and bools share the `xor eax,eax` register, the 0.2f
// member is a 10-byte immediate dword store (VC stores float constants as their bit pattern), the two long
// arguments are copied through ecx/eax. PDB NCameraModes::CScriptModuleSpline (100 bytes): Index +0x4c,
// CurrentSplineFOV +0x50, CurrentSplineRollAngle +0x54, ReallyFinished +0x58, FinishedSpline +0x59,
// NodeToStartOn +0x5c, NodeToEndOn +0x60.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULESPLINE
#include "engine/NCameraModes_CScriptModuleBase.h"

NCameraModes::CScriptModuleSpline::CScriptModuleSpline(long node_to_start_on, long node_to_end_on)
    : Index(0.0f), CurrentSplineFOV(0.2f), CurrentSplineRollAngle(0.0f), ReallyFinished(false), FinishedSpline(false),
      NodeToStartOn(node_to_start_on), NodeToEndOn(node_to_end_on)
{
}
