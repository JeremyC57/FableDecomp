#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#define FABLE_RETAIL_INPUT_WHEEL_PASS33
#define FABLE_RETAIL_INPUT_EVENT_UNION_PASS29
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CInputEvent.h"
int main() {
  unsigned char before[sizeof(CInputEvent)];
  union { long alignment; unsigned char bytes[sizeof(CInputEvent)]; } memory;
  for (int i=0;i<8192;++i) {
    for (unsigned j=0;j<sizeof(memory);++j) memory.bytes[j]=static_cast<unsigned char>(i*19+j);
    float expected=static_cast<float>(i-4096)*0.0625f;
    memcpy(memory.bytes+12,&expected,4);
    memcpy(before,memory.bytes,sizeof(memory));
    const CInputEvent& event=*reinterpret_cast<const CInputEvent*>(memory.bytes);
    if (event.GetJoystickButtonPressureFraction()!=expected || memcmp(before,memory.bytes,sizeof(memory))) return 1;
  }
  puts("00a03ba0_TEST PASS 8192 input event field reads");
  return 0;
}
