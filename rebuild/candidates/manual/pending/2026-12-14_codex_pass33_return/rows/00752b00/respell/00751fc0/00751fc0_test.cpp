#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#include <math.h>
#define FABLE_RETAIL_CTCLOOK_TEST_ACCESS
#define FABLE_RETAIL_CTCLOOK_RANGE_OWNER_PASS30
#define FABLE_RETAIL_CTCLOOK_SET_HEAD_LOOKING_PASS30
#define FABLE_RETAIL_CLOOKDEF
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR_NOT_EQUAL
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ORIGINAL_YXZ
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_SQUARE_ORIGINAL_FORMAL
#define FABLE_RETAIL_C3DVECTOR_SQUARE_GROUPED_PASS23
#define FABLE_RETAIL_C3DVECTOR_SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_THING_TYPE_IDS
#define FABLE_RETAIL_CANIMINIT_CTORS
#define FABLE_RETAIL_CANIMINIT_CTOR_SIZE_BODY
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_CANIMATIONENTRY_ACCESSORS
#define FABLE_RETAIL_CANIMATIONENTRY_BLENDTIMES
#include "engine/CTCLook.h"
#include "fable_assert.h"


#ifndef FABLE_TEST_LINK_SUBJECT
#include "00751fc0.cpp"
#endif

struct CHeadLookingTest {
    static void set(CTCLook& owner, CLookDef* definition) { owner.PDef.Object = definition; }
    static bool check(CTCLook& owner, float angle) { return owner.IsWithinYZHeadRange(angle); }
};
int main()
{
    unsigned long storage[(sizeof(CTCLook)+3)/4]={0}, def_space[(sizeof(CLookDef)+3)/4]={0};
    CTCLook* owner=(CTCLook*)storage; CLookDef* def=(CLookDef*)def_space; CHeadLookingTest::set(*owner,def);
    unsigned count=0;
    for (int up=0;up<=4;++up) for(int down=0;down<=4;++down) for(int n=-40;n<=40;++n) {
        def->HeadTurnRangeYZUp=(float)(up*45);def->HeadTurnRangeYZDown=(float)(down*45);
        float a=n/64.f;bool want=a<=up/8.f && a>=-down/8.f;
        if(CHeadLookingTest::check(*owner,a)!=want) {printf("up=%d down=%d n=%d\n",up,down,n);return 1;}
        ++count;
    }
    printf("%u cases\n00751fc0_TEST PASS\n",count);return 0;
}
