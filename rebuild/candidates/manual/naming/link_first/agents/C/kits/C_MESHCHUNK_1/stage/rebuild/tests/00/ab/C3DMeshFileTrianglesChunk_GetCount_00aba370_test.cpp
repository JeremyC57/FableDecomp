// Behaviour test for 0x00ABA370, C3DMeshFileTrianglesChunk::GetCount() const. It links the row's object.
// The count of the 6-byte records between the two pointers at +0x2C and four bytes behind; an empty list counts 0.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@4=?GetCount@C3DMeshFileTrianglesChunk@@QBEKXZ")
#pragma comment(linker, "/alternatename:?FindFirstSubChunkOfType@CChunkedFileSuperChunk@@QBE?BV?$CCountedPointer@VCChunkedFileChunk@@@@PBD@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FindNextSubChunkOfType@CChunkedFileSuperChunk@@QBE?BV?$CCountedPointer@VCChunkedFileChunk@@@@ABV?$CCountedPointer@$$CBVCChunkedFileChunk@@@@@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
void operator delete(void*) { Unexpected(); }
extern "C" unsigned long __fastcall Run(const void* chunk);
#define CHECK(x) if (!(x)) { std::printf("00aba370_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static char chunk[0x40], records[6 * 20];
    static const int from[] = { 0, 3, 0, 5 }, to[] = { 7, 3, 20, 6 };
    for (int i = 0; i < 4; ++i) {
        std::memset(chunk, 0xCD, sizeof chunk); char* p[2] = { records + 6 * from[i], records + 6 * to[i] }; std::memcpy(chunk + 0x2C, p, sizeof p);
        CHECK(Run(chunk) == static_cast<unsigned long>(to[i] - from[i]));
    }
    std::memset(chunk + 0x2C, 0, 8); CHECK(Run(chunk) == 0);
    std::printf("00aba370_TEST PASS\n");
    return 0;
}
