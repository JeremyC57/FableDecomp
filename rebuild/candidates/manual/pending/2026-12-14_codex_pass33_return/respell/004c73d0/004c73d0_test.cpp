#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CTHING_POSITION_OWNER_PASS33
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"

int main(){
    unsigned long entity[(sizeof(CThing)+3)/4]={0};
    unsigned long data[2][(sizeof(CTCPhysicsBase)+3)/4]={0};
    const CThing* t=reinterpret_cast<const CThing*>(entity);
    for(int i=0;i<1024;++i){
        unsigned long* active=data[i%2];
        CTCPhysicsBase* physics=reinterpret_cast<CTCPhysicsBase*>(active);
        memcpy(entity+0x60/4,&physics,sizeof(physics));
        C3DVector* v=reinterpret_cast<C3DVector*>(active+3);
        v->X=float(i);v->Y=float(i-29);v->Z=2.5f;
        const C3DVector& position=t->GetPos();
        if(&position!=v||position.X!=i||position.Y!=i-29||position.Z!=2.5f)return 1;
        v->X=-17.0f;
        if(position.X!=-17.0f)return 1;
    }
    puts("004c73d0_TEST PASS");return 0;
}
