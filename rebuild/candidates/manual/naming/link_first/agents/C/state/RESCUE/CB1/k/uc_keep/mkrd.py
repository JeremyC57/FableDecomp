import os,re
L=os.environ['L']; N={'0040dce0':'IS_THING_ALIVE<CThing*>','004118c0':'CThing::HasTC','00428928':'CCountedPointer<CComponent>: copy constructor','00428b10':'CCountedPointer<CComponent>::DeleteData','0042925c':'CCountedPointer<CText>::ReleaseData','00429460':'CCountedPointer<CText>::ShareData','00429c15':'CCountedPointer<CComponent>: constructor from a component','00429c53':'CCountedPointer<CComponent>: destructor','0042a008':'list<CComponent*>::_M_create_node','0042a18f':'_List_base<CComponent*>::clear','0042a2ca':'CCountedPointer<CText>::SetStaticCast<CComponent>','0042aa96':'pair<const unsigned long,CUIState>: constructor','0042ab8a':'list<CComponent*>::insert','0042abaf':'_List_base<CComponent*>: constructor','0042abca':'_List_base<CComponent*>: destructor','0042b312':'CDefinitionManager::GetDef<CUIMiscThingsDef>','0042b4c3':'list<CComponent*>::_M_insert_dispatch','0042b945':'list<CComponent*>::insert of a range','0042bed4':'CDeletion: constructor','0042bf06':'list<CComponent*>: copy constructor','0042cd84':'CDeletion: copy constructor','0042d4d3':'map<unsigned long,CUIState>::insert','0042d5b1':'map<unsigned long,CUIState>::operator[]','004da2ac':'tree of map<long,long>: _M_erase','004db91f':'tree of map<long,long>: clear','004db948':'tree base of map<long,long>: constructor','004dd287':'tree of map<long,long>: constructor','004dd2b1':'tree of map<long,long>: destructor','004df86c':'map<long,long>: constructor','004df885':'map<long,long>: destructor','00592f92':'tree of map<long,long>: _M_find<long>','0059400c':'vector<pair<long,long> >::_M_insert_overflow','005947b6':'vector<pair<long,long> >::push_back','00626e40':'ConstructItemCategoryList'}
H={};row=None;u=v=0
for l in open(L+'/pm/oc_uc.out'):
    m=re.match(r'(\w{8}) \d+ at HEAD',l)
    if m: row=m[1]; continue
    m=re.match(r"\s+(\S+) \| \[\('(\w{8})'.*?\] (used|unused) \| now: (.*)",l)
    if m: H.setdefault(m[2],[[],[]])[m[3]=='unused'].append(row); u+=m[3]=='used'; v+=m[3]=='unused'
al=open(L+'/v12/uc/all.lst').read().split()
X=lambda r: '-' if not r else ('all rows but '+' '.join('0x'+a.upper() for a in al if a not in r) if len(r)>12 else ' '.join('0x'+a.upper() for a in r))
T='| home | function | rows, copy used | rows, copy not used |\n|---|---|---|---|\n'+''.join('| 0x%s | %s | %s | %s |\n'%(h.upper(),N[h],X(a),X(b)) for h,(a,b) in sorted(H.items()))
print(u,v,len(H))
t=open(L+'/k/uc_keep/rd_uc.src').read().replace('%TAB%',T.rstrip()).replace('%U%',str(u)).replace('%V%',str(v)).replace('%N%',str(u+v)).replace('%H%',str(len(H)))
open(L+'/pm/rd_uc.txt','w').write(t)
