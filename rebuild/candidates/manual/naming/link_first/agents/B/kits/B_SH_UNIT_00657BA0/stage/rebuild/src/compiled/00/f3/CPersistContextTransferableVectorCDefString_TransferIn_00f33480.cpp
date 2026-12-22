// CPersistContext_TransferableVector<CDefString>::TransferIn(CPersistContext& context, CStringParser& parser, long index) -- parses element `index` of the CDefString vector through an empty CPersistTraits<CDefString> (tail-jumps to 0x007E3820)
// Leaf: ?TransferIn@?$CPersistContext_TransferableVector@VCDefString@@@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F33480, a slot of the no-RTTI vtable at 0x01301C1C (slots: Size
// 0x00F33470, Resize, TransferOut 0x00F334A0, TransferIn 0x00F33480 -- the PDB method set of
// CPersistContext_TransferableVector<CDefString>, `?TransferIn@?$CPersistContext_TransferableVector@VCDefString@@@@...`).
// The wrapper is built by CPersistContext::Transfer<CDefString>(name, vector<CDefString>&) 0x00F333B0 for its
// text-load (0x009BB110) and text-save (0x009BAC80) arms. CDefString is one long (4-byte elements, `lea eax,[ecx+edx*4]`).
// The manifest label `CPersistContext_TransferableVector::vfunc_N` is propagated.
// Shape: retail TAIL-JUMPS (`mov [esp+0Ch],eax ; lea ecx,[esp+0Ch] ; jmp`): the empty traits object is homed in the
// dead index slot, which also becomes the callee's third argument. VC7.1 only emits that tail jump when the traits
// reader's body sits EARLIER in the same TU (an out-of-line `#pragma auto_inline(off)` stand-in that never touches
// `this`); with the reader only declared it keeps `push ; push ; push ; call ; ret 0Ch` (35 bytes v 25).
// B_SH_UNIT_00657BA0 (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; 0x007E3820 is called by its own name, and this private virtual is EAE, as in both PDBs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRING_CTOR_SETSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CPERSISTTRAITS_CDEFSTRING_TRANSFERIN_BODY
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
template<class T> void CPersistContext_TransferableVector<T>::TransferIn(CPersistContext& context, CStringParser& parser, long index)
{
    CPersistTraits<T> traits;
    traits.TransferIn(context, parser, (*TransVector)[index]);
}
template void CPersistContext_TransferableVector<CDefString>::TransferIn(CPersistContext&, CStringParser&, long);
