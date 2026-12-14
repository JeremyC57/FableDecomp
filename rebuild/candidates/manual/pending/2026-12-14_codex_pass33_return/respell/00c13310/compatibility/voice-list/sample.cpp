#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_C3DVECTOR
#include "libpk/CCustomDriver.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"

extern CSoundEvent* observe(CSoundEventManager*,CDriver*,long,const CPKVoiceParams*,long*);
CSoundEvent* CSoundEventManager::StartEvent(CSample* sample,const CSoundPlayParameters* p,long value,
                                          CDriver* d,const CPKVoiceParams* voice,long* id) {
    if(sample!=d->m_pSample || p!=&d->Params) abort();
    return observe(this,d,value,voice,id);
}
