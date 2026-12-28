import sys; sys.path.insert(0,'$S/lanes/CD2/lt/w'); import sweep; exec(open(sweep.W+'nb3.py').read().split("for b in('f1'")[0])
A0=pre; NC=pre.replace('#define FABLE_RETAIL_STLP_FIND_IF_CALLED_PASS23\n','')
d=lambda p,*s:''.join('#define %s\n'%x for x in s)+p
FI='std::find_if(%s.begin(),%s.end(),CIsInventoryCategory(item->GetInventoryCategory()))'; U='->UpdateItemStatsForThing(thing);'
IT='const CTCInventoryItem* item=0;\n'; PK='thing.PeekTC(&item);\n'; ARM='FABLE_RETAIL_ASSERT_ARM(%s)\n'
f=FI%('Categories','Categories'); K='const std::vector<CCategory>& c=Categories; '
T={'base':IT+PK+f+U,
'const_ref_castres':IT+PK+K+'const_cast<CCategory*>('+FI%('c','c')+')'+U,
'const_ref_castarg':IT+PK+K+'std::find_if(const_cast<CCategory*>(c.begin()),const_cast<CCategory*>(c.end()),CIsInventoryCategory(item->GetInventoryCategory()))'+U,
'arm_it':IT+PK+'std::vector<CCategory>::iterator it='+f+';\n'+ARM%'it!=Categories.end()'+'it'+U,
'arm_both':IT+'bool ok=thing.PeekTC(&item);\n'+ARM%'ok'+'std::vector<CCategory>::iterator it='+f+';\n'+ARM%'it!=Categories.end()'+'it'+U,
'arm_item':IT+PK+ARM%'item!=0'+f+U,
'arm_both2':IT+PK+ARM%'item!=0'+'std::vector<CCategory>::iterator it='+f+';\n'+ARM%'it!=Categories.end()'+'it'+U,
'arm_ctp':IT+'if(!thing.PeekTC(&item)) FABLE_RETAIL_ASSERT_ARM(false)\n'+'std::vector<CCategory>::iterator it='+f+';\n'+ARM%'it!=Categories.end()'+'it'+U,
}
H={'called':A0,'body':NC,'guard':d(NC,'FABLE_RETAIL_STLP_FIND_IF_GUARD_BODY_PASS23'),'ra':d(NC,'FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS'),'rabody':d(NC,'FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS','FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY')}
for h,p in H.items():
  for t,b in T.items():
    if h!='called' and t not in('base','arm_both2','const_ref_castarg'): continue
    print(h,t,run('#define FABLE_RETAIL_ASSERT_DEAD_ARM\n#include "fable_assert.h"\n'+p+PR+W0+b+'\n}\n','/O2 /Oy',h+t).replace('\n',' '),flush=True)
