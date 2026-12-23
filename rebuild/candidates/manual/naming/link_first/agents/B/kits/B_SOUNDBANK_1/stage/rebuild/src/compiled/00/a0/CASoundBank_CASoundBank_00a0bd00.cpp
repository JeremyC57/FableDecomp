// CASoundBank::CASoundBank() -- default constructor: the CBaseClassNonCopyable base, the table of CASoundBank, a null PSymbolMap
// Leaf: ??0CASoundBank@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0BD00, 26 bytes, thiscall, returns this. Callee: CBaseClassNonCopyable() 0x0099A2F0.
// Identity: stores the table 0x0129C9AC (RTTI .?AVCASoundBank@@ : CBaseClassNonCopyable : CBaseClass). Nothing in retail refers to it: it is the
//   COMDAT copy of a constructor that its users expand (0x00A0BAC0). Ego_r.pdb flags it compiler-generated; the header writes it out inline.
#define FABLE_RETAIL_CASOUNDBANK_SYMBOLMAP
#define FABLE_RETAIL_CASOUNDBANK_CTOR
#include "engine/CASoundBank.h"

namespace {
// Fidelity: scaffolding, not retail. The class is abstract; constructing it in place makes the compiler write the inline constructor out. Internal to this TU, never called.
void ConstructOne(CASoundBank* bank) { bank->CASoundBank::CASoundBank(); }
// The call keeps the implicit destructor expanded in the deleting destructor that the class table brings along (0x00A0BD80).
void DestroyOne(CASoundBank* bank) { bank->CASoundBank::~CASoundBank(); }
}
