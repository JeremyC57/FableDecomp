// Behaviour test for 004cd200 CThing::DrawIsShowingFacingDirection() const (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
bool f() { return false; }
int main(void)
{
    OK(!f());
    if (bad) { printf("004cd200_TEST FAIL\n"); return 1; }
    printf("004cd200_TEST PASS\n");
    return 0;
}
