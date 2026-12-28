// 00ab37b0 CVertexStreamFormat::CalculateVertexSize
// Flags:
// Leaf: ?CalculateVertexSize@CVertexStreamFormat@@QBEKXZ
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Layout: real CBaseClass4 and STLport12-byte CArray DataElements4. Original
// CDataElement Register0/DataType4, size8; donor20-byteowner shrinks to16.
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_CVERTEXSTREAMFORMAT_GETDATATYPESIZE_DECL
#include "engine/CVertexShaderInput.h"

unsigned long CVertexStreamFormat::CalculateVertexSize() const
{
    unsigned long size = 0;
    for (unsigned long c_elem = 0; c_elem < DataElements.size(); ++c_elem)
        size += GetDataTypeSize(DataElements[c_elem].DataType);
    return size;
}

unsigned long FABLE_FASTCALL CVertexStreamFormat::GetDataTypeSize(EVertexStreamDataType type)
{
    switch (type) {
    case VERTEX_STREAM_DATA_TYPE_FLOAT1:       return 4;
    case VERTEX_STREAM_DATA_TYPE_D3DCOLOR:     return 4;
    case VERTEX_STREAM_DATA_TYPE_SHORT2:       return 4;
    case VERTEX_STREAM_DATA_TYPE_UVSHORT2:     return 4;
    case VERTEX_STREAM_DATA_TYPE_NORMSHORT2:   return 4;
    case VERTEX_STREAM_DATA_TYPE_NORMPACKED3:  return 4;
    case VERTEX_STREAM_DATA_TYPE_POSPACKED3:   return 4;
    case VERTEX_STREAM_DATA_TYPE_FLOAT2:       return 8;
    case VERTEX_STREAM_DATA_TYPE_SHORT4:       return 8;
    case VERTEX_STREAM_DATA_TYPE_NORMSHORT4:   return 8;
    case VERTEX_STREAM_DATA_TYPE_FLOAT3:       return 12;
    case VERTEX_STREAM_DATA_TYPE_FLOAT4:       return 16;
    case VERTEX_STREAM_DATA_TYPE_NORMSHORT1:   return 2;
    case VERTEX_STREAM_DATA_TYPE_NORMSHORT3:   return 6;
    }
    return 0;
}

void CVertexShaderInput::GenerateD3DDeclaration()
{
    unsigned long size = 0;
    long data_offset = 0;
    for (unsigned long c_stream = 0; c_stream < DataStreams.size(); ++c_stream)
    {
        const CStreamInfo& stream = DataStreams[c_stream];
        size += stream.StreamFormat.GetElementCount() + 1;
    }
    D3DDeclaration.resize(size);
    unsigned long dest_pos = 0;
    for (unsigned long c_stream = 0; c_stream < DataStreams.size(); ++c_stream)
    {
        const CStreamInfo& stream = DataStreams[c_stream];
        unsigned long no_elem = stream.StreamFormat.GetElementCount();
        for (unsigned long c_elem = 0; c_elem < no_elem; ++c_elem)
        {
            EVertexStreamDataType type = stream.StreamFormat.GetElementDataType(c_elem);
            long d3dtype = D3DTypes[type];
            if (d3dtype == -1)
            {
                D3DDeclaration.clear();
                return;
            }
            unsigned long reg = stream.StreamFormat.GetElementRegister(c_elem);
            _D3DVERTEXELEMENT9 ele;
            ele.Stream = (WORD)c_stream;
            ele.Offset = (WORD)data_offset;
            ele.Type = (BYTE)d3dtype;
            ele.Method = D3DDECLMETHOD_DEFAULT;
            ele.Usage = D3DDECLUSAGE_TEXCOORD;
            ele.UsageIndex = (BYTE)reg;
            D3DDeclaration[dest_pos++] = ele;
            data_offset += CVertexStreamFormat::GetDataTypeSize(type);
        }
    }
    _D3DVERTEXELEMENT9 ele = { 0xff, 0, D3DDECLTYPE_UNUSED, 0, 0, 0 };
    D3DDeclaration[dest_pos] = ele;
}
