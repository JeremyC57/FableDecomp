// CVertexStreamFormat::AddDataElement(unsigned long Register, EVertexStreamDataType DataType) -- append one stream element: STLport push_back into DataElements
// Leaf: ?AddDataElement@CVertexStreamFormat@@QAEXKW4EVertexStreamDataType@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AB3810, 83 bytes, `ret 8`. Callee: vector<CDataElement>::_M_insert_overflow 0x00AB4150 (malloc / free, no exception).
// Shape: the growth body is visible and out of line, as in the retail unit, so its copy here is the one 0x00AB4150 holds.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/CVertexStreamFormat.h"
void CVertexStreamFormat::AddDataElement(unsigned long reg, EVertexStreamDataType type)
{
    DataElements.push_back(CDataElement(reg, type));
}
