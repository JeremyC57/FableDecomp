// CGenericException::CGenericException(const char* text) -- an empty class: the text goes to the empty constructor of CExceptionBase
// Leaf: ??0CGenericException@@QAE@PBD@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FAC70, 5 bytes (`mov eax,ecx ; ret 4`). Called from 0x00A44794 and 0x00A44818 only
//   (CSuspendableProcessMicrothread's constructor and Restart), each time with a text and before a throw with throw info 0x013692F8 (CGenericException).
// Identity: Ego_r.pdb 0x004CE660 / FableWin.pdb 0x01C7D290 ??0CGenericException@@QAE@PBD@Z. In Ego_r it follows C2DBoxI::ContainsPoint and
//   C2DBoxI::Overlapping, in retail 0x004FAB10 and 0x004FAB40. The label CFourierAnalysis came from a function with the same bytes.
// Body: the inline constructor of engine/CGenericException.h, the one CWorldMap::GetLevelFilesFromWorldFile 0x00501D30 also throws with.
#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS   // CExceptionBase(const char*)
#define FABLE_RETAIL_CGENERICEXCEPTION_TEXT_CTOR
#include "engine/CGenericException.h"

namespace {   // Fidelity: scaffolding, not retail: one use makes this object emit the inline constructor; never called
CGenericException MakeOne(const char* text) { return CGenericException(text); }
}
