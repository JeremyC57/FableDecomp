// Behaviour test for 0x0067F6D0, NHitLocations::CPhysicalPrimitiveSphere::CPhysicalPrimitiveSphere(). It links the row's object.
// The class table is stored and the bone name is the empty one (index -1); nothing else is set.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Construct@4=??0CPhysicalPrimitiveSphere@NHitLocations@@QAE@XZ")
#pragma comment(linker, "/alternatename:_PrimitiveTable=??_7CPhysicalPrimitiveSphere@NHitLocations@@6B@")
#pragma comment(linker, "/alternatename:??_GCPhysicalPrimitiveBase@NHitLocations@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetBoundingSphere@CPhysicalPrimitiveSphere@NHitLocations@@UBEXABVCThing@@AAVC3DVector@@AAM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetClosestPointToPos2D@CPhysicalPrimitiveSphere@NHitLocations@@UBE?AVC3DVector@@ABVCThing@@ABV3@AAV3@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsPosInside@CPhysicalPrimitiveSphere@NHitLocations@@UBE_NABVCThing@@ABVC3DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetFirstIntersectionWithTriangle@CPhysicalPrimitiveSphere@NHitLocations@@UBE_NABVCThing@@ABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@AAVC3DVector@@2M@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetFirstIntersectionWithFiniteLine@CPhysicalPrimitiveSphere@NHitLocations@@UBE_NABVCThing@@ABVC3DVector@@1AAV4@2M@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferBinaryOut@CPhysicalPrimitiveSphere@NHitLocations@@UBEXAAVCDataOutputStream@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferBinaryIn@CPhysicalPrimitiveSphere@NHitLocations@@UAEXAAVCMemoryDataInputStream@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CPhysicalPrimitiveSphere@NHitLocations@@UAE_NAAVCPersistContext@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetType@CPhysicalPrimitiveSphere@NHitLocations@@UBE?AW4EPhysicalPrimitiveType@2@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetToken@CPhysicalPrimitiveSphere@NHitLocations@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCPhysicalPrimitiveSphere@NHitLocations@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
void operator delete(void*) { Unexpected(); }
struct Primitive { const void* Table; long Words[5]; };
extern "C" Primitive* __fastcall Construct(Primitive* primitive);
extern "C" const void* const PrimitiveTable[];

int main()
{
    static const unsigned char fills[2] = { 0x00, 0xCD };
    for (int i = 0; i < 2; ++i) {
        Primitive primitive, want;
        std::memset(&primitive, fills[i], sizeof primitive); want = primitive;
        want.Table = PrimitiveTable; want.Words[0] = -1;
        if (Construct(&primitive) != &primitive || std::memcmp(&primitive, &want, sizeof want)) { std::printf("0067f6d0_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    std::printf("0067f6d0_TEST PASS\n");
    return 0;
}
