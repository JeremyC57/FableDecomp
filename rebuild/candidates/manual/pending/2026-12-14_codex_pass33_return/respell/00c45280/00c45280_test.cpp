#include <assert.h>
#include <stdio.h>
#define FABLE_RETAIL_AMBIENT_VISITORS_PASS33
#include "libpk/PKCTRList.h"

typedef CUnprovenListItem_012b7bc8 Item;
struct Visitor : PKCTRItemVisitor<Item> {
    unsigned calls;
    Item* expected;
    void Visit(Item* item) { assert(item==expected); ++calls; }
};
int main() {
    int samples[19];
    Visitor visitor;
    visitor.calls=0;
    CParam_012b7c08 adapter(&visitor);
    for(unsigned i=0;i<4096;++i) {
        Item* item=i%5 ? reinterpret_cast<Item*>(&samples[i%19]) : 0;
        visitor.expected=item;
        adapter.Visit(&item);
        assert(visitor.calls==i+1);
    }
    puts("00c45280_TEST PASS 4096 indirect visits");
    return 0;
}
