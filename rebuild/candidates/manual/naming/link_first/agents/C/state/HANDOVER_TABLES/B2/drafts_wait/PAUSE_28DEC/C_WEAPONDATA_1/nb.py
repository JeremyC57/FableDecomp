import sys; sys.path.insert(0,'$S/lanes/CD2/lt/w'); import sweep; from sweep import *
sweep.pre=sweep.pre.replace('#include "fable_string.h"','#define FABLE_RETAIL_CCATEGORY_REMOVEITEM\n#define FABLE_RETAIL_CTCINVENTORYITEM_CATEGORY\n#include "fable_string.h"',1)
RM='''long category_def_index = %s;
 std::find_if(Categories.begin(), Categories.end(), CIsInventoryCategory(category_def_index))->RemoveItem(itemDefIndex, count);
}
'''
R='void NInventory::CTCInventoryBase::RemoveItemFromInventory(long itemDefIndex, long count)\n{\n'+RM%'CTCInventoryItem::GetInventoryCategory(itemDefIndex)'
R0='void NInventory::CTCInventoryBase::RemoveItemFromInventory(long itemDefIndex, long count)\n{\n'+RM%'itemDefIndex'
W0='void NInventory::CTCInventoryBase::UpdateItemStatsForThing(const CThing& thing)\n{\n'
base=dict(sweep.B)
n=1200
for b in('f1','f2'):
  for nm,x in(('neighbour',R),('neighbour0',R0)):
    for pos in('before','behind','both'):
      n+=1
      if pos=='both': bb=base[b]; 
      t=base[b]
      sweep.B['z']=t
      p0=sweep.pre
      if pos in('before','both'): sweep.pre=p0+'#ifdef _MSC_VER\n#pragma optimize("s", on)\n#endif\n'+(x)
      if pos=='behind': sweep.B['z']=t+'}\n'+x[:-2]
      print(b,nm,pos,one((),'z','/O2 /Oy',str(n)),flush=True); sweep.pre=p0
