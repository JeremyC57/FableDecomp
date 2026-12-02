// Leaf: ?EAXSet@CCodaEAX@@AAEHPBU_GUID@@IPAUEAXSOURCE_tag@@PAXI@Z
#define FABLE_RETAIL_EAX30_LISTENER_ORIGINAL_TAG
#define FABLE_RETAIL_CCODAEAX_DISPATCH
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#include "engine/CCodaEAX.h"
#include <stddef.h>

#include <string.h>
#ifdef _MSC_VER
#pragma intrinsic(memcmp, memcpy)
#endif

extern "C" const GUID DSPROPSETID_EAX30_ListenerProperties; // 0x012B9418
extern "C" const GUID DSPROPSETID_EAX30_BufferProperties;   // 0x012B9428
extern "C" const GUID EAXPROPERTYID_EAX40_Context;          // 0x012B9448
extern "C" const GUID EAXPROPERTYID_EAX40_Source;           // 0x012B94A8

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

int CCodaEAX::EAXSet(const GUID* propertySet, unsigned int id, EAXSOURCE_tag* voice, void* data, unsigned int size)
{
    CENVIRONMENT environments[26] = {
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -100,
         0,
         1.49f,
         0.83f,
         1.0f,
         -2602,
         0.007f,
         200,
         0.011f,
         7.5f,
         1.0f,
         1.0f,
         0.25f,
         0.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 0
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -6000,
         0,
         0.17f,
         0.1f,
         1.0f,
         -1204,
         0.001f,
         207,
         0.002f,
         1.4f,
         1.0f,
         1.0f,
         0.25f,
         0.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 1
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -454,
         0,
         0.4f,
         0.83f,
         1.0f,
         -1646,
         0.002f,
         53,
         0.003f,
         1.9f,
         1.0f,
         1.0f,
         0.25f,
         0.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 2
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -1200,
         0,
         1.49f,
         0.54f,
         1.0f,
         -370,
         0.007f,
         1030,
         0.011f,
         1.4f,
         1.0f,
         1.0f,
         0.25f,
         0.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 3
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -6000,
         0,
         0.5f,
         0.1f,
         1.0f,
         -1376,
         0.003f,
         -1104,
         0.004f,
         2.5f,
         1.0f,
         1.0f,
         0.25f,
         0.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 4
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -300,
         0,
         2.31f,
         0.64f,
         1.0f,
         -711,
         0.012f,
         83,
         0.017f,
         11.6f,
         1.0f,
         1.0f,
         0.25f,
         0.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 5
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -476,
         0,
         4.32f,
         0.37f,
         1.0f,
         -789,
         0.02f,
         -289,
         0.03f,
         21.6f,
         1.0f,
         1.0f,
         0.25f,
         0.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 6
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -500,
         0,
         3.92f,
         0.4f,
         1.0f,
         -1230,
         0.02f,
         -2,
         0.029f,
         19.6f,
         1.0f,
         1.0f,
         0.25f,
         0.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 7
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         0,
         0,
         2.91f,
         1.3f,
         1.0f,
         -602,
         0.015f,
         -302,
         0.022f,
         14.6f,
         1.0f,
         1.0f,
         0.25f,
         0.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 8
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -698,
         0,
         7.24f,
         0.22f,
         1.0f,
         -1166,
         0.02f,
         16,
         0.03f,
         36.2f,
         1.0f,
         1.0f,
         0.25f,
         0.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 9
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -1000,
         0,
         10.05f,
         0.16f,
         1.0f,
         -602,
         0.02f,
         198,
         0.03f,
         50.3f,
         1.0f,
         1.0f,
         0.25f,
         0.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 10
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -4000,
         0,
         0.3f,
         0.1f,
         1.0f,
         -1831,
         0.002f,
         -1630,
         0.03f,
         1.9f,
         1.0f,
         1.0f,
         0.25f,
         0.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 11
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -300,
         0,
         1.49f,
         0.59f,
         1.0f,
         -1219,
         0.007f,
         441,
         0.011f,
         1.8f,
         1.0f,
         1.0f,
         0.25f,
         0.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 12
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -237,
         0,
         2.7f,
         0.59f,
         1.0f,
         -1214,
         0.013f,
         395,
         0.02f,
         13.5f,
         1.0f,
         1.0f,
         0.25f,
         0.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 13
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -270,
         0,
         1.49f,
         0.86f,
         1.0f,
         -1204,
         0.007f,
         -4,
         0.011f,
         7.5f,
         0.3f,
         1.0f,
         0.125f,
         0.95f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 14
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -3300,
         0,
         1.49f,
         0.54f,
         1.0f,
         -2560,
         0.162f,
         -229,
         0.088f,
         38.0f,
         0.3f,
         1.0f,
         0.125f,
         1.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 15
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -800,
         0,
         1.49f,
         0.67f,
         1.0f,
         -2273,
         0.007f,
         -1691,
         0.011f,
         7.5f,
         0.5f,
         1.0f,
         0.25f,
         0.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 16
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -2500,
         0,
         1.49f,
         0.21f,
         1.0f,
         -2780,
         0.3f,
         -1434,
         0.1f,
         100.0f,
         0.27f,
         1.0f,
         0.25f,
         1.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 17
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -1000,
         0,
         1.49f,
         0.83f,
         1.0f,
         -10000,
         0.061f,
         500,
         0.025f,
         17.5f,
         1.0f,
         1.0f,
         0.125f,
         0.7f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 18
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -2000,
         0,
         1.49f,
         0.5f,
         1.0f,
         -2466,
         0.179f,
         -1926,
         0.1f,
         42.5f,
         0.21f,
         1.0f,
         0.25f,
         1.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 19
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         0,
         0,
         1.65f,
         1.5f,
         1.0f,
         -1363,
         0.008f,
         -1153,
         0.012f,
         8.3f,
         1.0f,
         1.0f,
         0.25f,
         0.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 20
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -1000,
         0,
         2.81f,
         0.14f,
         1.0f,
         429,
         0.014f,
         1023,
         0.021f,
         1.7f,
         0.8f,
         1.0f,
         0.25f,
         0.0f,
         0.25f,
         0.0f,
         5000,
         250,
         0.0f,
         -5}, // 21
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -4000,
         0,
         1.49f,
         0.1f,
         1.0f,
         -449,
         0.007f,
         1700,
         0.011f,
         1.8f,
         1.0f,
         1.0f,
         0.25f,
         0.0f,
         1.18f,
         0.35f,
         5000,
         250,
         0.0f,
         -5}, // 22
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         0,
         0,
         8.39f,
         1.39f,
         1.0f,
         -115,
         0.002f,
         985,
         0.03f,
         1.9f,
         0.5f,
         1.0f,
         0.25f,
         0.0f,
         0.25f,
         1.0f,
         5000,
         250,
         0.0f,
         -5}, // 23
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -400,
         0,
         17.23f,
         0.56f,
         1.0f,
         -1713,
         0.02f,
         -613,
         0.03f,
         1.8f,
         0.6f,
         1.0f,
         0.25f,
         1.0f,
         0.81f,
         0.31f,
         5000,
         250,
         0.0f,
         -5}, // 24
        {{0.0f, 0.0f, 0.0f},
         {0.0f, 0.0f, 0.0f},
         -1000,
         -151,
         0,
         7.56f,
         0.91f,
         1.0f,
         -626,
         0.02f,
         774,
         0.03f,
         1.0f,
         0.5f,
         1.0f,
         0.25f,
         0.0f,
         4.0f,
         1.0f,
         5000,
         250,
         0.0f,
         -5}, // 25
    };
    EAXGUID propertySetType;
    if (!memcmp(propertySet, &EAXPROPERTYID_EAX40_FXSlot0, sizeof(GUID)))
        propertySetType = EAX4FX0;
    else if (!memcmp(propertySet, &EAXPROPERTYID_EAX40_FXSlot1, sizeof(GUID)))
        propertySetType = EAX4FX1;
    else if (!memcmp(propertySet, &EAXPROPERTYID_EAX40_FXSlot2, sizeof(GUID)))
        propertySetType = EAX4FX2;
    else if (!memcmp(propertySet, &EAXPROPERTYID_EAX40_FXSlot3, sizeof(GUID)))
        propertySetType = EAX4FX3;
    else if (!memcmp(propertySet, &EAXPROPERTYID_EAX40_Context, sizeof(GUID)))
        propertySetType = EAX4CTX;
    else if (!memcmp(propertySet, &EAXPROPERTYID_EAX40_Source, sizeof(GUID)))
        propertySetType = EAX4S;
    else if (!memcmp(propertySet, &DSPROPSETID_EAX30_ListenerProperties, sizeof(GUID)))
        propertySetType = EAX3L;
    else if (!memcmp(propertySet, &DSPROPSETID_EAX30_BufferProperties, sizeof(GUID)))
        propertySetType = EAX3B;
    else
        propertySetType = NONE;

    bool changed = false;
    if (propertySetType & (EAX3B | EAX4S)) {
        if (propertySetType == EAX3B) {
            switch (id & ~DSPROPERTY_EAX30_DEFERRED) {
            case DSPROPERTY_EAX30BUFFER_NONE:
                changed = true;
                break;
            case DSPROPERTY_EAX30BUFFER_ALLPARAMETERS:
                if (!memcmp(&voice->EAX30BP, data, sizeof(EAX30BUFFERPROPERTIES)))
                    return 0;
                voice->EAX30BP = *(EAX30BUFFERPROPERTIES*)data;
                changed = true;
                break;
            case DSPROPERTY_EAX30BUFFER_OBSTRUCTIONPARAMETERS: {
                EAXOBSTRUCTIONPROPERTIES* obstruction = (EAXOBSTRUCTIONPROPERTIES*)data;
                if (voice->EAX30BP.lObstruction == obstruction->lObstruction &&
                    voice->EAX30BP.flObstructionLFRatio == obstruction->flObstructionLFRatio)
                    return 0;
                voice->EAX30BP.lObstruction = obstruction->lObstruction;
                voice->EAX30BP.flObstructionLFRatio = obstruction->flObstructionLFRatio;
                changed = true;
                break;
            }
            case DSPROPERTY_EAX30BUFFER_OCCLUSIONPARAMETERS: {
                EAXOCCLUSIONPROPERTIES* occlusion = (EAXOCCLUSIONPROPERTIES*)data;
                if (voice->EAX30BP.lOcclusion == occlusion->lOcclusion &&
                    voice->EAX30BP.flOcclusionLFRatio == occlusion->flOcclusionLFRatio &&
                    voice->EAX30BP.flOcclusionRoomRatio == occlusion->flOcclusionRoomRatio &&
                    voice->EAX30BP.flOcclusionDirectRatio == occlusion->flOcclusionDirectRatio)
                    return 0;
                voice->EAX30BP.lOcclusion = occlusion->lOcclusion;
                voice->EAX30BP.flOcclusionLFRatio = occlusion->flOcclusionLFRatio;
                voice->EAX30BP.flOcclusionRoomRatio = occlusion->flOcclusionRoomRatio;
                voice->EAX30BP.flOcclusionDirectRatio = occlusion->flOcclusionDirectRatio;
                changed = true;
                break;
            }
            case DSPROPERTY_EAX30BUFFER_EXCLUSIONPARAMETERS: {
                EAXEXCLUSIONPROPERTIES* exclusion = (EAXEXCLUSIONPROPERTIES*)data;
                if (voice->EAX30BP.lExclusion == exclusion->lExclusion &&
                    voice->EAX30BP.flExclusionLFRatio == exclusion->flExclusionLFRatio)
                    return 0;
                voice->EAX30BP.lExclusion = exclusion->lExclusion;
                voice->EAX30BP.flExclusionLFRatio = exclusion->flExclusionLFRatio;
                changed = true;
                break;
            }
            case DSPROPERTY_EAX30BUFFER_DIRECT:
                changed = voice->EAX30BP.lDirect != *(long*)data;
                voice->EAX30BP.lDirect = *(long*)data;
                break;
            case DSPROPERTY_EAX30BUFFER_DIRECTHF:
                changed = voice->EAX30BP.lDirectHF != *(long*)data;
                voice->EAX30BP.lDirectHF = *(long*)data;
                break;
            case DSPROPERTY_EAX30BUFFER_ROOM:
                changed = voice->EAX30BP.lRoom != *(long*)data;
                voice->EAX30BP.lRoom = *(long*)data;
                break;
            case DSPROPERTY_EAX30BUFFER_ROOMHF:
                changed = voice->EAX30BP.lRoomHF != *(long*)data;
                voice->EAX30BP.lRoomHF = *(long*)data;
                break;
            case DSPROPERTY_EAX30BUFFER_OBSTRUCTION:
                changed = voice->EAX30BP.lObstruction != *(long*)data;
                voice->EAX30BP.lObstruction = *(long*)data;
                break;
            case DSPROPERTY_EAX30BUFFER_OBSTRUCTIONLFRATIO:
                changed = voice->EAX30BP.flObstructionLFRatio != *(float*)data;
                voice->EAX30BP.flObstructionLFRatio = *(float*)data;
                break;
            case DSPROPERTY_EAX30BUFFER_OCCLUSION:
                changed = voice->EAX30BP.lOcclusion != *(long*)data;
                voice->EAX30BP.lOcclusion = *(long*)data;
                break;
            case DSPROPERTY_EAX30BUFFER_OCCLUSIONLFRATIO:
                changed = voice->EAX30BP.flOcclusionLFRatio != *(float*)data;
                voice->EAX30BP.flOcclusionLFRatio = *(float*)data;
                break;
            case DSPROPERTY_EAX30BUFFER_OCCLUSIONROOMRATIO:
                changed = voice->EAX30BP.flOcclusionRoomRatio != *(float*)data;
                voice->EAX30BP.flOcclusionRoomRatio = *(float*)data;
                break;
            case DSPROPERTY_EAX30BUFFER_OCCLUSIONDIRECTRATIO:
                changed = voice->EAX30BP.flOcclusionDirectRatio != *(float*)data;
                voice->EAX30BP.flOcclusionDirectRatio = *(float*)data;
                break;
            case DSPROPERTY_EAX30BUFFER_EXCLUSION:
                changed = voice->EAX30BP.lExclusion != *(long*)data;
                voice->EAX30BP.lExclusion = *(long*)data;
                break;
            case DSPROPERTY_EAX30BUFFER_EXCLUSIONLFRATIO:
                changed = voice->EAX30BP.flExclusionLFRatio != *(float*)data;
                voice->EAX30BP.flExclusionLFRatio = *(float*)data;
                break;
            case DSPROPERTY_EAX30BUFFER_OUTSIDEVOLUMEHF:
                changed = voice->EAX30BP.lOutsideVolumeHF != *(long*)data;
                voice->EAX30BP.lOutsideVolumeHF = *(long*)data;
                break;
            case DSPROPERTY_EAX30BUFFER_DOPPLERFACTOR:
                changed = voice->EAX30BP.flDopplerFactor != *(float*)data;
                voice->EAX30BP.flDopplerFactor = *(float*)data;
                break;
            case DSPROPERTY_EAX30BUFFER_ROLLOFFFACTOR:
                changed = voice->EAX30BP.flRolloffFactor != *(float*)data;
                voice->EAX30BP.flRolloffFactor = *(float*)data;
                break;
            case DSPROPERTY_EAX30BUFFER_ROOMROLLOFFFACTOR:
                changed = voice->EAX30BP.flRoomRolloffFactor != *(float*)data;
                voice->EAX30BP.flRoomRolloffFactor = *(float*)data;
                break;
            case DSPROPERTY_EAX30BUFFER_AIRABSORPTIONFACTOR:
                changed = voice->EAX30BP.flAirAbsorptionFactor != *(float*)data;
                voice->EAX30BP.flAirAbsorptionFactor = *(float*)data;
                break;
            case DSPROPERTY_EAX30BUFFER_FLAGS:
                changed = voice->EAX30BP.ulFlags != *(unsigned long*)data;
                voice->EAX30BP.ulFlags = *(unsigned long*)data;
                break;
            default:
                return 0;
            }
            if (!changed)
                return 0;
            if (id & DSPROPERTY_EAX30_DEFERRED)
                goto apply_listener;
            SetCODASourceProperty(static_cast<unsigned int>(reinterpret_cast<size_t>(voice)), EAX3B, id, data, size);
        }
    } else if (propertySetType & (EAX3L | EAX4FX0 | EAX4FX1 | EAX4FX2 | EAX4FX3 | EAX4CTX)) {
        if (propertySetType == EAX3L) {
            switch (id & ~DSPROPERTY_EAX30_DEFERRED) {
            case DSPROPERTY_EAX30LISTENER_NONE:
                changed = true;
                break;
            case DSPROPERTY_EAX30LISTENER_ALLPARAMETERS:
                if (memcmp(&m_EAX3State, data, sizeof(EAX30LISTENERPROPERTIES)))
                    m_EAX3State = *(EAX30LISTENERPROPERTIES*)data;
                changed = true;
                break;
            case DSPROPERTY_EAX30LISTENER_ROOM:
                changed = m_EAX3State.lRoom != *(long*)data;
                m_EAX3State.lRoom = *(long*)data;
                break;
            case DSPROPERTY_EAX30LISTENER_ROOMHF:
                changed = m_EAX3State.lRoomHF != *(long*)data;
                m_EAX3State.lRoomHF = *(long*)data;
                break;
            case DSPROPERTY_EAX30LISTENER_ROOMLF:
                changed = m_EAX3State.lRoomLF != *(long*)data;
                m_EAX3State.lRoomLF = *(long*)data;
                break;
            case DSPROPERTY_EAX30LISTENER_ROOMROLLOFFFACTOR:
                m_EAX3State.flRoomRolloffFactor = *(float*)data;
                // falls through (retail): the decay-time test and store follow
            case DSPROPERTY_EAX30LISTENER_DECAYTIME:
                changed = m_EAX3State.flDecayTime != *(float*)data;
                m_EAX3State.flDecayTime = *(float*)data;
                break;
            case DSPROPERTY_EAX30LISTENER_DECAYHFRATIO:
                changed = m_EAX3State.flDecayHFRatio != *(float*)data;
                m_EAX3State.flDecayHFRatio = *(float*)data;
                break;
            case DSPROPERTY_EAX30LISTENER_DECAYLFRATIO:
                changed = m_EAX3State.flDecayLFRatio != *(float*)data;
                m_EAX3State.flDecayLFRatio = *(float*)data;
                break;
            case DSPROPERTY_EAX30LISTENER_REFLECTIONS:
                changed = m_EAX3State.lReflections != *(long*)data;
                m_EAX3State.lReflections = *(long*)data;
                break;
            case DSPROPERTY_EAX30LISTENER_REFLECTIONSDELAY:
                changed = m_EAX3State.flReflectionsDelay != *(float*)data;
                m_EAX3State.flReflectionsDelay = *(float*)data;
                break;
            case DSPROPERTY_EAX30LISTENER_REFLECTIONSPAN: {
                EAXVECTOR* pan = (EAXVECTOR*)data;
                if (m_EAX3State.vReflectionsPan.x == pan->x &&
                    m_EAX3State.vReflectionsPan.y == pan->y &&
                    m_EAX3State.vReflectionsPan.z == pan->z)
                    return 0;
                m_EAX3State.vReflectionsPan = *pan;
                changed = true;
                break;
            }
            case DSPROPERTY_EAX30LISTENER_REVERB:
                changed = m_EAX3State.lReverb != *(long*)data;
                m_EAX3State.lReverb = *(long*)data;
                break;
            case DSPROPERTY_EAX30LISTENER_REVERBDELAY:
                // retail tests the room rolloff factor here and stores the reverb delay
                changed = m_EAX3State.flRoomRolloffFactor != *(float*)data;
                m_EAX3State.flReverbDelay = *(float*)data;
                break;
            case DSPROPERTY_EAX30LISTENER_REVERBPAN: {
                EAXVECTOR* pan = (EAXVECTOR*)data;
                if (m_EAX3State.vReverbPan.x == pan->x &&
                    m_EAX3State.vReverbPan.y == pan->y &&
                    m_EAX3State.vReverbPan.z == pan->z)
                    return 0;
                m_EAX3State.vReverbPan = *pan;
                changed = true;
                break;
            }
            case DSPROPERTY_EAX30LISTENER_ENVIRONMENT:
                m_EAX3State.ulEnvironment = *(unsigned long*)data;
                m_EAX3State.flAirAbsorptionHF =
                    (float)environments[m_EAX3State.ulEnvironment].iAirAbsorptionHF;
                m_EAX3State.flDecayHFRatio =
                    environments[m_EAX3State.ulEnvironment].fDecayHFRatio;
                m_EAX3State.flDecayTime =
                    environments[m_EAX3State.ulEnvironment].fDecayTime;
                m_EAX3State.flEnvironmentDiffusion =
                    environments[m_EAX3State.ulEnvironment].fDiffusion;
                m_EAX3State.flEnvironmentSize =
                    environments[m_EAX3State.ulEnvironment].fSize;
                m_EAX3State.flReflectionsDelay =
                    environments[m_EAX3State.ulEnvironment].fReflectionsDelay;
                m_EAX3State.flReverbDelay =
                    environments[m_EAX3State.ulEnvironment].fReverbDelay;
                m_EAX3State.flRoomRolloffFactor =
                    environments[m_EAX3State.ulEnvironment].fRolloff;
                m_EAX3State.lReflections =
                    environments[m_EAX3State.ulEnvironment].iReflections;
                m_EAX3State.lReverb = environments[m_EAX3State.ulEnvironment].iReverb;
                m_EAX3State.lRoom = environments[m_EAX3State.ulEnvironment].iLevel;
                m_EAX3State.lRoomHF = environments[m_EAX3State.ulEnvironment].iLevelHF;
                changed = true;
                break;
            case DSPROPERTY_EAX30LISTENER_ENVIRONMENTSIZE:
                changed = m_EAX3State.flEnvironmentSize != *(float*)data;
                m_EAX3State.flEnvironmentSize = *(float*)data;
                break;
            case DSPROPERTY_EAX30LISTENER_ENVIRONMENTDIFFUSION:
                changed = m_EAX3State.flEnvironmentDiffusion != *(float*)data;
                m_EAX3State.flEnvironmentDiffusion = *(float*)data;
                break;
            case DSPROPERTY_EAX30LISTENER_ECHOTIME:
                changed = m_EAX3State.flEchoTime != *(float*)data;
                m_EAX3State.flEchoTime = *(float*)data;
                break;
            case DSPROPERTY_EAX30LISTENER_ECHODEPTH:
                changed = m_EAX3State.flEchoDepth != *(float*)data;
                m_EAX3State.flEchoDepth = *(float*)data;
                break;
            case DSPROPERTY_EAX30LISTENER_MODULATIONTIME:
                changed = m_EAX3State.flModulationTime != *(float*)data;
                m_EAX3State.flModulationTime = *(float*)data;
                break;
            case DSPROPERTY_EAX30LISTENER_MODULATIONDEPTH:
                changed = m_EAX3State.flModulationDepth != *(float*)data;
                m_EAX3State.flModulationDepth = *(float*)data;
                break;
            case DSPROPERTY_EAX30LISTENER_AIRABSORPTIONHF:
                changed = m_EAX3State.flAirAbsorptionHF != *(float*)data;
                m_EAX3State.flAirAbsorptionHF = *(float*)data;
                break;
            case DSPROPERTY_EAX30LISTENER_FLAGS:
                changed = m_EAX3State.ulFlags != *(unsigned long*)data;
                m_EAX3State.ulFlags = *(unsigned long*)data;
                break;
            case DSPROPERTY_EAX30LISTENER_HFREFERENCE:
                changed = m_EAX3State.flHFReference != *(float*)data;
                m_EAX3State.flHFReference = *(float*)data;
                break;
            case DSPROPERTY_EAX30LISTENER_LFREFERENCE:
                changed = m_EAX3State.flLFReference != *(float*)data;
                m_EAX3State.flLFReference = *(float*)data;
                break;
            default:
                return 0;
            }
        }
    }
apply_listener:
    if (changed && !(id & DSPROPERTY_EAX30_DEFERRED))
        SetCODAListenerProperty(&m_EAX3State);
    return 0;
}
