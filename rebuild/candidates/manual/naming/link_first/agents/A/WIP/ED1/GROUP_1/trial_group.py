"""group.py ROOT : CTCCreatureGroup / CTCCreatureGroupTag member functions with the parameter type of Ego_r.pdb and FableWin.pdb (const CThingAICreature*), five rows"""
import sys,re,subprocess
root=sys.argv[1]
for a in '00812e20 00812eb0 00813100 00813860 008138a0'.split():
    f=subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]; t=open(root+'/'+f,encoding='utf-8',newline='').read().replace('\r\n','\n')
    t,n=re.subn(r'((?:Remove|Deactivate|Activate)Member\()(?:const )?CThing\* ?member',r'\1const CThingAICreature* member',t)
    if a in('00813860','008138a0'):   # the tag functions are virtual overrides of slots 29 / 30
        t=t.replace('    bool RemoveMember(','    virtual bool RemoveMember(').replace('    bool DeactivateMember(','    virtual bool DeactivateMember(')
    i=re.search(r'^class CThing[^;]*?\{.*?^\};\n',t,re.M|re.S); assert i,a
    t=t[:i.end()]+'class CThingAICreature : public CThing { };        // the parameter type in both PDBs; no member of its own used here\n'+t[i.end():]
    open(root+'/'+f,'w',encoding='utf-8',newline='').write(t); print(a,n)
