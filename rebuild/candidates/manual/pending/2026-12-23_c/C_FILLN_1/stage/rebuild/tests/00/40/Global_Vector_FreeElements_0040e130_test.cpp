#include <stdio.h>
#include <stdlib.h>
#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26
#include "engine/ETutorialCategory.h"
#include "stlport/fable_deque.h"

typedef std::_Deque_base<ETutorialCategory, std::allocator<ETutorialCategory> > TBase;
struct Probe : public TBase {
    Probe() : TBase(std::allocator<ETutorialCategory>()) { }
    void Destroy(ETutorialCategory** first, ETutorialCategory** last) { _M_destroy_nodes(first, last); }
};

int main()
{
    ETutorialCategory* values[5];
    values[0] = (ETutorialCategory*)malloc(8);
    values[1] = 0;
    values[2] = (ETutorialCategory*)malloc(16);
    values[3] = (ETutorialCategory*)malloc(1);
    values[4] = 0;
    if (!values[0] || !values[2] || !values[3]) return 1;
    Probe probe;
    probe.Destroy(values, values + 5);
    probe.Destroy(values + 5, values + 5);
    printf("VECTOR_FREE_ELEMENTS_TEST PASS\n");
    return 0;
}
