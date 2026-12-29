// Behaviour test for 0x00CA26A0 post_Y(A, B, pos) of floor1.c, reached through a caller, linked with the row object.
#include <cstdio>
extern "C" int __cdecl post_Y_caller(int* A, int* B, int pos);

int main()
{
    int A[5] = { 10, -200, 30, -200, 7 }, B[5] = { 20, 40, -200, -100, 0 };
    bool ok = post_Y_caller(A, B, 0) == 15 && post_Y_caller(A, B, 1) == 40 && post_Y_caller(A, B, 2) == 30 && post_Y_caller(A, B, 3) == -100 && post_Y_caller(A, B, 4) == 3;
    std::printf(ok ? "00ca26a0_TEST PASS\n" : "00ca26a0_TEST FAIL\n");
    return ok ? 0 : 1;
}
