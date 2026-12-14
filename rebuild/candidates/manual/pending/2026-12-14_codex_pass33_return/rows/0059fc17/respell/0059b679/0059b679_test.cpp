#include <cassert>
#include <cstdio>
#include <cstring>
class CTattooDef {
public:
    unsigned body[24];
    bool IsConflicting(const CTattooDef&) const;
};
int main() {
    const unsigned area[]={0,1,2,4,8,9,12,15,~0u,0x80000000u};
    const unsigned detail[]={0,1,2,4,3,8,~0u,0x80000000u};
    CTattooDef a,b,sa,sb;
    unsigned tests=0;
    for(unsigned i=0;i<10;++i) for(unsigned j=0;j<10;++j)
    for(unsigned x=0;x<8;++x) for(unsigned y=0;y<8;++y) {
        memset(&a,0x69,sizeof a); memset(&b,0x96,sizeof b);
        a.body[16]=area[i]; b.body[16]=area[j];
        a.body[18]=detail[x]; b.body[18]=detail[y]; sa=a; sb=b;
        unsigned overlap=area[i]&area[j];
        bool expect=bool(overlap&~8u) || ((overlap&8u) && (!detail[x] || !detail[y] || (detail[x]&detail[y])));
        assert(a.IsConflicting(b)==expect && b.IsConflicting(a)==expect);
        assert(a.IsConflicting(a)==(area[i]!=0));
        assert(memcmp(&sa,&a,sizeof a)==0 && memcmp(&sb,&b,sizeof b)==0);
        ++tests;
    }
    printf("0059b679_TEST PASS %u scenario triples\n",tests);
}
