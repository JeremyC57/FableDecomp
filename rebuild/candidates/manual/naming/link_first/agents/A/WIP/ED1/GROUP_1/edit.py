"""edit.py ROOT : six CTCCreatureGroup / CTCCreatureGroupTag rows over the shared headers (real std::map member, const CThingAICreature* parameters as in Ego_r.pdb and FableWin.pdb)"""
import sys,re,subprocess
root=sys.argv[1]; D='#define FABLE_RETAIL_'
SW='''BASE_OBJECT CCLASS DEF_CLASS_BASE CCHARSTRING CTCBASE CTCBOASTINGCROWDCONTROL CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGAICREATURE CWORLD CINTELLIGENTPOINTER STLP_MAP STLP_TREE_CLEAR_OUTOFLINE STLP_TREE_MERASE_DECL_ONLY STLP_TREE_FIND_MEMBER_TEMPLATE STLP_TREE_ERASE'''.split()
INC=['engine/CWorld.h','engine/CThingAICreature.h','engine/CGroupMemberData.h','engine/CTCCreatureGroup.h']
M='std::map<unsigned __int64, CGroupMemberData>'
B={'00813100':('','''bool CTCCreatureGroup::RemoveMember(const CThingAICreature* member)
{
    if (!member)
        return false;
    unsigned __int64 uid = member->GetUniqueID();
    if (Members.find(uid) != Members.end()) {
        Members.erase(uid);
        --MemberCount;
        if (ShutdownOnEmpty && Members.size() == 0)
            ParentThing->Kill(false);
    }
    return true;
}
'''),'00812e20':('','''bool CTCCreatureGroup::DeactivateMember(const CThingAICreature* member)
{
    if (!member)
        return false;
    if (member->IsDead()) {
        RemoveMember(member);
        return true;
    }
    '''+M+'''::iterator it = Members.find(member->GetUniqueID());
    if (it != Members.end()) {
        if (it->second.IsActive) {
            it->second.DeactivatedFrame = PeekWorld().GetFrame();
            if (it->second.IsActive)
                --ActiveMemberCount;
        }
        it->second.IsActive = false;
        return true;
    }
    return false;
}
'''),'00812eb0':('','''bool CTCCreatureGroup::ActivateMember(const CThingAICreature* member)
{
    if (member && !member->IsDead()) {
        '''+M+'''::iterator it = Members.find(member->GetUniqueID());
        if (it != Members.end()) {
            it->second.DeactivatedFrame = 0;
            if (!it->second.IsActive)
                ++ActiveMemberCount;
            it->second.IsActive = true;
            return true;
        }
    }
    return false;
}
'''),'00812f70':('','''bool CTCCreatureGroup::IsActiveMember(const CThingAICreature* member) const
{
    if (member != 0 && !member->IsDead()) {
        '''+M+'''::const_iterator it = Members.find(member->GetUniqueID());
        if (it != Members.end())
            return it->second.IsActive;
    }
    return false;
}
'''),'00813860':('T','''bool CTCCreatureGroupTag::RemoveMember(const CThingAICreature* member)
{
    if (CTCCreatureGroup::RemoveMember(member)) {
        if (TaggerUID == member->GetUniqueID())
            FindNewTagger();
        return true;
    }
    return false;
}
'''),'008138a0':('T','''bool CTCCreatureGroupTag::DeactivateMember(const CThingAICreature* member)
{
    if (CTCCreatureGroup::DeactivateMember(member)) {
        if (TaggerUID == member->GetUniqueID())
            FindNewTagger();
        return true;
    }
    return false;
}
''')}
R=[]
for a,(tag,body) in B.items():
    f=subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]; t=open(root+'/'+f,encoding='utf-8',newline='').read().replace('\r\n','\n')
    head=''.join(l+'\n' for l in t[:re.search(r'^#(?!pragma optimize)',t,re.M).start() if re.search(r'^#',t,re.M) else t.index('\nclass ')+1].split('\n') if l.strip())
    sw=SW+(['KID_EVADE_PASS23'] if tag else []); inc=INC+(['engine/CTCCreatureGroupTag.h'] if tag else [])
    open(root+'/'+f,'w',encoding='utf-8',newline='').write(head+''.join(D+x+'\n' for x in sw)+''.join('#include "%s"\n'%x for x in inc)+'\n'+body); R.append(a)
open(__file__.replace('edit.py','rows.txt'),'w').write('\n'.join(sorted(R))+'\n'); print(len(R),'rows')
