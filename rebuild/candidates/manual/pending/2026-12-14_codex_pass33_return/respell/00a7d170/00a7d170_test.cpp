#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CNavigationPosition.h"

namespace std {
template<> CNavigationPosition* FABLE_FASTCALL __copy<CNavigationPosition*, CNavigationPosition*, int>(
    CNavigationPosition*, CNavigationPosition*, CNavigationPosition*, const random_access_iterator_tag&, int*);
}
int main(){
    CNavigationPosition buffer[66], before[66];
    for (int start=0;start<=32;++start) {
        for (int count=0;count<=32;++count) {
            for (int i=0;i<66;++i) {
                buffer[i].Position.X=(float)(i+count);
                buffer[i].Position.Y=(float)(start-i);
                buffer[i].Layer=i*23;
            }
            memcpy(before, buffer, sizeof(buffer));
            CNavigationPosition* end=std::__copy(buffer+start,buffer+start+count,buffer,
                                                 std::random_access_iterator_tag(),(int*)0);
            if (end!=buffer+count) return 1;
            for (int j=0;j<66;++j)
                if (memcmp(&buffer[j],&before[j<count ? start+j : j],sizeof(*end))) return 2;
        }
    }
    puts("00a7d170_TEST PASS (1089 ranges)");
    return 0;
}
