// CDefPointer<const CCameraModeDef>::IsNull() const -- no definition is held
// Leaf: ?IsNull@?$CDefPointer@$$CBVCCameraModeDef@@@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0084E900.
// Name: by place: the byte test on the first word sits in the cm_base.obj block, between CBase::AddSubComponent 0x0084E810 and 0x0084EAF0.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"

class CCameraModeDef;
template bool CDefPointer<const CCameraModeDef>::IsNull() const;
