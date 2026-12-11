// Included by the shared predicate fixture so the actual grid, math and world owners can be linked together.
#include <math.h>
extern "C" {
    void* fixtureThingManager=0;
    void NativeWorldMap();
    void NativeFacing();
    C3DVector* __fastcall ComputeTeleport(void*,void*,C3DVector*,const CTCPhysicsBase*);
}
#pragma comment(linker,"/alternatename:_NativeWorldMap=?PeekWorldMap@CWorld@@UBEABVCWorldMap@@XZ")
#pragma comment(linker,"/alternatename:_NativeFacing=?GetFacingVector@CTCPhysicsBase@@UBE?AVC3DVector@@XZ")
#pragma comment(linker,"/alternatename:?PCurrentThingManager@CThing@@0PAVCThingManager@@A=_fixtureThingManager")
#pragma comment(linker,"/alternatename:@ComputeTeleport@16=?GetValidTeleportPos@CTCAssassinRush@@AAE?AVC3DVector@@PBVCTCPhysicsBase@@@Z")
static void* expectedTarget;
static unsigned heightReads;
static C3DVector heightAt;
extern "C" float __fastcall FixtureHeight(const void* self, void*, const C3DVector& pos, bool water, bool solid) {
    check(self==expectedTarget && !water && solid,21);
    ++heightReads; heightAt=pos;
    return pos.X*.5f-pos.Y*.25f;
}
#pragma comment(linker,"/alternatename:?GetHeightZBelowAt@CThingCreatureBase@@QBEMABVC3DVector@@_N1@Z=@FixtureHeight@20")

static void exerciseCaller() {
    unsigned instance[64]={0}, worldManager[64]={0}, worldState[128]={0}, map[64]={0};
    unsigned target[64]={0}, caster[64]={0}, targetPhysics[128]={0}, casterPhysics[128]={0}, definition[64]={0};
    void* reference[2]={target,(void*)1};
    void* worldVtable[15]={0}, *mapVtable[20]={0}, *facingVtable[72]={0};
    worldVtable[13]=(void*)NativeWorldMap;
    mapVtable[16]=(void*)MapNo; mapVtable[10]=(void*)Loaded;
    facingVtable[70]=(void*)NativeFacing;
    field<void*>(worldState,0)=worldVtable; field<void*>(map,0)=mapVtable; field<void*>(targetPhysics,0)=facingVtable;
    fixtureThingManager=worldManager; field<void*>(worldManager,0x24)=worldState; field<void*>(worldState,0x14)=map;
    field<void*>(instance,4)=caster;field<void*>(instance,0x14)=definition;field<void*>(instance,0x3d)=reference;
    field<void*>(target,0x60)=targetPhysics;field<void*>(caster,0x60)=casterPhysics;
    C3DVector centre(8.5f,-4.f,2), fallback(-17.f,28.f,9);
    field<C3DVector>(targetPhysics,0xc)=centre;field<C3DVector>(casterPhysics,0xc)=fallback;
    expectedTarget=target;world=reinterpret_cast<CWorldMap*>(map);trap=reinterpret_cast<CTCBase*>(instance);
    physics=reinterpret_cast<CTCPhysicsBase*>(casterPhysics);flagBits=3;count=0;cell.PFirstNode=0;
    unsigned accepted=0,fellBack=0;
    for(unsigned f=0;f<16;++f) for(unsigned before=0;before<13;++before) {
        float casterRadius=(f&1)?2.f:.5f, targetRadius=(f&2)?1.25f:2.f;
        float separation=(f&4)?3.f:-.25f, factor=(f&8)?3.f:.25f;
        field<float>(definition,0x3c)=separation;field<float>(definition,0x40)=factor;
        field<float>(targetPhysics,0x34)=targetRadius;field<float>(casterPhysics,0x34)=casterRadius;
        radius=long(casterRadius*factor<1?1:casterRadius*factor);
        callerAttempts=searches=heightReads=0;failFirst=before;
        C3DVector result;
        check(ComputeTeleport(instance,0,&result,physics)==&result,22);
        C3DVector expected=fallback;
        if(before<11) {
            const double theta=(before/36.0)*6.283185307179586;
            float distance=separation+casterRadius+targetRadius;
            expected.X=centre.X-float(sin(theta))*distance;expected.Y=centre.Y-float(cos(theta))*distance;
            expected.Z=centre.Z;
            ++accepted;
        } else ++fellBack;
        check(fabs(result.X-expected.X)<.0001 && fabs(result.Y-expected.Y)<.0001,23);
        check(heightReads==1 && fabs(heightAt.Z-expected.Z)<.0001 && fabs(result.Z-(heightAt.X*.5f-heightAt.Y*.25f))<.00001,24);
        check(callerAttempts==(before<11?before+1:11) && searches==(before<11?1u:0u),25);
    }
    printf("208 owner paths, %u accepted, %u fell back\n",accepted,fellBack);
}
