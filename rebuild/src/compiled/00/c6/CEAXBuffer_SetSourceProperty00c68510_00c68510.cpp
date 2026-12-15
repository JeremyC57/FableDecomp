// CEAXBuffer::EAX4Source(unsigned long,void *,unsigned long,_CHANGES * *) -- dispatch EAX 4 source updates and return committed notifications.
// Leaf: ?EAX4Source@CEAXBuffer@@QAEHKPAXKPAPAU_CHANGES@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C68510, 1184 bytes; callers 0x00C51F00 (CCodaEAX::SetEAX4Source) and the inlined
//   copy of SetEAX4Source in 0x00C51F50 (CCodaEAX::SetEAX4Buffer).
// Name (park50 P50EAX, 2026-12-03): GameCODA 2.10 SDK CODAApi.lib and CODAApiDbg.lib (EAX4Translation.obj / CodaEAX.obj) define and
//   call ?EAX4Source@CEAXBuffer@@QAEHKPAXKPAPAU_CHANGES@@@Z, the member engine/CEAXBuffer.h declares under
//   FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY. No PDB set names it (DESCRIPTIVE one-source:gamecoda-sdk). Was the pass 11 stand-in
//   SetSourceProperty_00c68510; the body is unchanged.
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#include "engine/CEAXBuffer.h"
int CEAXBuffer::EAX4Source(unsigned long property,void* value,unsigned long size,_CHANGES** events)
{
 int result=-3;
 m_lpEAXListener->DeleteChangesList();   // 0x00C60410 (GameCODA 2.10 name; naming kit n07)
 switch(property&0x7fffffff){
 case EAXSOURCE_NONE:result=0;break;
 case EAXSOURCE_ALLPARAMETERS:
  if(value&&size>=sizeof(EAXSOURCEPROPERTIES))result=SetAllParameters((const EAXSOURCEPROPERTIES*)value);
  break;
 case EAXSOURCE_OBSTRUCTIONPARAMETERS:
  if(value&&size>=sizeof(EAXOBSTRUCTIONPROPERTIES))result=SetObstructionParameters((const EAXOBSTRUCTIONPROPERTIES*)value);
  break;
 case EAXSOURCE_OCCLUSIONPARAMETERS:
  if(value&&size>=sizeof(EAXOCCLUSIONPROPERTIES))result=SetOcclusionParameters((const EAXOCCLUSIONPROPERTIES*)value);
  break;
 case EAXSOURCE_EXCLUSIONPARAMETERS:
  if(value&&size>=sizeof(EAXEXCLUSIONPROPERTIES))result=SetExclusionParameters((const EAXEXCLUSIONPROPERTIES*)value);
  break;
 case EAXSOURCE_DIRECT:
  if(value&&size>=sizeof(long))result=SetDirect(*(const long*)value);
  break;
 case EAXSOURCE_DIRECTHF:
  if(value&&size>=sizeof(long))result=SetDirectHF(*(const long*)value);
  break;
 case EAXSOURCE_ROOM:
  if(value&&size>=sizeof(long))result=SetRoom(*(const long*)value);
  break;
 case EAXSOURCE_ROOMHF:
  if(value&&size>=sizeof(long))result=SetRoomHF(*(const long*)value);
  break;
 case EAXSOURCE_OBSTRUCTION:
  if(value&&size>=sizeof(long))result=SetObstruction(*(const long*)value);
  break;
 case EAXSOURCE_OBSTRUCTIONLFRATIO:
  if(value&&size>=sizeof(float))result=SetObstructionLFRatio(*(const float*)value);
  break;
 case EAXSOURCE_OCCLUSION:
  if(value&&size>=sizeof(long))result=SetOcclusion(*(const long*)value);
  break;
 case EAXSOURCE_OCCLUSIONLFRATIO:
  if(value&&size>=sizeof(float))result=SetOcclusionLFRatio(*(const float*)value);
  break;
 case EAXSOURCE_OCCLUSIONROOMRATIO:
  if(value&&size>=sizeof(float))result=SetOcclusionRoomRatio(*(const float*)value);
  break;
 case EAXSOURCE_OCCLUSIONDIRECTRATIO:
  if(value&&size>=sizeof(float))result=SetOcclusionDirectRatio(*(const float*)value);
  break;
 case EAXSOURCE_EXCLUSION:
  if(value&&size>=sizeof(long))result=SetExclusion(*(const long*)value);
  break;
 case EAXSOURCE_EXCLUSIONLFRATIO:
  if(value&&size>=sizeof(float))result=SetExclusionLFRatio(*(const float*)value);
  break;
 case EAXSOURCE_OUTSIDEVOLUMEHF:
  if(value&&size>=sizeof(long))result=SetOutsideVolumeHF(*(const long*)value);
  break;
 case EAXSOURCE_DOPPLERFACTOR:
  if(value&&size>=sizeof(float))result=SetDopplerFactor(*(const float*)value);
  break;
 case EAXSOURCE_ROLLOFFFACTOR:
  if(value&&size>=sizeof(float))result=SetRolloffFactor(*(const float*)value);
  break;
 case EAXSOURCE_ROOMROLLOFFFACTOR:
  if(value&&size>=sizeof(float))result=SetRoomRolloffFactor(*(const float*)value);
  break;
 case EAXSOURCE_AIRABSORPTIONFACTOR:
  if(value&&size>=sizeof(float))result=SetAirAbsorptionFactor(*(const float*)value);
  break;
 case EAXSOURCE_FLAGS:
  if(value&&size>=sizeof(unsigned long))result=SetFlags(*(const unsigned long*)value);
  break;
 case EAXSOURCE_SENDPARAMETERS:
  if(value&&size>=sizeof(EAXSOURCESENDPROPERTIES))result=SetSendParameters((const EAXSOURCESENDPROPERTIES*)value,size);
  break;
 case EAXSOURCE_ALLSENDPARAMETERS:
  if(value&&size>=sizeof(EAXSOURCEALLSENDPROPERTIES))result=SetAllSendParameters((const EAXSOURCEALLSENDPROPERTIES*)value,size);
  break;
 case EAXSOURCE_OCCLUSIONSENDPARAMETERS:
  if(value&&size>=sizeof(EAXSOURCEOCCLUSIONSENDPROPERTIES))result=SetOcclusionSendParameters((const EAXSOURCEOCCLUSIONSENDPROPERTIES*)value,size);
  break;
 case EAXSOURCE_EXCLUSIONSENDPARAMETERS:
  if(value&&size>=sizeof(EAXSOURCEEXCLUSIONSENDPROPERTIES))result=SetExclusionSendParameters((const EAXSOURCEEXCLUSIONSENDPROPERTIES*)value,size);
  break;
 case EAXSOURCE_ACTIVEFXSLOTID:
  if(value&&size>=sizeof(GUID))result=SetActiveFXSlotID((const GUID*)value,size);
  break;
 default:result=-3;break;
 }
 if(result>=0&&!(property&0x80000000)){
  result=CommitEAX3();
  if(result>=0)*events=m_lpEAXListener->lpChanges;
 }
 return result;
}