// Behaviour test for 0x0067F590, NHitLocations::CPhysicalPrimitiveBase::CPhysicalPrimitiveBase(). It links the row's object.
// Only the class table is stored.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Construct@4=??0CPhysicalPrimitiveBase@NHitLocations@@QAE@XZ")
#pragma comment(linker, "/alternatename:_PrimitiveTable=??_7CPhysicalPrimitiveBase@NHitLocations@@6B@")
#pragma comment(linker, "/alternatename:??_GCPhysicalPrimitiveBase@NHitLocations@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetBoundingSphere@CPhysicalPrimitiveMesh@NHitLocations@@UBEXABVCThing@@AAVC3DVector@@AAM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetClosestPointToPos2D@CPhysicalPrimitiveMesh@NHitLocations@@UBE?AVC3DVector@@ABVCThing@@ABV3@AAV3@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsPosInside@CPhysicalPrimitiveMesh@NHitLocations@@UBE_NABVCThing@@ABVC3DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetFirstIntersectionWithTriangle@CPhysicalPrimitiveMesh@NHitLocations@@UBE_NABVCThing@@ABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@AAVC3DVector@@2M@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetFirstIntersectionWithFiniteLine@CPhysicalPrimitiveMesh@NHitLocations@@UBE_NABVCThing@@ABVC3DVector@@1AAV4@2M@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferBinaryOut@CPhysicalPrimitiveMesh@NHitLocations@@UBEXAAVCDataOutputStream@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferBinaryIn@CPhysicalPrimitiveMesh@NHitLocations@@UAEXAAVCMemoryDataInputStream@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CPhysicalPrimitiveMesh@NHitLocations@@UAE_NAAVCPersistContext@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetType@CPhysicalPrimitiveMesh@NHitLocations@@UBE?AW4EPhysicalPrimitiveType@2@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetToken@CPhysicalPrimitiveMesh@NHitLocations@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCPhysicalPrimitiveMesh@NHitLocations@@UAEPAXI@Z=_Unexpected")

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
        want.Table = PrimitiveTable;
        if (Construct(&primitive) != &primitive || std::memcmp(&primitive, &want, sizeof want)) { std::printf("0067f590_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    std::printf("0067f590_TEST PASS\n");
    return 0;
}
