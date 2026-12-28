// 00ab37b0 CVertexStreamFormat::CalculateVertexSize
// Flags:
// Leaf: ?CalculateVertexSize@CVertexStreamFormat@@QBEKXZ
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
#ifndef _MSC_VER
#define __fastcall
#define __declspec(x)
#endif
enum EVertexStreamDataType{};
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
#include "engine/CArray.h"
// Layout: real CBaseClass4 and STLport12-byte CArray DataElements4. Original
// CDataElement Register0/DataType4, size8; donor20-byteowner shrinks to16.
class CVertexStreamFormat:public CBaseClass{public:
 class CDataElement{public:unsigned long Register;EVertexStreamDataType DataType;};
 CArray<CDataElement>DataElements;
 static __declspec(noinline) unsigned long __fastcall GetDataTypeSize(EVertexStreamDataType);
 unsigned long CalculateVertexSize()const;
};


unsigned long __fastcall CVertexStreamFormat::GetDataTypeSize(EVertexStreamDataType type)
{
    switch (type) {
    case VSDT_4BYTE_A:  return 4;
    case VSDT_8BYTE_A:
    case VSDT_8BYTE_B:
    case VSDT_8BYTE_C:  return 8;
    case VSDT_12BYTE:   return 12;
    case VSDT_16BYTE:   return 16;
    case VSDT_4BYTE_B:  return 4;
    case VSDT_4BYTE_C:  return 4;
    case VSDT_4BYTE_D:  return 4;
    case VSDT_2BYTE:    return 2;
    case VSDT_4BYTE_E:  return 4;
    case VSDT_6BYTE:    return 6;
    case VSDT_4BYTE_F:  return 4;
    case VSDT_4BYTE_G:  return 4;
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