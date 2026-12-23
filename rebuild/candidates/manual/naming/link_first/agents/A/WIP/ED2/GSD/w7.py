import os,glob
os.chdir(os.environ['W']); g=lambda a:glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
SH='// Shared headers (ED2 2026-12-23): '
G='GetSubDef<T> is the shared body of engine/CDefClassBase_GetSubDef.h, called out of line'
X={ # row: (lines out, line after which the text goes, text)
'0094bb20':([4,14,15,16,17],13,SH+'the def classes, CTCShopKeeper and the state-group base; GetSubDef<CShopDef> is the shared body, out of line.\n//   AIAction_SpeakAISpeechToTarget in the PDB spelling (Ego_r.pdb: protected, EAIActionReturn / EAIActionRepeat).\n//   Customer +0x18 (Ego_r.pdb), next hawk frame +0x14 (descriptive); the class has no engine header.\n'),
'008a1360':([3,4,7,8,9,10,11,12,13],6,'//   CDefClassBase::GetSubDef<CShopDef> 0x005130A0 / <CStockItemDef> 0x0059350C, __ftol2 0x00BFEA70, the defs\' slot 1.\n'+SH+G+'.\n//   Component 0x33 is TCI_OWNED_ENTITY (engine/ETCInterfaceType.h): CTCOwnedEntity::POwner +0x0D; CShopDef MaxPriceToDisplay +0xA4,\n//   MinTimeToSteal +0xA8, MaxTimeToSteal +0xAC; CStockItemDef DefaultPrice +0x28 (Ego_r.pdb members of the shared headers).\n// Shape: the owner def is a named copy, the item\'s def is fetched twice by value in one && condition (retail\'s flag word); the three\n//   floats are named locals in retail\'s load order.\n'),
'006d7960':([2,3,7],6,SH+G+'. Component 4 is TCI_HERO_STATS and\n//   +0x70 its RenownLevel; the tests read CHeroTitleDef IsAutomatic, RequiredRenownLevel and the three Required..ExpLevel, the list is\n//   CHeroExperienceDef::HeroLevelTitles +0x34 (Ego_r.pdb members).\n'),
'007eefe0':([12,13,14],11,SH+G+'; GetDef<CExpressionDef>\n// is the shared size-mode body (home 0x005F81BE).\n'),
'0074e860':([19],18,'//   clear, i.e. esi) for the final erase. CContainerRewardHeroDef is the shared header; CObjectFamilyDef a local model.\n'),
'0094d780':([24,25,26,27,28],23,'//   CTrapDef are the shared headers. GetSubDef<CTrapDef> 0x00788E53 is a size-mode copy in retail, the other two are speed-mode copies.\n'),
'00774100':([16,17,18],15,'//   structure; the loop inlines push_back and the tree increment. The vector members are the shared STLport bodies, out of line.\n'+SH+'CTCShop, CShopDef; '+G+'.\n'),
'00772250':([11,12,13],10,'// Shape: the three sub-defs are null-tested CDefPointer locals; the by-value def is the DecRef-then-GetRefCount temporary form.\n'+SH+G+'.\n'),
'00773950':([15,20,21,22,23,24],19,'// Shape: `GetPBaseDef()` returns a CDefPointer BY VALUE: the two conditionally built temporaries get construction flags in ebx (1, then 3)\n//        tested before their releases; the shop def is read once from its out slot and held in ebp.\n'+SH+G+'.\n'),
'005f4c8f':([79],0,''),
'005b0aac':([11],10,'// Shape: the landed BuyItem 0x005AF64E source (same TU; GetDef / GetSubDef<CHeroTitleDef> are the shared bodies, out of line); the gold\n'),
}
for a,(out,after,t) in X.items():
    l=open(g(a)).read().split('\n')
    if a=='005f4c8f':
        s='\n'.join(l); s=s.replace('''// Same-TU bodies of the def lookups the row calls (retail instantiates / emits them in this TU and calls them out of line:''','''// Shared bodies of the def lookups the row calls (retail instantiates / emits them in this TU and calls them out of line:'''); open(g(a),'w').write(s); continue
    r=[]
    for i,x in enumerate(l,1):
        if i in out: assert x.startswith('//'),(a,i,x)
        else: r.append(x)
        if i==after: r+=t.rstrip('\n').split('\n')
    open(g(a),'w').write('\n'.join(r))
