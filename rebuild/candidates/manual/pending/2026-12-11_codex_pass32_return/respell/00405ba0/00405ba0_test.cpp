#include <cassert>
#include <cstdio>
#include <cstring>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00405ba0.cpp"
#else
namespace std { void* __fastcall __copy_trivial(const void*, const void*, void*); }
#endif

int main() {
    unsigned cases=0;
    for (int length=0; length<=24; ++length)
        for (int from=0; from<=32-length; ++from)
            for (int to=0; to<=32-length; ++to) {
                unsigned char bytes[32], expected[32], original[32];
                for (int i=0; i<32; ++i) bytes[i]=expected[i]=original[i]=(unsigned char)(i*37+length);
                for (int j=0; j<length; ++j) expected[to+j]=original[from+j];
                void* out=std::__copy_trivial(bytes+from,bytes+from+length,bytes+to);
                assert(out==bytes+to+length && !memcmp(bytes,expected,32));
                ++cases;
            }
    std::printf("%u overlapping, disjoint and empty ranges\n00405ba0_TEST PASS\n",cases);
}
