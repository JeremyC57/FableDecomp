// Behaviour test for the unwind funclet 0x012164C0 of 0x00C62E60 PKRASlaveCallback::ReplyToUser: the test of the parent function, whose
// null-slave case leaves the function by an exception.
#define main ParentTest
#include "../tests/00/c6/PKRASlaveObject_PassToSlave_00c62e60_test.cpp"
#undef main
int main()
{
    if (ParentTest() != 0) { printf("012164c0_TEST FAIL\n"); return 1; }
    printf("012164c0_TEST PASS\n");
    return 0;
}
