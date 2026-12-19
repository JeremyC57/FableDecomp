// Behaviour test for 00ba7990 CCountedPointer<CEngineSimulationBase>::DeleteData (plain C++98 model): deletes the object through its virtual destructor, ignores null.
#include <stdio.h>
static int destroyed = 0;
struct T { virtual ~T() { ++destroyed; } };
static void DeleteData(void* data) { delete static_cast<T*>(data); }
int main(void)
{
    DeleteData(0);
    if (destroyed != 0) { printf("00ba7990_TEST FAIL\n"); return 1; }
    DeleteData(new T);
    if (destroyed != 1) { printf("00ba7990_TEST FAIL\n"); return 1; }
    printf("00ba7990_TEST PASS\n");
    return 0;
}
