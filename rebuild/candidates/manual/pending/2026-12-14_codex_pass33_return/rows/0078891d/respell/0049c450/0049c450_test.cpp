#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "0049c450.cpp"
#else
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"
class CThing;
typedef std::vector<const CThing*> Things;
#endif
static unsigned errors, growth;
struct Bounds { const CThing** first; const CThing** last; const CThing** limit; };
int __cdecl main() {
    unsigned long objects[3];
    for (unsigned n=0;n<=17;++n) {
        Things values; growth=0;
        const CThing** previous=0;
        const CThing* expected[17];
        for (unsigned i=0;i<n;++i) {
            expected[i]=i%4 ? reinterpret_cast<CThing*>(objects + i%3) : 0;
            values.push_back(expected[i]);
            Bounds& bounds=*reinterpret_cast<Bounds*>(&values);
            if (bounds.first!=previous) {++growth;previous=bounds.first;}
            if (bounds.last!=bounds.first+i+1 || bounds.limit<bounds.last || values.size()!=i+1) ++errors;
            for (unsigned j=0;j<=i;++j) if (values[j]!=expected[j]) ++errors;
        }
        if (((n!=0)!=(growth!=0)) || (n>4 && growth<2)) ++errors;
    }
    printf("0049c450_TEST %s\n",errors?"FAIL":"PASS");return errors!=0;
}
