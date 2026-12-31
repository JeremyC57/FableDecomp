#ifndef FABLE_ENGINE_CVERTEXSTREAMCONVERTER_H
#define FABLE_ENGINE_CVERTEXSTREAMCONVERTER_H
// CVertexStreamConverter: no members (Ego_r.pdb, sizeof 1); names and access as Ego_r.pdb and FableWin.pdb have them.
#include "rebuild_abi.h"
#include "engine/CVertexStreamFormat.h"
class C4DVector;
class CVertexCompressionParams;
class CVertexStreamConverter {
public:
    CVertexStreamConverter();                                            // 0x00AC44C0
    void ConvertStream(const void* source, long source_stride, const CVertexStreamFormat& source_format, void* dest, long dest_stride,
                       const CVertexStreamFormat& dest_format, unsigned long count, const CVertexCompressionParams& params);    // 0x00AC4D70
private:
    void ConvertFrom(const char* data, EVertexStreamDataType type, C4DVector& value, const CVertexCompressionParams& params);       // 0x00AC44D0
    void ConvertTo(char* data, EVertexStreamDataType type, const C4DVector& value, const CVertexCompressionParams& params);         // 0x00AC4910
};
#endif
