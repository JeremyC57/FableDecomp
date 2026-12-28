import os,sys,itertools,subprocess,re
L='$S/lanes/CD2/'; W=L+'lt/w/'; pre=open(W+'pre_a.txt').read()
H=sorted(set(re.findall(r'FABLE_RETAIL_CTHING_[A-Z0-9_]*(?:GETTC|PEEKTC|QUERY|HASTC|CHAIN|FIND)[A-Z0-9_]*|FABLE_RETAIL_(?:TRADE_COMPONENT|MELEE_TRAP_SEARCH)[A-Z0-9_]*',open(L+'tree/rebuild/include/engine/CThing.h').read())))
B={'f1':'''    const CTCInventoryItem* item = 0;
    thing.PeekTC(&item);
    std::vector<CCategory>::iterator category = std::find_if(Categories.begin(), Categories.end(), CIsInventoryCategory(item->GetInventoryCategory()));
    category->UpdateItemStatsForThing(thing);
''','f2':'''    const CTCInventoryItem* item = 0;
    thing.PeekTC(&item);
    std::find_if(Categories.begin(), Categories.end(), CIsInventoryCategory(item->GetInventoryCategory()))->UpdateItemStatsForThing(thing);
''','f3':'''    const CTCInventoryItem* item = 0;
    thing.PeekTC(TCI_INVENTORY_ITEM, &item);
    std::find_if(Categories.begin(), Categories.end(), CIsInventoryCategory(item->GetInventoryCategory()))->UpdateItemStatsForThing(thing);
'''}
def one(sw,b,fl,tag):
    p=pre.replace('#define FABLE_RETAIL_CTHING_GETTC_EXPANDED\n','') if '-x' in sw else pre
    t=''.join(f'#define {s}\n' for s in sw if s!='-x')+p+'#ifdef _MSC_VER\n#pragma optimize("s", on)\n#endif\nvoid NInventory::CTCInventoryBase::UpdateItemStatsForThing(const CThing& thing)\n{\n'+B[b]+'}\n'
    f=W+'s_%s.cpp'%tag; open(f,'w').write(t); o=L+'lt/tr/s_%s.obj'%tag
    r=subprocess.run(['bash',L+'lt/cc.sh',f,o]+fl.split(),capture_output=True,text=True); 
    if not os.path.exists(o): return 'ERR '+(r.stdout.split('error')[1][:70] if 'error' in r.stdout else '')
    q=subprocess.run(['python3',W+'cmp.py',o],capture_output=True,text=True).stdout.split('\n')[0]; os.remove(o); os.remove(f); return ' '.join(q.split()[1:3])
if __name__=='__main__':
    n=0
    for sw in [()]+[(h,) for h in H]+[('-x',)]+[('-x',h) for h in H]:
        for b in ('f1','f2') if sw==() else ('f2',):
            n+=1; print(sw,b,one(sw,b,'/O2 /Oy',str(n)),flush=True)
    for b in B:
        for fl in('/O2 /Oy /Ob1','/O1 /Oy','/O2 /Oy /d2inlS20'): n+=1; print(b,fl,one((),b,fl,str(n)),flush=True)
