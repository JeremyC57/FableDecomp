// CEAXListener::EAX4FXSlot(unsigned long,unsigned long,void *,unsigned long,_CHANGES * *) -- dispatch reverb and FX slot updates with deferred commit.
// Leaf: ?EAX4FXSlot@CEAXListener@@QAEHKKPAXKPAPAU_CHANGES@@@Z
// Identity (naming kit n07, 2026-12-15): GameCODA 2.10 CODAApi.lib ?EAX4FXSlot@CEAXListener@@QAEHKKPAXKPAPAU_CHANGES@@@Z (one source: the SDK;
//   no PDB covers the audio library). The body is the SDK member's: an EAX 4 FX-slot property set (slot < 4 indexes eax4FXSlot[], the reverb
//   parameters only while the slot holds EAX_REVERB_EFFECT, the changes list out), and it follows the landed EAX4Context 0x00C683C0, the
//   SDK sibling with the same (property, data, size, changes) tail. Was the placeholder SetEffectProperty_00c68f90; its first call 0x00C60410
//   is the SDK DeleteChangesList (was the descriptive ClearEvents).
// Pass 34 r06: the commit 0x00C67F60 is spelt as GameCODA 2.10 EAX4Translation.obj names it, CommitEAX3 (engine/CEAXListener.h
//   FABLE_RETAIL_CEAXLISTENER_PRIMARY_FX_SLOT; was the descriptive CommitDeferredSettings).
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CEAXLISTENER_PRIMARY_FX_SLOT
#include "engine/CEAXListener.h"
#include <string.h>
#pragma intrinsic(memcmp)
int CEAXListener::EAX4FXSlot(unsigned long slot,unsigned long property,void* value,unsigned long size,_CHANGES** events)
{
 long result=-3;
 DeleteChangesList();
 if(slot>=4)return result;
 unsigned long parameter=property&0x7fffffff;
 if(parameter<0x10000){
  if(memcmp(&m_Source.eax4FXSlot[slot].guidLoadEffect,&EAX_REVERB_EFFECT,sizeof(GUID))!=0){result=-9;m_lEAX4ErrorCode=-3;}
  else switch(parameter){
  case EAXREVERB_NONE:result=0;break;
 case EAXREVERB_ALLPARAMETERS:
  if(value&&size>=sizeof(EAXREVERBPROPERTIES))result=SetReverbAllParameters(slot,(const EAXREVERBPROPERTIES*)value);
  break;
 case EAXREVERB_ENVIRONMENT:
  if(value&&size>=sizeof(unsigned long))result=SetEnvironment(slot,*(const unsigned long*)value);
  break;
 case EAXREVERB_ENVIRONMENTSIZE:
  if(value&&size>=sizeof(float))result=SetEnvironmentSize(slot,*(const float*)value);
  break;
 case EAXREVERB_ENVIRONMENTDIFFUSION:
  if(value&&size>=sizeof(float))result=SetEnvironmentDiffusion(slot,*(const float*)value);
  break;
 case EAXREVERB_ROOM:
  if(value&&size>=sizeof(long))result=SetRoom(slot,*(const long*)value);
  break;
 case EAXREVERB_ROOMHF:
  if(value&&size>=sizeof(long))result=SetRoomHF(slot,*(const long*)value);
  break;
 case EAXREVERB_ROOMLF:
  if(value&&size>=sizeof(long))result=SetRoomLF(slot,*(const long*)value);
  break;
 case EAXREVERB_DECAYTIME:
  if(value&&size>=sizeof(float))result=SetDecayTime(slot,*(const float*)value,true,false);
  break;
 case EAXREVERB_DECAYHFRATIO:
  if(value&&size>=sizeof(float))result=SetDecayHFRatio(slot,*(const float*)value);
  break;
 case EAXREVERB_DECAYLFRATIO:
  if(value&&size>=sizeof(float))result=SetDecayLFRatio(slot,*(const float*)value);
  break;
 case EAXREVERB_REFLECTIONS:
  if(value&&size>=sizeof(long))result=SetReflections(slot,*(const long*)value,true,false);
  break;
 case EAXREVERB_REFLECTIONSDELAY:
  if(value&&size>=sizeof(float))result=SetReflectionsDelay(slot,*(const float*)value,true,false);
  break;
 case EAXREVERB_REFLECTIONSPAN:
  if(value&&size>=sizeof(EAXVECTOR))result=SetReflectionsPan(slot,*(const EAXVECTOR*)value);
  break;
 case EAXREVERB_REVERB:
  if(value&&size>=sizeof(long))result=SetReverb(slot,*(const long*)value,true,false);
  break;
 case EAXREVERB_REVERBDELAY:
  if(value&&size>=sizeof(float))result=SetReverbDelay(slot,*(const float*)value,true,false);
  break;
 case EAXREVERB_REVERBPAN:
  if(value&&size>=sizeof(EAXVECTOR))result=SetReverbPan(slot,*(const EAXVECTOR*)value);
  break;
 case EAXREVERB_ECHOTIME:
  if(value&&size>=sizeof(float))result=SetEchoTime(slot,*(const float*)value,true,false);
  break;
 case EAXREVERB_ECHODEPTH:
  if(value&&size>=sizeof(float))result=SetEchoDepth(slot,*(const float*)value);
  break;
 case EAXREVERB_MODULATIONTIME:
  if(value&&size>=sizeof(float))result=SetModulationTime(slot,*(const float*)value,true,false);
  break;
 case EAXREVERB_MODULATIONDEPTH:
  if(value&&size>=sizeof(float))result=SetModulationDepth(slot,*(const float*)value);
  break;
 case EAXREVERB_AIRABSORPTIONHF:
  if(value&&size>=sizeof(float))result=SetSlotAirAbsorptionHF(slot,*(const float*)value);
  break;
 case EAXREVERB_HFREFERENCE:
  if(value&&size>=sizeof(float))result=SetSlotHFReference(slot,*(const float*)value);
  break;
 case EAXREVERB_LFREFERENCE:
  if(value&&size>=sizeof(float))result=SetLFReference(slot,*(const float*)value);
  break;
 case EAXREVERB_ROOMROLLOFFFACTOR:
  if(value&&size>=sizeof(float))result=SetRoomRolloffFactor(slot,*(const float*)value);
  break;
 case EAXREVERB_FLAGS:
  if(value&&size>=sizeof(unsigned long))result=SetReverbFlags(slot,*(const unsigned long*)value);
  break;
  default:result=-3;break;
  }
 }else{
  switch(property){
  case EAXFXSLOT_NONE:result=0;break;
 case EAXFXSLOT_ALLPARAMETERS:
  if(value&&size>=sizeof(EAXFXSLOTPROPERTIES))result=SetSlotProperty(slot,*(const EAXFXSLOTPROPERTIES*)value);
  break;
 case EAXFXSLOT_LOADEFFECT:
  if(value&&size>=sizeof(GUID))result=SetSlotLoadEffect(slot,*(const GUID*)value);
  break;
 case EAXFXSLOT_VOLUME:
  if(value&&size>=sizeof(long))result=SetSlotVolume(slot,*(const long*)value);
  break;
 case EAXFXSLOT_LOCK:
  if(value&&size>=sizeof(long))result=SetSlotLock(slot,*(const long*)value);
  break;
 case EAXFXSLOT_FLAGS:
  if(value&&size>=sizeof(unsigned long))result=SetSlotFlags(slot,*(const unsigned long*)value);
  break;
  default:result=-3;break;
  }
 }
 if(result>=0&&!(property&0x80000000)){
  result=CommitEAX3();
  if(result>=0)*events=lpChanges;
 }
 return result;
}