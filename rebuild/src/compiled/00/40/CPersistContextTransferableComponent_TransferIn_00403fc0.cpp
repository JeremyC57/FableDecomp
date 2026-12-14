// CPersistContext_TransferableComponent<bool>::TransferIn(CPersistContext&, CStringParser&) -- parses a bool into the target through a value-initialised CPersistTraits<bool> (0x00403FF0)
// Identity (NF385): retail vftable 0x0122D6C4 (RTTI CPersistContext_TransferableComponent<bool>) slot 1 = FableWin slot 1
// ?TransferIn@?$CPersistContext_TransferableComponent@_N@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z; both PDB name sets (main.obj).
// `this` is the shared engine/CPersistContext_TransferableComponent.h model ({vptr, T* Object +4}, private virtuals); the traits callee
// keeps its landed pointer spelling (its PDB spelling takes references: NAME_FIXES 0x00403FF0).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00403FC0, 36 bytes (+12 int3 padding).
// Callee: 0x00403FF0 CPersistTraits<bool>::TransferIn(CPersistContext*, CStringParser*, bool*) (__fastcall;
// it never reads `this`).
//
// Persist READ hook (vtable slot 1) of a bool transferable component (PDB:
// CPersistContext_TransferableComponent<bool> { vptr; bool* Object; }). A CPersistTraits<bool> is built
// in the `push ecx` frame slot and its TransferIn reads "TRUE"/"FALSE" from the parser into *Object.
// Shape: retail zero-fills the traits slot as a DWORD (`xor eax,eax ; mov [esp],eax`) and then stores the
// bool byte (`mov byte ptr [esp],al`) before the member load: a value-initialised 4-byte POD traits object
// (`= CPersistTraits<bool>()`, the dword store) followed by `DefaultVal = bool()` (the byte store). A 1-byte
// traits object gives only `xor al,al ; mov byte ptr [esp],al`; a user ctor sinks the byte store below the
// pushes. The same bytes come from a 4-byte traits ctor `{ memset(this, 0, sizeof(*this)); DefaultVal = T(); }`
// or a `union { T DefaultVal; unsigned long Raw; }` zeroed through Raw.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00403fc0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?TransferIn@?$CPersistContext_TransferableComponent@_N@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z
// Flags: /O2 /Oy /W3
// Inferred: the existing word-sized temporary is local storage. FableWin TPI
// D54F gives the traits class itself one byte. Only its first member is active.
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQUALSCI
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


#include "engine/CPersistContext_TransferableComponent.h"

template<> void CPersistContext_TransferableComponent<bool>::TransferIn(CPersistContext& context, CStringParser& parser)
{
    union { CPersistTraits<bool> value; unsigned int word; } storage = {{}};
    storage.value.DefaultVal = bool();
    storage.value.TransferIn(context, parser, *Object);
}
