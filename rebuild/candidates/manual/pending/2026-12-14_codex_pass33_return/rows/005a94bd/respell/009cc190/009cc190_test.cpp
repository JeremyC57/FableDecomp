#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
class CPackedUIntArray {
    static unsigned long BitMasks[33];
public:
    static void setMasks() {
        for(unsigned i=1;i<=32;++i)BitMasks[i]=BitMasks[i-1]*2+1;
    }
};
unsigned long CPackedUIntArray::BitMasks[33];
struct Record {unsigned offset,length;unsigned char type;bool valid;};
struct Packed {unsigned long* data;unsigned long count;unsigned char bits,padding[7];};
class CBankFile {
public:
    unsigned header,size;
    unsigned symbolTables[6];
    Record *records,*last,*limit;
    unsigned updatesAndTypes[15];
    Packed packed;
    bool EntryExists(unsigned long index)const;
};
int main() {
    CPackedUIntArray::setMasks();
    CBankFile bank={0};Record rows[99]={0};unsigned long bits[4]={0};
    bank.records=rows;bank.last=bank.limit=rows+99;bank.packed.data=bits;bank.packed.bits=1;
    assert((char*)&bank.packed-(char*)&bank==0x68 && sizeof(Record)==12);
    for(unsigned seed=0;seed<8192;++seed) {
        bank.size=seed%99;
        bank.packed.count=(seed/99)%2 && bank.size>1?bank.size-1:0;
        for(unsigned i=0;i<4;++i)bits[i]=(0x379fda19UL+seed)*((seed+3)*7+i*11);
        for(unsigned j=0;j<99;++j)rows[j].valid=(seed*3+j*7)%11<4;
        for(unsigned k=0;k<102;++k){
            unsigned n=k==101?~0U:k;
            bool present=n && n<bank.size;
            if(present)present=bank.packed.count?((bits[(n-1)/32]>>((n-1)%32))&1)!=0:rows[n].valid;
            assert(bank.EntryExists(n)==present);
        }
    }
    puts("009cc190_TEST PASS 8192 banks, packed validity, explicit records and invalid indices");
}
