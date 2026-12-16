// Leaf: ?Copy@CGuildMasterDef@@UAEXPBVCDefClassBase@@@Z
#pragma optimize("s",on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"                       // retail def chain (0x25 packed, vtable 0x01230BCC)
struct CBase {  unsigned char _b[0x30]; };
// Naming (N3 S1_LV1): the RTTI slot self ?Copy@CGuildMasterDef@@UAEXPBVCDefClassBase@@@Z (one PDB: FableWin); the body copies by raw offsets.
class CGuildMasterDef : public CBase { public: virtual void Copy(const CDefClassBase* other); };
void CGuildMasterDef::Copy(const CDefClassBase* other) {
    ((CDefClassBase*)(this))->operator=(*other);
    *(unsigned long*)((char*)this + 0x28) = *(const unsigned long*)((const char*)other + 0x28);
    *(unsigned long*)((char*)this + 0x2c) = *(const unsigned long*)((const char*)other + 0x2c);
}