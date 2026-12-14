#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

#include <stdio.h>
#include <string.h>
union Image { unsigned long align; unsigned char bytes[sizeof(CSoundPlayParameterOverride)]; };
static CSoundPlayParameterOverride* options;
static unsigned int expected;
static unsigned long before;
static unsigned calls,errors;
inline void CSoundPlayParameters::SetPriority(unsigned int value)
{
    ++calls;
    if (this!=&options->Params || value!=expected || options->WhichParams!=before) ++errors;
}
int main()
{
    Image source,result;
    options=reinterpret_cast<CSoundPlayParameterOverride*>(source.bytes);
    memset(&source,0,sizeof source);
    options->Params.SetPriority(0);
    if (calls!=1 || errors) return 2;
    for (long index=0; index<65536; ++index) {
        memset(&source,index&255,sizeof source);
        before=0xface0000UL+index;
        options->WhichParams=before;
        result=source;
        unsigned long wanted=before|0x10;
        memcpy(result.bytes,&wanted,sizeof wanted);
        expected=0xabcd0000u+index;
        calls=0;
        options->SetPriority(expected);
        if (errors || calls!=1 || memcmp(&source,&result,sizeof source)) return 1;
    }
    puts("00c204c0_TEST PASS 65536 full records");
    return 0;
}
