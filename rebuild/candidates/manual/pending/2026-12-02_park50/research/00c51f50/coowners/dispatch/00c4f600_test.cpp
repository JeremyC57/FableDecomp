#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_EAX30_LISTENER_ORIGINAL_TAG
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#define FABLE_RETAIL_CCODAEAX_DISPATCH
#ifndef _MSC_VER
#define FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#endif
#include "rebuild_abi.h"
#include "engine/CCodaEAX.h"
enum {
    DSPROPERTY_EAX30LISTENER_NONE,
    DSPROPERTY_EAX30LISTENER_ALLPARAMETERS,
    DSPROPERTY_EAX30LISTENER_ENVIRONMENT,
    DSPROPERTY_EAX30LISTENER_ENVIRONMENTSIZE,
    DSPROPERTY_EAX30LISTENER_ENVIRONMENTDIFFUSION,
    DSPROPERTY_EAX30LISTENER_ROOM,
    DSPROPERTY_EAX30LISTENER_ROOMHF,
    DSPROPERTY_EAX30LISTENER_ROOMLF,
    DSPROPERTY_EAX30LISTENER_DECAYTIME,
    DSPROPERTY_EAX30LISTENER_DECAYHFRATIO,
    DSPROPERTY_EAX30LISTENER_DECAYLFRATIO,
    DSPROPERTY_EAX30LISTENER_REFLECTIONS,
    DSPROPERTY_EAX30LISTENER_REFLECTIONSDELAY,
    DSPROPERTY_EAX30LISTENER_REFLECTIONSPAN,
    DSPROPERTY_EAX30LISTENER_REVERB,
    DSPROPERTY_EAX30LISTENER_REVERBDELAY,
    DSPROPERTY_EAX30LISTENER_REVERBPAN,
    DSPROPERTY_EAX30LISTENER_ECHOTIME,
    DSPROPERTY_EAX30LISTENER_ECHODEPTH,
    DSPROPERTY_EAX30LISTENER_MODULATIONTIME,
    DSPROPERTY_EAX30LISTENER_MODULATIONDEPTH,
    DSPROPERTY_EAX30LISTENER_AIRABSORPTIONHF,
    DSPROPERTY_EAX30LISTENER_HFREFERENCE,
    DSPROPERTY_EAX30LISTENER_LFREFERENCE,
    DSPROPERTY_EAX30LISTENER_ROOMROLLOFFFACTOR,
    DSPROPERTY_EAX30LISTENER_FLAGS
};
enum {
    DSPROPERTY_EAX30BUFFER_NONE,
    DSPROPERTY_EAX30BUFFER_ALLPARAMETERS,
    DSPROPERTY_EAX30BUFFER_OBSTRUCTIONPARAMETERS,
    DSPROPERTY_EAX30BUFFER_OCCLUSIONPARAMETERS,
    DSPROPERTY_EAX30BUFFER_EXCLUSIONPARAMETERS,
    DSPROPERTY_EAX30BUFFER_DIRECT,
    DSPROPERTY_EAX30BUFFER_DIRECTHF,
    DSPROPERTY_EAX30BUFFER_ROOM,
    DSPROPERTY_EAX30BUFFER_ROOMHF,
    DSPROPERTY_EAX30BUFFER_OBSTRUCTION,
    DSPROPERTY_EAX30BUFFER_OBSTRUCTIONLFRATIO,
    DSPROPERTY_EAX30BUFFER_OCCLUSION,
    DSPROPERTY_EAX30BUFFER_OCCLUSIONLFRATIO,
    DSPROPERTY_EAX30BUFFER_OCCLUSIONROOMRATIO,
    DSPROPERTY_EAX30BUFFER_OCCLUSIONDIRECTRATIO,
    DSPROPERTY_EAX30BUFFER_EXCLUSION,
    DSPROPERTY_EAX30BUFFER_EXCLUSIONLFRATIO,
    DSPROPERTY_EAX30BUFFER_OUTSIDEVOLUMEHF,
    DSPROPERTY_EAX30BUFFER_DOPPLERFACTOR,
    DSPROPERTY_EAX30BUFFER_ROLLOFFFACTOR,
    DSPROPERTY_EAX30BUFFER_ROOMROLLOFFFACTOR,
    DSPROPERTY_EAX30BUFFER_AIRABSORPTIONFACTOR,
    DSPROPERTY_EAX30BUFFER_FLAGS
};
#define DSPROPERTY_EAX30_DEFERRED 0x80000000UL


extern "C" const GUID DSPROPSETID_EAX30_ListenerProperties = {1,0,0,{0}};
extern "C" const GUID DSPROPSETID_EAX30_BufferProperties = {2,0,0,{0}};
extern "C" const GUID EAXPROPERTYID_EAX40_Context = {3,0,0,{0}};
extern "C" const GUID EAXPROPERTYID_EAX40_Source = {4,0,0,{0}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot0 = {5,0,0,{0}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot1 = {6,0,0,{0}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot2 = {7,0,0,{0}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot3 = {8,0,0,{0}};

static unsigned int voice_calls, listener_calls;
static void* expected_data;
static unsigned long expected_size, expected_id;
static EAXSOURCE_tag* expected_voice;
int CCodaEAX::SetCODAListenerProperty(void* props) {
    assert(props == &m_EAX3State);
    ++listener_calls;
    return -1;
}
int CCodaEAX::SetCODASourceProperty(unsigned int source, EAXGUID version, unsigned int id, void* data, unsigned int size) {
    assert(source == static_cast<unsigned int>(reinterpret_cast<size_t>(expected_voice)) && version == EAX3B && data == expected_data);
    assert(size == expected_size && id == expected_id && listener_calls == 0);
    ++voice_calls;
    return -1;
}
static const GUID* currentSet;
static EAX30LISTENERPROPERTIES* listenerState;
static unsigned checks;
int CCodaEAX::Create() {
    listenerState=&m_EAX3State;
    ++checks;
    return EAXSet(currentSet,expected_id,expected_voice,expected_data,expected_size);
}
CCodaObjectBase::~CCodaObjectBase() {}
extern "C" void FABLE_CDECL CodaFree(void* p) { free(p); }
static CCodaEAX manager;
static EAXSOURCE_tag voice;
template<class T>
static void check(const GUID& set, unsigned long id, T& value, unsigned int want_voice, unsigned int want_listener) {
    expected_data = &value; expected_voice = &voice;
    expected_size = sizeof(T); expected_id = id;
    voice_calls = listener_calls = 0;
    currentSet=&set;
    assert(manager.Create()==0);
    assert(voice_calls == want_voice && listener_calls == want_listener);
}
int main() {
    long integer = 0;
    const GUID unknown = {99,0,0,{0}};
    check(unknown,0,integer,0,0);
    check(EAXPROPERTYID_EAX40_Context,0,integer,0,0);
    check(EAXPROPERTYID_EAX40_Source,0,integer,0,0);
    check(EAXPROPERTYID_EAX40_FXSlot0,0,integer,0,0);
    check(EAXPROPERTYID_EAX40_FXSlot1,0,integer,0,0);
    check(EAXPROPERTYID_EAX40_FXSlot2,0,integer,0,0);
    check(EAXPROPERTYID_EAX40_FXSlot3,0,integer,0,0);
    check(DSPROPSETID_EAX30_BufferProperties, 99,integer,0,0);
    check(DSPROPSETID_EAX30_BufferProperties, DSPROPERTY_EAX30BUFFER_NONE,integer,1,1);
    check(DSPROPSETID_EAX30_BufferProperties, DSPROPERTY_EAX30BUFFER_NONE|DSPROPERTY_EAX30_DEFERRED,integer,0,0);
    {
        EAX30BUFFERPROPERTIES value;
        memset(&value,0,sizeof(value));

        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_ALLPARAMETERS,value,0,0);
        value.lRoom=4;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_ALLPARAMETERS,value,1,1);
        assert(!memcmp(&value,&voice.EAX30BP,sizeof(value)));
    }
    {
        long value = 2;
        voice.EAX30BP.lDirect = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_DIRECT,value,1,1);
        assert(voice.EAX30BP.lDirect == value);
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_DIRECT,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_DIRECT|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(voice.EAX30BP.lDirect == value);
    }
    {
        long value = 2;
        voice.EAX30BP.lDirectHF = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_DIRECTHF,value,1,1);
        assert(voice.EAX30BP.lDirectHF == value);
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_DIRECTHF,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_DIRECTHF|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(voice.EAX30BP.lDirectHF == value);
    }
    {
        long value = 2;
        voice.EAX30BP.lRoom = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_ROOM,value,1,1);
        assert(voice.EAX30BP.lRoom == value);
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_ROOM,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_ROOM|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(voice.EAX30BP.lRoom == value);
    }
    {
        long value = 2;
        voice.EAX30BP.lRoomHF = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_ROOMHF,value,1,1);
        assert(voice.EAX30BP.lRoomHF == value);
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_ROOMHF,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_ROOMHF|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(voice.EAX30BP.lRoomHF == value);
    }
    {
        long value = 2;
        voice.EAX30BP.lObstruction = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OBSTRUCTION,value,1,1);
        assert(voice.EAX30BP.lObstruction == value);
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OBSTRUCTION,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OBSTRUCTION|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(voice.EAX30BP.lObstruction == value);
    }
    {
        float value = 2;
        voice.EAX30BP.flObstructionLFRatio = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OBSTRUCTIONLFRATIO,value,1,1);
        assert(voice.EAX30BP.flObstructionLFRatio == value);
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OBSTRUCTIONLFRATIO,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OBSTRUCTIONLFRATIO|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(voice.EAX30BP.flObstructionLFRatio == value);
    }
    {
        long value = 2;
        voice.EAX30BP.lOcclusion = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OCCLUSION,value,1,1);
        assert(voice.EAX30BP.lOcclusion == value);
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OCCLUSION,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OCCLUSION|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(voice.EAX30BP.lOcclusion == value);
    }
    {
        float value = 2;
        voice.EAX30BP.flOcclusionLFRatio = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OCCLUSIONLFRATIO,value,1,1);
        assert(voice.EAX30BP.flOcclusionLFRatio == value);
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OCCLUSIONLFRATIO,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OCCLUSIONLFRATIO|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(voice.EAX30BP.flOcclusionLFRatio == value);
    }
    {
        float value = 2;
        voice.EAX30BP.flOcclusionRoomRatio = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OCCLUSIONROOMRATIO,value,1,1);
        assert(voice.EAX30BP.flOcclusionRoomRatio == value);
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OCCLUSIONROOMRATIO,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OCCLUSIONROOMRATIO|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(voice.EAX30BP.flOcclusionRoomRatio == value);
    }
    {
        float value = 2;
        voice.EAX30BP.flOcclusionDirectRatio = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OCCLUSIONDIRECTRATIO,value,1,1);
        assert(voice.EAX30BP.flOcclusionDirectRatio == value);
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OCCLUSIONDIRECTRATIO,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OCCLUSIONDIRECTRATIO|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(voice.EAX30BP.flOcclusionDirectRatio == value);
    }
    {
        long value = 2;
        voice.EAX30BP.lExclusion = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_EXCLUSION,value,1,1);
        assert(voice.EAX30BP.lExclusion == value);
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_EXCLUSION,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_EXCLUSION|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(voice.EAX30BP.lExclusion == value);
    }
    {
        float value = 2;
        voice.EAX30BP.flExclusionLFRatio = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_EXCLUSIONLFRATIO,value,1,1);
        assert(voice.EAX30BP.flExclusionLFRatio == value);
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_EXCLUSIONLFRATIO,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_EXCLUSIONLFRATIO|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(voice.EAX30BP.flExclusionLFRatio == value);
    }
    {
        long value = 2;
        voice.EAX30BP.lOutsideVolumeHF = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OUTSIDEVOLUMEHF,value,1,1);
        assert(voice.EAX30BP.lOutsideVolumeHF == value);
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OUTSIDEVOLUMEHF,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OUTSIDEVOLUMEHF|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(voice.EAX30BP.lOutsideVolumeHF == value);
    }
    {
        float value = 2;
        voice.EAX30BP.flDopplerFactor = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_DOPPLERFACTOR,value,1,1);
        assert(voice.EAX30BP.flDopplerFactor == value);
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_DOPPLERFACTOR,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_DOPPLERFACTOR|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(voice.EAX30BP.flDopplerFactor == value);
    }
    {
        float value = 2;
        voice.EAX30BP.flRolloffFactor = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_ROLLOFFFACTOR,value,1,1);
        assert(voice.EAX30BP.flRolloffFactor == value);
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_ROLLOFFFACTOR,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_ROLLOFFFACTOR|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(voice.EAX30BP.flRolloffFactor == value);
    }
    {
        float value = 2;
        voice.EAX30BP.flRoomRolloffFactor = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_ROOMROLLOFFFACTOR,value,1,1);
        assert(voice.EAX30BP.flRoomRolloffFactor == value);
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_ROOMROLLOFFFACTOR,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_ROOMROLLOFFFACTOR|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(voice.EAX30BP.flRoomRolloffFactor == value);
    }
    {
        float value = 2;
        voice.EAX30BP.flAirAbsorptionFactor = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_AIRABSORPTIONFACTOR,value,1,1);
        assert(voice.EAX30BP.flAirAbsorptionFactor == value);
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_AIRABSORPTIONFACTOR,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_AIRABSORPTIONFACTOR|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(voice.EAX30BP.flAirAbsorptionFactor == value);
    }
    {
        unsigned long value = 2;
        voice.EAX30BP.ulFlags = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_FLAGS,value,1,1);
        assert(voice.EAX30BP.ulFlags == value);
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_FLAGS,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_FLAGS|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(voice.EAX30BP.ulFlags == value);
    }
    {
        EAXOBSTRUCTIONPROPERTIES value; memset(&value,0,sizeof(value));
        voice.EAX30BP.lObstruction = 0;
        voice.EAX30BP.flObstructionLFRatio = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OBSTRUCTIONPARAMETERS,value,0,0);
        value.lObstruction = 2;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OBSTRUCTIONPARAMETERS,value,1,1);
        assert(voice.EAX30BP.lObstruction == 2);
        value.flObstructionLFRatio = 2;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OBSTRUCTIONPARAMETERS,value,1,1);
        assert(voice.EAX30BP.flObstructionLFRatio == 2);
    }
    {
        EAXOCCLUSIONPROPERTIES value; memset(&value,0,sizeof(value));
        voice.EAX30BP.lOcclusion = 0;
        voice.EAX30BP.flOcclusionLFRatio = 0;
        voice.EAX30BP.flOcclusionRoomRatio = 0;
        voice.EAX30BP.flOcclusionDirectRatio = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OCCLUSIONPARAMETERS,value,0,0);
        value.lOcclusion = 2;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OCCLUSIONPARAMETERS,value,1,1);
        assert(voice.EAX30BP.lOcclusion == 2);
        value.flOcclusionLFRatio = 2;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OCCLUSIONPARAMETERS,value,1,1);
        assert(voice.EAX30BP.flOcclusionLFRatio == 2);
        value.flOcclusionRoomRatio = 2;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OCCLUSIONPARAMETERS,value,1,1);
        assert(voice.EAX30BP.flOcclusionRoomRatio == 2);
        value.flOcclusionDirectRatio = 2;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_OCCLUSIONPARAMETERS,value,1,1);
        assert(voice.EAX30BP.flOcclusionDirectRatio == 2);
    }
    {
        EAXEXCLUSIONPROPERTIES value; memset(&value,0,sizeof(value));
        voice.EAX30BP.lExclusion = 0;
        voice.EAX30BP.flExclusionLFRatio = 0;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_EXCLUSIONPARAMETERS,value,0,0);
        value.lExclusion = 2;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_EXCLUSIONPARAMETERS,value,1,1);
        assert(voice.EAX30BP.lExclusion == 2);
        value.flExclusionLFRatio = 2;
        check(DSPROPSETID_EAX30_BufferProperties,DSPROPERTY_EAX30BUFFER_EXCLUSIONPARAMETERS,value,1,1);
        assert(voice.EAX30BP.flExclusionLFRatio == 2);
    }
    check(DSPROPSETID_EAX30_ListenerProperties, 99,integer,0,0);
    check(DSPROPSETID_EAX30_ListenerProperties, DSPROPERTY_EAX30LISTENER_NONE,integer,0,1);
    check(DSPROPSETID_EAX30_ListenerProperties, DSPROPERTY_EAX30LISTENER_NONE|DSPROPERTY_EAX30_DEFERRED,integer,0,0);
    {
        EAX30LISTENERPROPERTIES value;
        memset(&value,0,sizeof(value));

        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ALLPARAMETERS,value,0,1);
        value.lRoom=4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ALLPARAMETERS,value,0,1);
        assert(!memcmp(&value,listenerState,sizeof(value)));
    }
    {
        long value = 2;
        listenerState->lRoom = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ROOM,value,0,1);
        assert(listenerState->lRoom == value);
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ROOM,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ROOM|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(listenerState->lRoom == value);
    }
    {
        long value = 2;
        listenerState->lRoomHF = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ROOMHF,value,0,1);
        assert(listenerState->lRoomHF == value);
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ROOMHF,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ROOMHF|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(listenerState->lRoomHF == value);
    }
    {
        long value = 2;
        listenerState->lRoomLF = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ROOMLF,value,0,1);
        assert(listenerState->lRoomLF == value);
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ROOMLF,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ROOMLF|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(listenerState->lRoomLF == value);
    }
    {
        float value = 2;
        listenerState->flDecayTime = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_DECAYTIME,value,0,1);
        assert(listenerState->flDecayTime == value);
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_DECAYTIME,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_DECAYTIME|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(listenerState->flDecayTime == value);
    }
    {
        float value = 2;
        listenerState->flDecayHFRatio = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_DECAYHFRATIO,value,0,1);
        assert(listenerState->flDecayHFRatio == value);
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_DECAYHFRATIO,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_DECAYHFRATIO|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(listenerState->flDecayHFRatio == value);
    }
    {
        float value = 2;
        listenerState->flDecayLFRatio = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_DECAYLFRATIO,value,0,1);
        assert(listenerState->flDecayLFRatio == value);
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_DECAYLFRATIO,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_DECAYLFRATIO|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(listenerState->flDecayLFRatio == value);
    }
    {
        long value = 2;
        listenerState->lReflections = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_REFLECTIONS,value,0,1);
        assert(listenerState->lReflections == value);
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_REFLECTIONS,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_REFLECTIONS|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(listenerState->lReflections == value);
    }
    {
        float value = 2;
        listenerState->flReflectionsDelay = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_REFLECTIONSDELAY,value,0,1);
        assert(listenerState->flReflectionsDelay == value);
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_REFLECTIONSDELAY,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_REFLECTIONSDELAY|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(listenerState->flReflectionsDelay == value);
    }
    {
        long value = 2;
        listenerState->lReverb = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_REVERB,value,0,1);
        assert(listenerState->lReverb == value);
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_REVERB,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_REVERB|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(listenerState->lReverb == value);
    }
    {
        float value = 2;
        listenerState->flEnvironmentSize = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ENVIRONMENTSIZE,value,0,1);
        assert(listenerState->flEnvironmentSize == value);
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ENVIRONMENTSIZE,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ENVIRONMENTSIZE|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(listenerState->flEnvironmentSize == value);
    }
    {
        float value = 2;
        listenerState->flEnvironmentDiffusion = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ENVIRONMENTDIFFUSION,value,0,1);
        assert(listenerState->flEnvironmentDiffusion == value);
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ENVIRONMENTDIFFUSION,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ENVIRONMENTDIFFUSION|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(listenerState->flEnvironmentDiffusion == value);
    }
    {
        float value = 2;
        listenerState->flEchoTime = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ECHOTIME,value,0,1);
        assert(listenerState->flEchoTime == value);
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ECHOTIME,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ECHOTIME|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(listenerState->flEchoTime == value);
    }
    {
        float value = 2;
        listenerState->flEchoDepth = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ECHODEPTH,value,0,1);
        assert(listenerState->flEchoDepth == value);
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ECHODEPTH,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ECHODEPTH|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(listenerState->flEchoDepth == value);
    }
    {
        float value = 2;
        listenerState->flModulationTime = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_MODULATIONTIME,value,0,1);
        assert(listenerState->flModulationTime == value);
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_MODULATIONTIME,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_MODULATIONTIME|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(listenerState->flModulationTime == value);
    }
    {
        float value = 2;
        listenerState->flModulationDepth = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_MODULATIONDEPTH,value,0,1);
        assert(listenerState->flModulationDepth == value);
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_MODULATIONDEPTH,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_MODULATIONDEPTH|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(listenerState->flModulationDepth == value);
    }
    {
        float value = 2;
        listenerState->flAirAbsorptionHF = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_AIRABSORPTIONHF,value,0,1);
        assert(listenerState->flAirAbsorptionHF == value);
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_AIRABSORPTIONHF,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_AIRABSORPTIONHF|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(listenerState->flAirAbsorptionHF == value);
    }
    {
        unsigned long value = 2;
        listenerState->ulFlags = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_FLAGS,value,0,1);
        assert(listenerState->ulFlags == value);
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_FLAGS,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_FLAGS|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(listenerState->ulFlags == value);
    }
    {
        float value = 2;
        listenerState->flHFReference = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_HFREFERENCE,value,0,1);
        assert(listenerState->flHFReference == value);
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_HFREFERENCE,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_HFREFERENCE|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(listenerState->flHFReference == value);
    }
    {
        float value = 2;
        listenerState->flLFReference = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_LFREFERENCE,value,0,1);
        assert(listenerState->flLFReference == value);
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_LFREFERENCE,value,0,0);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_LFREFERENCE|DSPROPERTY_EAX30_DEFERRED,value,0,0);
        assert(listenerState->flLFReference == value);
    }
    {
        EAXVECTOR value = {0,0,0};
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_REFLECTIONSPAN,value,0,0);
        value.x = 4; check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_REFLECTIONSPAN,value,0,1);
        assert(listenerState->vReflectionsPan.x == 4);
        value.y = 4; check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_REFLECTIONSPAN,value,0,1);
        assert(listenerState->vReflectionsPan.y == 4);
        value.z = 4; check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_REFLECTIONSPAN,value,0,1);
        assert(listenerState->vReflectionsPan.z == 4);
    }
    {
        EAXVECTOR value = {0,0,0};
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_REVERBPAN,value,0,0);
        value.x = 4; check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_REVERBPAN,value,0,1);
        assert(listenerState->vReverbPan.x == 4);
        value.y = 4; check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_REVERBPAN,value,0,1);
        assert(listenerState->vReverbPan.y == 4);
        value.z = 4; check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_REVERBPAN,value,0,1);
        assert(listenerState->vReverbPan.z == 4);
    }
    {
        float value = 2; listenerState->flDecayTime = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ROOMROLLOFFFACTOR,value,0,1);
        assert(listenerState->flRoomRolloffFactor == 2 && listenerState->flDecayTime == 2);
        listenerState->flReverbDelay = 0;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_REVERBDELAY,value,0,0);
        assert(listenerState->flReverbDelay == 2);
        value = 4;
        check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_REVERBDELAY,value,0,1);
        assert(listenerState->flReverbDelay == 4);
        for(unsigned long index=0; index<26; ++index) {
            check(DSPROPSETID_EAX30_ListenerProperties,DSPROPERTY_EAX30LISTENER_ENVIRONMENT,index,0,1);
            assert(listenerState->ulEnvironment == index);
        }
        assert(listenerState->lRoom == -1000 && listenerState->flEnvironmentSize == 1);
    }
    printf("00c4f600_TEST PASS %u cases\n",checks);
    return 0;
}
