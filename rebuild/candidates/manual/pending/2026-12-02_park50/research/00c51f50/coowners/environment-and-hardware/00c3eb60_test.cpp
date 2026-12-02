#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <cassert>
#ifndef _MSC_VER
#define FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#endif
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_EAX_HARDWARE_DISPATCH
#include "engine/CSalPlatform.h"
#include "engine/CSalHw.h"
#include "engine/EAX40.h"
CCodaObjectBase::~CCodaObjectBase() {}
CSalHw::~CSalHw() {}
extern "C" void FABLE_CDECL CodaFree(void* ptr) { std::free(ptr); }

class TestHardware : public CSalHw {
public:
    int result, expectedId, expectedSize, calls;
    void* expectedData;
    const GUID* expectedSet;
    int Create(const _CRESOURCEDESC*, const CPLATFORMDESC*) { std::abort(); return 0; }
    void Release() { std::abort(); }
    void SetCaps() { std::abort(); }
    CSalVoice* Create2DVoice() { std::abort(); return 0; }
    CSalVoice* Create3DVoice() { std::abort(); return 0; }
    CSalBaseReverb* CreateReverb() { std::abort(); return 0; }
    void SetHeadroom(int) { std::abort(); }
    int EAXSet(const GUID* set, int id, void* data, int size) {
        ++calls;
        assert(set == expectedSet && id == expectedId && data == expectedData && size == expectedSize);
        return result;
    }
    int EAXGet(const GUID*, int, void*, int) { std::abort(); return 0; }
};

int main() {
    CSalPlatform platform;
    TestHardware hardware;
    GUID guid = {};
    int payload = 0;
    unsigned count = 0;
    for (unsigned bits = 0; bits < 32; ++bits) {
        CSalHw* hw = bits & 1 ? &hardware : 0;
        assert(sizeof(platform) >= 0x1d4 + sizeof(hw));
        std::memcpy(reinterpret_cast<unsigned char*>(&platform) + 0x1d4, &hw, sizeof(hw));
        hardware.expectedSet = bits & 2 ? &guid : 0;
        hardware.expectedData = bits & 4 ? &payload : 0;
        hardware.expectedSize = bits & 8 ? 0 : -9;
        hardware.expectedId = bits & 16 ? -17 : 23;
        for (int status = -16; status <= 16; ++status) {
            hardware.result = status;
            hardware.calls = 0;
            assert(platform.EAXSet(hardware.expectedSet, hardware.expectedId, hardware.expectedData, hardware.expectedSize) == (hw ? status : -9));
            assert(hardware.calls == (hw ? 1 : 0));
            ++count;
        }
    }
    std::printf("00c3eb60_TEST PASS %u\n",count);
    return 0;
}
