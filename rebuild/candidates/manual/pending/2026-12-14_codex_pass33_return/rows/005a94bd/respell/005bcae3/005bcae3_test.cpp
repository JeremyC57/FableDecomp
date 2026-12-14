#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
namespace NInventory {
class CCategory {public:long GetHighlightedItem() const;};
class CTCInventoryBase {protected:long GetHighlightedItem() const;};
class AccessibleInventory:public CTCInventoryBase {public:using CTCInventoryBase::GetHighlightedItem;};
}
struct Item { long type;unsigned payload[4]; };
struct Category {unsigned owner[2];Item* first;Item* last;Item* storage;unsigned fields[4];long highlight;unsigned flags;};
struct Inventory {unsigned status[8];Category* first,*last,*capacity;unsigned data[17];long selected;};
int main() {
    assert(sizeof(Category)==44 && sizeof(Item)==20);
    Category categories[5]={0};Item things[5][8];Inventory inv={0};
    for (unsigned i=0;i<8192;++i) {
        unsigned count=(i/2)%6;inv.first=categories;inv.last=inv.capacity=categories+count;
        inv.selected=count?i%count:0;
        for(unsigned j=0;j<5;++j){
            categories[j].first=things[j];categories[j].last=categories[j].storage=things[j]+8;
            categories[j].highlight=(i+3*j)%10-2;
            for(unsigned k=0;k<8;++k)things[j][k].type=long(i*131+j*17+k)-400;
        }
        const Category& c=categories[inv.selected];long expected=c.highlight<0?0:c.first[c.highlight].type;
        assert(reinterpret_cast<const NInventory::CCategory*>(&c)->GetHighlightedItem()==expected);
        assert(reinterpret_cast<const NInventory::AccessibleInventory*>(&inv)->GetHighlightedItem()==(count?expected:0));
    }
    puts("005bcae3_TEST PASS 8192 native highlighted category and slot cases");
}
