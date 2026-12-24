// public: virtual void __thiscall CHeroPostcardGeneratorDef::Transfer(class CPersistContext &)
// Leaf: ?Transfer@CHeroPostcardGeneratorDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00456883.
#pragma optimize("s", on)
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
class CPersistContext {
public:
    template <class T> void Transfer(T& value);
};
class CHeroPostcardGeneratorDef {
public:
    virtual void Transfer(CPersistContext& context);
private:
    unsigned char _pad04[0x35];
    C2DVector     MeshAreaTLPos;
    C2DVector     MeshAreaBRPos;
    C3DVector     DollCentreOffset;
    float         DollBoundingSphereRadius;
};
void CHeroPostcardGeneratorDef::Transfer(CPersistContext& context)
{
    context.Transfer((MeshAreaTLPos));
    context.Transfer((MeshAreaBRPos));
    context.Transfer((DollCentreOffset));
    context.Transfer(DollBoundingSphereRadius);
}
