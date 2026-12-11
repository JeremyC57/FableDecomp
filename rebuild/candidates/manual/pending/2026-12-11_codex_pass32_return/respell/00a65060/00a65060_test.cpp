#define FABLE_TEST_CHUNK_REMOVE
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00a65060.cpp"
#endif
#define main TestAllocatorRemoval
#include "../../rows/00a64ef0/00a64ef0_test.cpp"
#undef main
int main() {
    int result=TestAllocatorRemoval();
    if (!result) puts("00a65060_TEST PASS");
    return result;
}
