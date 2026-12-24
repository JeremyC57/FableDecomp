import os,re
V=os.environ['L']+'/view/draft/'
def r(a,*p):
    s=open(V+a+'.cpp').read()
    for o,n in p:
        if n and n in s: continue
        assert s.count(o)==1,(a,o[:60],s.count(o)); s=s.replace(o,n)
    open(V+a+'.cpp','w').write(s)
def cut(a,b,e,n):
    s=open(V+a+'.cpp').read()
    if n in s: return
    i=s.index(b); j=s.index(e,i)+len(e); open(V+a+'.cpp','w').write(s[:i]+n+s[j:])
SH='// ED2 2026-12-23: on the shared headers (was: local stand-in classes and stand-in template bodies).\n'
cut('005d94b0','// Shape: the two out-pointer locals','then add-ref).\n','// Shape: the two out-pointer locals share the one `push ecx` frame word: the shared GetDef / GetSubDef bodies are visible and stay out of\n//   line, so VC keeps the thing def in edi once read and reuses the word for the sub-def. The cache stores are the CDefPointer assignment\n//   (null-safe release, then add-ref) with the pointee releasing itself (RELEASE_SELFDELETING_POINTEE).\n'+SH)
r('00646dbd',('(catalog labels propagated; same-TU out-only stand-ins),','(both the shared template bodies, out of line),'))
s=open(V+'006bffd0.cpp').read(); cut('006bffd0','// Shape (stand-ins):','with one load.\n','// GetSubDef<CStockItemDef> is the shared template\'s size body and the const LowerBound the shared speed body: both visible, both out of line.\n'+SH)
r('0071ce80',('template is instantiated in this TU: see the stand-in below), NGameText::CDataBank::GetPGroupEntry(ulong,','shared template\'s size body), NGameText::CDataBank::GetPTextEntry(ulong,'),('NGameText::CGroupEntry::GetText()','NGameText::CTextEntry::GetText()'),('// ItemDescription +0x34.\n','// ItemDescription +0x34.\n'+SH))
r('007744a0',('with GetDef/GetSubDef stand-ins (landed GetName idiom), the shop def','(GetDef / GetSubDef are the shared template bodies, out of line), the shop def'),('`max` (`a < b ? b : a` over references).\n','`max` (`a < b ? b : a` over references).\n'+SH+'// engine/CTCShop.h stands first: with stlport/fable_containers.h first VC7.1 exchanges two register moves after the stock loop.\n'))
r('005bf654',('CTCInventoryItem::GetCategoryIdentifier() const 0x005D91F0','CTCInventoryItem::GetInventoryCategory() const 0x005D91F0'),('// word +0x8C.\n','// word +0x8C.\n// ED2 2026-12-23: CThing, the def classes, CTCHero and CTCInventoryItem are the shared headers now. The view of CTCInventoryBase and CCategory below\n//   stays local, as before: on engine/NInventory_CTCInventoryBase.h the calls Categories.begin() / end() give `this` another register.\n'))
r('005bd82e',('the counted defs as the landed CItem::GetMaximumNumberOfItems\n// 0x005BD931 (vptr, IVRefCount +4).','the defs, the manager\n//   and CMainGameComponent are the shared headers.'))
r('005af64e',("the landed GetSubDef<T> rows, the landed\n","the shared GetSubDef<T> body, the landed\n"))
r('00773e10',('CTCShop::SetStockState(long) @ 0x00773C00','CTCShop::SetStockState(ESTOCK_STATE) @ 0x00773C00'))
