"""callers.py : six item rows (ITEM_TABLE_3 keeps the rest of them) take their table member from libpk/CItem.h, so that they call the constructors and the destructor under the names this kit gives them (worktree root, after edit.py)"""
import glob,re
M={'00c1f550':('CVtable_012b4fbc','CSingleRowTable'),'00c1f7e0':('CProfile','CSingleRowTable'),'00c1f8a0':('CMember_00c34b30','CEntryList'),'00c1fb00':('CMember_00c34b30','CEntryList'),'00c1f960':('CMember_00c34dd0','CRowTable'),'00c1fbe0':('CMember_00c34dd0','CRowTable')}
SELF={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv')}
for a,(o,n) in M.items():
    p=glob.glob('rebuild/src/compiled/00/c1/*_%s.cpp'%a)[0]; t=open(p).read()
    t,k=re.subn(r'struct %s \{\n(?:    .*\n)+?\};\n\n'%o,'',t); assert k==1,(a,k)
    t=re.sub(r'// Vendor naming wave.*\n','',t); t=re.sub(r'\b%s\b'%o,n,t)
    k=t.index('\n')+1; t=t[:k]+'// Leaf: %s\n// Flags: /EHsc\n'%SELF[a]+t[k:]   # the self at HEAD, unchanged
    i=t.index('\nstruct ')+1; t=t[:i]+'#define FABLE_RETAIL_CITEM_TABLES\n#define FABLE_RETAIL_CITEM_TABLE_CLASSES\n#define FABLE_RETAIL_CITEM_TABLES_ONLY\n#include "libpk/CItem.h"\n\n'+t[i:]
    open(p,'w').write(t)
print(len(M),'caller rows')
# these rows still model their item class themselves: for them libpk/CItem.h ends after the table classes
h='rebuild/include/libpk/CItem.h'; t=open(h).read(); a='\nstruct CItemDispatcher;\n\n#ifdef FABLE_RETAIL_CITEM_TABLES\nstruct CItem {'; assert t.count(a)==1
t=t.replace(a,'\n#ifndef FABLE_RETAIL_CITEM_TABLES_ONLY              // set by the item constructors and the destructor that still model their item class (kit NE3_ITEM_TABLE_2)'+a)
assert t.rstrip().endswith('#endif'); t=t.rstrip()+'\n#endif\n'; open(h,'w').write(t)
