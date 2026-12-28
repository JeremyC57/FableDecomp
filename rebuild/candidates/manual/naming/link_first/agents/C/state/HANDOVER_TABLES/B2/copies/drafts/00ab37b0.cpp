// 00ab37b0 CVertexStreamFormat::CalculateVertexSize
// Flags:
// Leaf: ?CalculateVertexSize@CVertexStreamFormat@@QBEKXZ
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
#ifndef _MSC_VER
#define __fastcall
#endif
enum EVertexStreamDataType {   // Ego_d.pdb enumerators, as in engine/CVertexStreamFormat.h
    VERTEX_STREAM_DATA_TYPE_FLOAT1 = 0, VERTEX_STREAM_DATA_TYPE_FLOAT2 = 1, VERTEX_STREAM_DATA_TYPE_FLOAT3 = 2, VERTEX_STREAM_DATA_TYPE_FLOAT4 = 3, VERTEX_STREAM_DATA_TYPE_D3DCOLOR = 4, VERTEX_STREAM_DATA_TYPE_SHORT2 = 5,
    VERTEX_STREAM_DATA_TYPE_SHORT4 = 6, VERTEX_STREAM_DATA_TYPE_UVSHORT2 = 7, VERTEX_STREAM_DATA_TYPE_NORMSHORT1 = 8, VERTEX_STREAM_DATA_TYPE_NORMSHORT2 = 9, VERTEX_STREAM_DATA_TYPE_NORMSHORT3 = 10, VERTEX_STREAM_DATA_TYPE_NORMSHORT4 = 11,
    VERTEX_STREAM_DATA_TYPE_NORMPACKED3 = 12, VERTEX_STREAM_DATA_TYPE_POSPACKED3 = 13
};
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
#include "engine/CArray.h"
// Layout: real CBaseClass4 and STLport12-byte CArray DataElements4. Original
// CDataElement Register0/DataType4, size8; donor20-byteowner shrinks to16.
class CVertexStreamFormat:public CBaseClass{public:
 class CDataElement{public:unsigned long Register;EVertexStreamDataType DataType;};
 CArray<CDataElement>DataElements;
 static unsigned long __fastcall GetDataTypeSize(EVertexStreamDataType);
 unsigned long CalculateVertexSize()const;
};
// The body of 0x00AB3740, word for word. It stands before the row's function and is not inline (a measured
// choice; 0x00AB3870 expands it in retail): VC7.1 then knows that the
// callee leaves edx alone (an inline body is compiled later: 61 bytes instead of 58).
unsigned long __fastcall CVertexStreamFormat::GetDataTypeSize(EVertexStreamDataType type)
{
    switch (type) {
    case VERTEX_STREAM_DATA_TYPE_FLOAT1:  return 4;
    case VERTEX_STREAM_DATA_TYPE_FLOAT2:
    case VERTEX_STREAM_DATA_TYPE_SHORT4:
    case VERTEX_STREAM_DATA_TYPE_NORMSHORT4:  return 8;
    case VERTEX_STREAM_DATA_TYPE_FLOAT3:   return 12;
    case VERTEX_STREAM_DATA_TYPE_FLOAT4:   return 16;
    case VERTEX_STREAM_DATA_TYPE_D3DCOLOR:  return 4;
    case VERTEX_STREAM_DATA_TYPE_SHORT2:  return 4;
    case VERTEX_STREAM_DATA_TYPE_UVSHORT2:  return 4;
    case VERTEX_STREAM_DATA_TYPE_NORMSHORT1:    return 2;
    case VERTEX_STREAM_DATA_TYPE_NORMSHORT2:  return 4;
    case VERTEX_STREAM_DATA_TYPE_NORMSHORT3:    return 6;
    case VERTEX_STREAM_DATA_TYPE_NORMPACKED3:  return 4;
    case VERTEX_STREAM_DATA_TYPE_POSPACKED3:  return 4;
    }
    return 0;
}
unsigned long CVertexStreamFormat::CalculateVertexSize()const{
 unsigned long size=0;unsigned int i=0;
 if(i<DataElements.size()){
  do{size+=GetDataTypeSize(DataElements[i].DataType);++i;}while(i<DataElements.size());
 }
 return size;
}