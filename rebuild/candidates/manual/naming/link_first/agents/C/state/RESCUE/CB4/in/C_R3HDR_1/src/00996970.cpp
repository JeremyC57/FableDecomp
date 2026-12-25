// CDataOutputStream::CopyFrom(CDataInputStream& in, unsigned long size) -- copies `size` bytes of the input stream into this stream
// Leaf: ?CopyFrom@CDataOutputStream@@QAEXAAVCDataInputStream@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00996970, length 18 bytes, `ret 8`.
// Identity: Ego_r.pdb 0x00AFEAC0 / FableWin.pdb 0x03083640. The only caller, CDefStringTable::ReadTable 0x009D4AB0, passes its string stream,
// the input stream and the byte count. Callee: CDataInputStream::CopyTo(CDataOutputStream&, unsigned long) 0x009964E0.
#include "fable_string.h"
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_COPYTO
#include "engine/CDataInputStream.h"
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_COPYFROM
#include "engine/CDataOutputStream.h"

void CDataOutputStream::CopyFrom(CDataInputStream& in, unsigned long size)
{
    in.CopyTo(*this, size);
}
