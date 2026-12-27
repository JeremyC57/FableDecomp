"""E4_INVSTAT_1: CTCInventoryItem::MostRecentThingDef (0x013B8C14) and MostRecentInventoryItemDef (0x013B8C18), private statics (Ego_r.pdb, FableWin.pdb)"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
H='rebuild/include/engine/CTCInventoryItem.h'
import subprocess
open(H,'wb').write(subprocess.run(['git','show',os.environ.get('BASE','HEAD')+':'+H],capture_output=True,check=True).stdout)
t,n=rd(H)
def one(t,a,b): assert t.count(a)==1,(a,t.count(a)); return t.replace(a,b)
t=one(t,'    static CDefPointer<const CInventoryItemDef> MostRecentInventoryItemDef;\n#endif\n','#endif\n    static CDefPointer<const CInventoryItemDef> MostRecentInventoryItemDef;         // 0x013B8C18\n')
t=one(t,'public:\n    static CDefPointer<const CInventoryItemDef> s_CachedItemDef;                    // 0x013B8C18\n#endif\n','public:\n#endif\n')
t=one(t,"its CInventoryItemDef for defIndex); the cached CInventoryItemDef pointer at 0x013B8C18 has no PDB data symbol: descriptive name,\n    // the public spelling the landed rows bind (?s_CachedItemDef@CTCInventoryItem@@2V?$CDefPointer@$$CBVCInventoryItemDef@@@@A).\n","its CInventoryItemDef for defIndex) and ?MostRecentInventoryItemDef@CTCInventoryItem@@0V?$CDefPointer@$$CBVCInventoryItemDef@@@@A (private).\n")
wr(H,t,n)
R=[r for r in open(os.environ['KEEP']+'/INVSTAT_1/rows.txt').read().split() if r[:2]=='00']
fresh(*R)
for a in R:
    t,n=rd(path(a)); t=t.replace('s_CachedItemDef','MostRecentInventoryItemDef').replace('s_CachedThingDef','MostRecentThingDef')
    t=re.sub(r'^    static CDefPointer<const CInventoryItemDef> MostRecentInventoryItemDef; .*$',lambda m:'private:\n    static CDefPointer<const CInventoryItemDef> MostRecentInventoryItemDef;   // 0x013B8C18',t,flags=re.M); t=t.replace('// 0x013B8C18\nprivate:\n','// 0x013B8C18\n'); wr(path(a),t,n)
for a,b in (('01229030','ThingDef'),('01229060','ItemDef')):
    fresh(a); t,n=rd(path(a)); m={'ThingDef':'MostRecentThingDef','ItemDef':'MostRecentInventoryItemDef'}[b]
    t=t.replace('{public:static CDefPointer<const','{static CDefPointer<const').replace('s_Cached'+b,m); wr(path(a),t,n)
sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']+'/STATICS_1')
src=open(os.environ['KEEP']+'/STATICS_1/s1.py').read(); i=src.index('A=[('); j=src.index('for i,d,n,ad,o in A:')
exec(src[:i]+"A=[('0121ae20','01229030','CTCInventoryItem::MostRecentThingDef','0x013B8C14','tc_inventory_item.obj'),('0121ae30','01229060','CTCInventoryItem::MostRecentInventoryItemDef','0x013B8C18','tc_inventory_item.obj')]\n"+src[j:])

t,n=rd(path('0121ae30')); assert t.count('#include')==1
wr(path('0121ae30'),t.replace('#include','// Pick-any: ??1?$CDefPointer@$$CBVCInventoryItemDef@@@@QAE@XZ -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the copy of the included row 0x01229060 (EXTRA_RULES 2026-12-18 pick-any debt)\n#include'),n)
for a in ('0121ae20','0121ae30'): t,n=rd(path(a)); assert 'E4_STATICS_1' in t; wr(path(a),t.replace('E4_STATICS_1','E4_INVSTAT_1'),n)
