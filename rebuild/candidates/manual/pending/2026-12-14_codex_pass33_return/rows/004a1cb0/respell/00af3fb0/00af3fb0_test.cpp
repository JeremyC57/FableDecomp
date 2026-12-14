#define FABLE_TEST_LINK_SUBJECT
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00af3fb0.cpp"
#endif
#define FABLE_TEST_PARTICLE_BOUNDS
#include <cstdio>
#include <cstring>

struct ParticleTestComponent {
    void** slots;
    unsigned bit;
};
struct ParticleTestEntry {
    unsigned key;
    void* instanceTable;
    ParticleTestComponent* component;
    void* count;
    bool enabled;
    unsigned instanceName;
};

static unsigned char systemBytes[0x70], infoBytes[0x74], handleBytes[8], externalParams[36];
static float sphere[4];
static void* slots[20];
static ParticleTestEntry entries[6];
static ParticleTestComponent components[6];
static unsigned failures, visits, results, limit;
static bool truncateAfterCall;
static void expect(bool condition) { if (!condition) ++failures; }
static void setBound(unsigned offset, unsigned count) {
    ParticleTestEntry* it = entries + count;
    std::memcpy(systemBytes + offset, &it, sizeof(it));
}
static void observe(ParticleTestComponent* receiver, float interp, void* system, const void* params) {
    expect(receiver == &components[receiver->bit]);
    expect(interp == -4.25f && system == systemBytes && params == systemBytes + 0x24);
    expect((visits & (1u << receiver->bit)) == 0);
    visits |= 1u << receiver->bit;
    if (truncateAfterCall) {
        limit = receiver->bit + 1;
        setBound(0x10, limit);
    }
}

class C3DBoundingSphere; class CEnginePrimitivePrepareInfo; class CEnginePrimitiveHandle;
namespace NParticleEngine {
template<class U,class V> class CParticleUpdateParameters;
class CParticleSystem {public:
    bool GetBoundingSphereWorldSpace(C3DBoundingSphere&,float,const CParticleUpdateParameters<unsigned long,unsigned long>&);
    void PreparePrimitives(float,const CEnginePrimitivePrepareInfo&,CEnginePrimitiveHandle&);
};
}
using namespace NParticleEngine;
#if defined(FABLE_TEST_PARTICLE_BOUNDS)
static bool __fastcall bounds(ParticleTestComponent* component, void*, float* output, float time,
                              void* system, const void* params) {
    expect(output == sphere && output[0] == 3.0f);
    expect(output[3] == 0.0f || visits != 0);
    observe(component, time, system, params);
    output[3] += 1.0f;
    return (results & (1u << component->bit)) != 0;
}
#else
static void __fastcall prepare(ParticleTestComponent* component, void*, float time, void* info,
                               void* system, const void* params, void* handle) {
    expect(info == infoBytes && handle == handleBytes);
    observe(component, time, system, params);
}
#endif

int main() {
    unsigned cases = 0;
#if defined(FABLE_TEST_PARTICLE_BOUNDS)
    slots[19] = (void*)bounds;
#else
    slots[13] = (void*)prepare;
#endif
    for (unsigned i = 0; i != 6; ++i) {
        components[i].bit = i;
        components[i].slots = slots;
        entries[i].component = &components[i];
    }
    for (unsigned size = 0; size != 7; ++size) {
        for (unsigned mask = 0; mask != 64; ++mask) {
            for (unsigned outcome = 0; outcome != 4; ++outcome) {
                for (unsigned truncate = 0; truncate != 2; ++truncate) {
                    visits = 0;
                    results = outcome == 0 ? 0u : outcome == 1 ? 0x15u : outcome == 2 ? 0x2au : 0x3fu;
                    truncateAfterCall = truncate != 0;
                    limit = size;
                    setBound(12, 0); setBound(16, size);
                    for (unsigned j=0; j!=6; ++j) entries[j].enabled = (mask & (1u<<j))!=0;
                    unsigned selected = mask & ((1u<<size)-1);
                    if (truncateAfterCall && selected) selected &= 0u-selected;
#if defined(FABLE_TEST_PARTICLE_BOUNDS)
                    sphere[0]=3.0f; sphere[3]=27.5f;
                    bool value = reinterpret_cast<CParticleSystem*>(systemBytes)->GetBoundingSphereWorldSpace(*reinterpret_cast<C3DBoundingSphere*>(sphere),-4.25f,*reinterpret_cast<CParticleUpdateParameters<unsigned long,unsigned long>*>(externalParams));
                    expect(value == ((selected & results)!=0));
                    unsigned seen = 0;
                    for (unsigned k=0;k!=6;++k) if (selected & (1u<<k)) ++seen;
                    expect(sphere[3]==(float)seen);
#else
                    reinterpret_cast<CParticleSystem*>(systemBytes)->PreparePrimitives(-4.25f,*reinterpret_cast<CEnginePrimitivePrepareInfo*>(infoBytes),*reinterpret_cast<CEnginePrimitiveHandle*>(handleBytes));
#endif
                    expect(visits==selected);
                    ++cases;
                }
            }
        }
    }
    std::printf("Particle component traversal %s %u cases, %u failures\n", failures?"FAIL":"PASS",cases,failures);
    return failures ? 1 : 0;
}
