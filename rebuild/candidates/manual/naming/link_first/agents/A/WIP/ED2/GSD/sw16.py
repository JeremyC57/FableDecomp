import os; exec(open(os.environ['L']+'/gsd/sweep.py').read())
M='+CTHING_HASTC_MATERIALISED'; Z='+CDEFCLASSBASE_GETSUBDEF_CHEROTITLEDEF_SIZE_BODY'
P='        item.PeekTC(&ptc_item);\n'
sweep('005bf654',[['',M],['',('Categories.begin(), Categories.end()','((CCategory**)this)[8], ((CCategory**)this)[9]')],
['',(P,'''        const CThing* t = &item;
        if (((const std::bitset<274>*)((char*)t + 0x20))->test(0x1a)) {
            ETCInterfaceType type = (ETCInterfaceType)0x1a;
            typedef CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<ETCInterfaceType,CTCBase*> > MM;
            const MM* map = (const MM*)((char*)t + 0x44);
            MM::const_iterator it = map->LowerBound(type);
            ptc_item = (const CTCInventoryItem*)((it == map->end() || 0x1a < it->first) ? map->end() : it)->second;
        }
''')],['',('GetParentThing().GetTC(&ptc_hero)','(ptc_hero = (CTCHero*)ParentThing) != 0')],['',('            OnItemAdded(item.GetDefGlobalIndex(), add_quick_access, silent);\n','')]],top=12)
