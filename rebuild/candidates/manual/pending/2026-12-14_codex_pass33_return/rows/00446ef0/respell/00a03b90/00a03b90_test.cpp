#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#define FABLE_RETAIL_INPUT_EVENT_UNION_PASS29
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CInputEvent.h"
int main() {
  unsigned char before[sizeof(CInputEvent)];
  union { long alignment; unsigned char bytes[sizeof(CInputEvent)]; } memory;
  for (int i=0;i<8192;++i) {
    for (unsigned j=0;j<sizeof(memory);++j) memory.bytes[j]=static_cast<unsigned char>(i*19+j);
    long expected=i&255;
    memcpy(memory.bytes+8,&expected,1);
    memcpy(before,memory.bytes,sizeof(memory));
    const CInputEvent& event=*reinterpret_cast<const CInputEvent*>(memory.bytes);
    if (event.GetJoystickButton()!=expected || memcmp(before,memory.bytes,sizeof(memory))) return 1;
  }
  puts("00a03b90_TEST PASS 8192 input event field reads");
  return 0;
}
