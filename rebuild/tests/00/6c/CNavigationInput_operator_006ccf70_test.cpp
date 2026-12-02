// This translation unit sees only a declaration of the production comparison.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CBRAINOUTPUT_ACTION_CALLED_PASS24
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#include "engine/EMovementType.h"
#include "engine/campfire_types.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const float DELTA_NOTIONAL_ZERO=0.0001f;
CNavigationInput::CNavigationInput() : Destination(0,0,0), Proximity(0), MovementType(AI_MOVEMENT_NULL), Speed(0) {}

namespace {
unsigned cases;
void verify(const CNavigationInput& left,const CNavigationInput& right,bool expected) {
    if((left==right)!=expected || (right==left)!=expected) {
        printf("006ccf70 comparison case %u\n",cases); exit(1);
    }
    ++cases;
}
float as_float(unsigned long bits) { float value; memcpy(&value,&bits,sizeof(value)); return value; }
}
int main() {
    const float epsilon=0.0001f;
    const float delta[]={0,0.5f*epsilon,epsilon,2*epsilon,-0.5f*epsilon,-epsilon,-2*epsilon};
    for(int movement=0;movement<=10;++movement) {
        CNavigationInput left;
        left.MovementType=static_cast<EMovementType>(movement);
        for(int d=0;d<7;++d) {
            for(int axis=0;axis<3;++axis) {
                CNavigationInput right=left;
                if(axis==0) right.Destination.X=delta[d];
                if(axis==1) right.Destination.Y=delta[d];
                if(axis==2) right.Destination.Z=delta[d];
                verify(left,right,d!=3 && d!=6);
            }
            CNavigationInput right=left;
            right.Proximity=delta[d]; verify(left,right,d==0 || d==1 || d==4);
            right.Proximity=0; right.Speed=delta[d];
            verify(left,right,movement!=0 || d==0 || d==1 || d==4);
        }
        CNavigationInput right=left;
        right.MovementType=static_cast<EMovementType>((movement+1)%11);
        verify(left,right,false);
        right=left; right.Destination.Z=as_float(0x7fc00000ul); verify(left,right,false);
        right=left; right.Proximity=as_float(0x7fc00000ul); verify(left,right,false);
        right=left; right.Speed=as_float(0x7fc00000ul); verify(left,right,movement!=0);
        right=left; right.Proximity=as_float(0x7f800000ul); verify(left,right,false);
    }
    if(cases!=440) return 1;
    puts("006ccf70_TEST PASS");
    return 0;
}
