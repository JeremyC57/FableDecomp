// Behaviour test for 0065700a CCountedPointer<CQuestInfoElementCounter>::DeleteData (plain C++98 model): deletes the object through its destructor, ignores null.
#include <stdio.h>
static int destroyed = 0;
struct T { ~T() { ++destroyed; } };
static void DeleteData(void* data) { delete static_cast<T*>(data); }
int main(void)
{
    DeleteData(0);
    if (destroyed != 0) { printf("0065700a_TEST FAIL\n"); return 1; }
    DeleteData(new T);
    if (destroyed != 1) { printf("0065700a_TEST FAIL\n"); return 1; }
    printf("0065700a_TEST PASS\n");
    return 0;
}
