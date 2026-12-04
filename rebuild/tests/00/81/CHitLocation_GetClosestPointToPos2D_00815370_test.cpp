#include <cstdio>
#include <cstdlib>
#include <cstring>
#define FABLE_RETAIL_HITLOCATIONS_BOUND
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#include "engine/NHitLocations_CHitLocation.h"

using namespace NHitLocations;
CPhysicalPrimitiveBase::CPhysicalPrimitiveBase() {}
CPhysicalPrimitiveBase::~CPhysicalPrimitiveBase() {}

class TestPrimitive : public CPhysicalPrimitiveBase {
public:
    mutable unsigned Calls;
    const CThing* Owner;
    const C3DVector* Position;
    C3DVector* Direction;

    C3DVector GetClosestPointToPos2D(const CThing& owner, const C3DVector& position, C3DVector& direction) const {
        if (&owner != Owner || &position != Position || &direction != Direction) std::abort();
        ++Calls;
        direction.X += position.Y;
        direction.Z -= position.X;
        return C3DVector(position.Z, direction.X, direction.Z);
    }
    CPhysicalPrimitiveBase* Alloc() const { std::abort(); return 0; }
    CCharString GetToken() const { std::abort(); return CCharString(); }
    EPhysicalPrimitiveType GetType() const { std::abort(); return (EPhysicalPrimitiveType)0; }
    bool Init(CPersistContext&, const CCharString&) { std::abort(); return false; }
    void TransferBinaryIn(CMemoryDataInputStream&) { std::abort(); }
    void TransferBinaryOut(CDataOutputStream&) const { std::abort(); }
    bool GetFirstIntersectionWithFiniteLine(const CThing&, const C3DVector&, const C3DVector&, C3DVector&, C3DVector&, float) const { std::abort(); return false; }
    bool GetFirstIntersectionWithTriangle(const CThing&, const std::vector<C3DVector>&, C3DVector&, C3DVector&, float) const { std::abort(); return false; }
    bool IsPosInside(const CThing&, const C3DVector&) const { std::abort(); return false; }
    void GetBoundingSphere(const CThing&, C3DVector&, float&) const { std::abort(); }
};

int main()
{
    TestPrimitive primitive;
    primitive.Calls = 0;
    unsigned long owners[64];
    union { unsigned long alignment; unsigned char bytes[sizeof(CHitLocationDef)]; } defStorage;
    union { unsigned long alignment; unsigned char bytes[sizeof(CHitLocation)]; } hitStorage;
    CPhysicalPrimitiveBase* shape = &primitive;
    const CHitLocationDef* definition = reinterpret_cast<const CHitLocationDef*>(defStorage.bytes);
    const CHitLocation* location = reinterpret_cast<const CHitLocation*>(hitStorage.bytes);
    std::memset(defStorage.bytes, 0xa5, sizeof(defStorage.bytes));
    std::memset(hitStorage.bytes, 0xa5, sizeof(hitStorage.bytes));
    std::memcpy(defStorage.bytes + 0x3c, &shape, sizeof(shape));
    std::memcpy(hitStorage.bytes + 4, &definition, sizeof(definition));
    for (int i = 0; i < 64; ++i) {
        primitive.Owner = reinterpret_cast<const CThing*>(&owners[i]);
        std::memcpy(hitStorage.bytes, &primitive.Owner, sizeof(primitive.Owner));
        C3DVector position(float(i-32), float(i+4), float(11-i)), direction(3, -2, 5);
        primitive.Position = &position;
        primitive.Direction = &direction;
        C3DVector closest = location->GetClosestPointToPos2D(position, direction);
        if (closest.X != position.Z || closest.Y != i+7 || closest.Z != 37-i ||
            direction.X != i+7 || direction.Y != -2 || direction.Z != 37-i ||
            primitive.Calls != unsigned(i+1)) return 1;
    }
    std::puts("00815370_TEST PASS 64 original primitive dispatch cases");
    return 0;
}
