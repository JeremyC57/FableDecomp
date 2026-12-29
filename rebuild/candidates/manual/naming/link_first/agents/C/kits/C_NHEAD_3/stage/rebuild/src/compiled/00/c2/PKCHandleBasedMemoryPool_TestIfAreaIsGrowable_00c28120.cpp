// Leaf: ?TestIfAreaIsGrowable@PKCHandleBasedMemoryPool@@AAEHPAVCHeader@1@J@Z
// PKCHandleBasedMemoryPool::TestIfAreaIsGrowable(CHeader*,long) -- test adjacent movable blocks.
// Retail 00c28120,210 bytes. Genuine virtual CanMoveResource native slot1.
// The virtual slots differ from the engine's pool: here MoveResource is slot 0 and CanMoveResource slot 1, there slot 0 is the deleting destructor.
#define FABLE_RETAIL_PKC_POOL_ENGINE_TWIN
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"

int PKCHandleBasedMemoryPool::TestIfAreaIsGrowable(CHeader* area,long required) {
 char* start=(char*)(area+1);
 char* end=start+area->Size+area->Padding;
 if(end-start>=required)return 1;
 CHeader* header=area->PrevContiguous;
 while(header) {
  if(header->Status!='N' && (header->Locked || !CanMoveResource(header->Resource,header->Handle)))break;
  start=(char*)(header+1);
  if(end-start>=required)return 1;
  header=header->PrevContiguous;
 }
 header=area->NextContiguous;
 while(header) {
  if(header->Status!='N' && (header->Locked || !CanMoveResource(header->Resource,header->Handle)))break;
  if((char*)(header+1)+header->Size+header->Padding-start>=required)return 1;
  header=header->NextContiguous;
 }
 return 0;
}
