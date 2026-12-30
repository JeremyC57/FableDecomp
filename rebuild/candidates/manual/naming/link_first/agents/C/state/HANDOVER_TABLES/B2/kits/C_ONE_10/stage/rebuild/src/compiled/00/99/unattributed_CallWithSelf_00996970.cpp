// CDataOutputStream::CopyFrom(CDataInputStream& input, unsigned long size) -- the input writes itself into this stream
// Leaf: ?CopyFrom@CDataOutputStream@@QAEXAAVCDataInputStream@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00996970, oracle length 18 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
// The manifest label for this body is propagated across byte-identical bodies and is NOT trusted;
// the class is modelled from the bytes only and the name below describes what the code does.
//
// Retail bytes:  mov eax,[esp+8] ; push eax ; push ecx ; mov ecx,[esp+0Ch] ; call CopyTo ; ret 8
// The receiver hands itself and its second argument to a two-argument __fastcall method
// @ 0x009964E0 on its first argument.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_COPYFROM_ONE
#define FABLE_RETAIL_CDATAINPUTSTREAM_FLAT_COPYTO_ONE
#include "engine/CDataOutputStream.h"
#include "engine/CDataInputStream.h"

void CDataOutputStream::CopyFrom(CDataInputStream& input, unsigned long size)
{
    input.CopyTo(*this, size);
}
