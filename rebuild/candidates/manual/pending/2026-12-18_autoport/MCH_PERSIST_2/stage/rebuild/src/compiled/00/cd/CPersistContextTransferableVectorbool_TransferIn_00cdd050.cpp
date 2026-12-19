// Leaf: ?TransferIn@?$CPersistContext_TransferableVector@_N@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z
// CPersistContext_TransferableVector<bool>::TransferIn(CPersistContext& context, CStringParser& parser, long index) -- text persistence of one element: hand element [index] of the wrapped vector<bool> to CPersistTraits<bool>::TransferIn (0x00403FF0)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CDD050, 22 bytes (+10 int3 padding), thiscall; ends in `jmp 0x00403FF0`.
// Identity: vtable 0x012C2EDC (RTTI CPersistContext_TransferableVector<bool>) slot 3; the leaf spelling is in Ego_r.pdb and FableWin.pdb.
// Callee: 0x00403FF0 CPersistTraits<bool>::TransferIn(CPersistContext&, CStringParser&, bool&) (thiscall; it never reads `this`).
// Shape: retail builds no frame. It stores &(*TransVector)[index] into the incoming index slot (the outgoing third argument of the
//   tail call), points ecx at that same slot (the home VC7.1 gives the traits object) and jumps to the reader.
// Lever: the reader's inline body is visible in the TU, as in retail's header (the member specialisation below is the text of the landed
//   home row 0x00403FF0, same define set). With the body visible VC7.1 drops the traits constructor's dead store, homes the object in
//   the dead argument slot and tail-calls; with a declaration only it builds a frame and calls (38 bytes).
//   The object's pick-any copy of the reader is byte-identical to the home 0x00403FF0 (pk EQ).
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQUALSCI
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_EMPTY_DTOR
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_NOINLINE_COMPARE_ZERO
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY

#define FABLE_RETAIL_OPINION_FILTER_PASS27
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_CPERSISTCONTEXT_PEEKPSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL
#define FABLE_RETAIL_CPERSISTTRAITS_FLOAT_TRANSFERIN_BODY
#include <string.h>
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"

template<> inline void CPersistTraits<bool>::TransferIn(CPersistContext& context, CStringParser& parser, bool& value)
{
    CCharString token = parser.ReadAsString();
    if (token.EqualsCaseInsensitive("TRUE") || token.EqualsCaseInsensitive("BTRUE"))
        value = true;
    else if (token.EqualsCaseInsensitive("FALSE") || token.EqualsCaseInsensitive("BFALSE"))
        value = false;
    else
        context.PersistError(parser, "Unknown boolean value entry " + token);
}


#include "engine/CPersistContext_TransferableVector.h"
template <class T>
void CPersistContext_TransferableVector<T>::TransferIn(CPersistContext& context, CStringParser& parser, long index)
{
    CPersistTraits<T> traits;
    traits.TransferIn(context, parser, (*TransVector)[index]);
}
template void CPersistContext_TransferableVector<bool>::TransferIn(CPersistContext&, CStringParser&, long);
