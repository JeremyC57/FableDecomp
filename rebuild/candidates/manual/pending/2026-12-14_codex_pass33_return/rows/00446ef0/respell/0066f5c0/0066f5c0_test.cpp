#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CINPUTTYPEMOUSEWHEELMOVEMENTDOWNEVENT_VIRTUAL_MODEL
#include "engine/CInputTypeMouseWheelMovementDownEvent.h"
#define FABLE_RETAIL_INPUT_WHEEL_PASS33
#include "engine/CInputEvent.h"
extern const float DELTA_NOTIONAL_ZERO=0.0001f;
#ifndef FABLE_TEST_WITH_WHEEL_INPUT_ACCESSORS
inline EInputEventType CInputEvent::GetType()const{return Type;}
inline float CInputEvent::GetMouseWheelMovement()const{float value;memcpy(&value, Data.Raw+20,4);return value;}
#endif
int main(){
  union {long align;unsigned char bytes[sizeof(CInputEvent)];} event={0};
  long placeholder=0;const CInputTypeMouseWheelMovementDownEvent* input=reinterpret_cast<const CInputTypeMouseWheelMovementDownEvent*>(&placeholder);
  CInputEvent* e=reinterpret_cast<CInputEvent*>(event.bytes);
  unsigned count=0;
  for (int type=0;type<40;++type) for(int step=-1024;step<=1024;++step) {
    float movement=step*0.0001f;e->Type=static_cast<EInputEventType>(type);memcpy(e->Data.Raw+20,&movement,4);
    if(e->GetType()!=type||e->GetMouseWheelMovement()!=movement) return 1;
    if(input->CInputTypeMouseWheelMovementDownEvent::IsEventOfThisType(*e)!=(type==14 && step< -1)) return 1;
    ++count;
  }
  printf("0066f5c0_TEST PASS %u wheel type and threshold comparisons\n",count);return 0;
}
