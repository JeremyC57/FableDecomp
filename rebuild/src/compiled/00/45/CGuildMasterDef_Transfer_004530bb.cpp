// Leaf: ?Transfer@CGuildMasterDef@@UAEXAAVCPersistContext@@@Z
// public: virtual void __thiscall CGuildMasterDef::Transfer(class CPersistContext &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004530BB.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CSubDefClassBase.h"
class CPersistContext {
public:
    template <class T> void Transfer(T& value);
};
class CGuildMasterDef : public CSubDefClassBase {
public:
    virtual void Transfer(CPersistContext& context);
private:
    float MinSecondsBetweenTeleport;
    float MinSecondsBetweenWillUse;
};
void CGuildMasterDef::Transfer(CPersistContext& context)
{
    context.Transfer(MinSecondsBetweenTeleport);
    context.Transfer(MinSecondsBetweenWillUse);
}
