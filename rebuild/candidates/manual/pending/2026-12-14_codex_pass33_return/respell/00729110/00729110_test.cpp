#define FABLE_RETAIL_CREATURE_EXPRESSION_PASS33
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CTCCreatureExpression.h"

#include <stdio.h>
struct ExpressionProbe : CTCCreatureExpression {
    static int exercise() {
        const float times[]={0.0f,0.015625f,0.125f,1.0f};
        unsigned runs=0;
        for (unsigned f=0;f<4;++f)
        for (unsigned target=0;target<=16;++target)
        for (int start=-4;start<=20;++start)
        for (int primary=0;primary<=1;++primary) {
            CExpressionState state;
            state.Weight=start/16.0f;
            state.OldWeight=-99;
            state.MaxWeight=target/16.0f;
            state.AnimIndex=107;
            state.Stage=(unsigned char)runs;
            state.Primary=primary!=0;
            float w=state.Weight;
            float d=times[f]*3.0f;
            float goal=primary?state.MaxWeight:0.0f;
            float next=w-d;
            if (primary) {
                if(w<goal) next=w+d<goal?w+d:goal;
                else if(next<goal) next=goal;
            }
            if(next<0.0f) next=0.0f;
            if(next>1.0f) next=1.0f;
            state.Update(times[f]);
            if(state.Weight!=next || state.OldWeight!=w || state.MaxWeight!=target/16.0f) return 1;
            if(state.AnimIndex!=107 || state.Primary!=bool(primary) || state.Stage!=(unsigned char)runs) return 2;
            ++runs;
        }
        printf("00729110_TEST PASS %u fade transitions\n",runs);
        return 0;
    }
};
int main() { return ExpressionProbe::exercise(); }
