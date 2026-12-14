#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstring>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00af08d0.cpp"
#endif

#include <new>
#include "engine/CEnginePrimitiveParticleGroup.h"

int main()
{
    unsigned failures = 0, cases = 0;
    for (unsigned flags = 0; flags != 32; ++flags) {
        for (int stage = 0; stage != 3; ++stage) {
            for (int i = -8; i != 9; ++i) {
                unsigned storage[11], expected[11];
                const float distance = (float)i * 2.5f;
                float sphere[4] = { (float)i, -distance, distance + 0.125f, 11.75f };
                std::memset(storage,0xa5,sizeof(storage));
                std::memcpy(expected,storage,sizeof(expected));
                unsigned char* fields = reinterpret_cast<unsigned char*>(expected);
                expected[0]=24; expected[1]=0;
                fields[8]=fields[9]=fields[10]=0;
                std::memcpy(fields+12,&distance,4);
                fields[16]=(flags & 1)!=0; fields[17]=(flags & 2)!=0;
                expected[5]=stage;
                fields[25]=(flags & 4)!=0; fields[26]=(flags & 8)!=0; fields[27]=(flags & 16)!=0;
                std::memcpy(fields+28,sphere,16);
                void* result = new(storage) CEnginePrimitiveParticleGroup(distance,*reinterpret_cast<C3DBoundingSphere*>(sphere),fields[16]!=0,fields[17]!=0,
                                                      static_cast<EEngineEffectWaterStage>(stage),fields[25]!=0,fields[26]!=0,fields[27]!=0);
                if (result!=storage || std::memcmp(storage,expected,sizeof(storage))) ++failures;
                ++cases;
            }
        }
    }
    std::printf("Particle group constructor %s %u cases, %u failures\n",failures?"FAIL":"PASS",cases,failures);
    return failures?1:0;
}
