#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#include "libpk/CPKVoiceParams.h"

#include <stdio.h>
#include <string.h>
union Image { double align; unsigned char bytes[sizeof(CPKVoiceParams)]; };
static CPKVoiceParams* voice;
static float expected;
static unsigned long before;
static unsigned calls,errors;
inline void CSoundPlayParameters::SetProbability(float value)
{
    ++calls;
    if (this!=&voice->Overrides.Params || value!=expected || voice->Overrides.WhichParams!=before) ++errors;
}
int main()
{
    Image source,result;
    voice=reinterpret_cast<CPKVoiceParams*>(source.bytes);
    memset(&source,0,sizeof source);
    voice->Overrides.Params.SetProbability(0.f);
    if (calls!=1 || errors) return 2;
    for (long index=0; index<65536; ++index) {
        memset(&source,index&255,sizeof source);
        before=0xface0000UL+index;
        voice->Overrides.WhichParams=before;
        result=source;
        unsigned long wanted=before|0x200;
        memcpy(result.bytes,&wanted,sizeof wanted);
        expected=(index-32768)/16.f;
        calls=0;
        voice->SetScale(expected);
        if (errors || calls!=1 || memcmp(&source,&result,sizeof source)) return 1;
    }
    puts("00c20420_TEST PASS 65536 full records");
    return 0;
}
