exec(open('b4.py').read().split("W('00771230'")[0])
W('00b288c0','CEngineComponentParams::CEngineComponentParams() -- constructs the interpolation info; the other members stay as they are','??0CEngineComponentParams@@QAE@XZ',15,'CENGINECOMPONENTPARAMS_INTERPOLATIONINFO CENGINECOMPONENTPARAMS_CTOR','engine/CEngineComponentRenderParams.h','CEngineComponentParams::CEngineComponentParams()\n{\n}','The one class of Ego_r.pdb with a CEngineInterpolationInfo at +0x04 (constructor 0x0042FA30).')
W('00a5b260','CCachedFile::Open(filename, access, flags) -- opens an existing file through a copy of a CDiskFileWin32 behind the cache; else an exception',L('00a5b260'),0,'CCHARSTRING CCHARSTRING_CONCAT_STRING CWIDESTRING CDISKFILEWIN32 CAFILE CWAVELOADER_PASS22_EXCEPTIONS CCOUNTEDPOINTER_RESET_DECL_ONLY CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY','fable_string.h engine/CDiskFileWin32.h engine/CBBBFileException.h engine/CCachedFile.h','''inline CBBBFileException::CBBBFileException(CCharString message, EFileExceptionType type)
    : CExceptionBase(static_cast<const char*>(message)), Type(type)
{
}

void CCachedFile::Open(const CWideString& filename, FileAccessType access, unsigned long flags)
{
    CWideString path = CAFile::ConvertPathToFullPath(filename);
    if (CAFile::PathExists(path)) {
        CDiskFileWin32 file(filename, access, flags);
        BufferValid = false;
        Pathname = filename;
        Position = 0;
        Opened = true;
        PDiskFile.Reset(file.Clone());
        return;
    }
    CCharString message = CCharString("File does not exist: ", -1) + path.ToCharString();
    throw CBBBFileException(message, CBBBFileException::BAD_PATH);
}''','Callees: ConvertPathToFullPath 0x00999110, PathExists 0x00999230, the constructor of CDiskFileWin32 0x0099AD80, its Clone 0x0099AE00,\nCCountedPointer<CAFile>::Reset 0x0050F550, CWideString::ToCharString 0x0099B2C0. The destructor of the local file is expanded here.')
W('0047d6f2','CTCInGameMenu::IsSaveMenuReceivingInput() const -- whether a child "COMPONENT_SAVE" of a component goes to state 3',L('0047d6f2'),153,'CCHARSTRING CWIDESTRING CTCBASE DEF_CLASS_BASE CENGINEPERSISTENTPRIMITIVEBASE STLP_VECTOR STLP_MAP STLP_LIST_CLEAR_OUTOFLINE STLP_LIST_BASE_VISIBLE_NOINLINE CTCINGAMEMENU CTCINGAMEMENU_LIFETIME CTCINGAMEMENU_RECEIVINGINPUT','fable_string.h engine/ETCInterfaceType.h stlport/fable_containers.h engine/NUISystem_CComponent.h engine/CTCInGameMenu.h','''bool CTCInGameMenu::IsSaveMenuReceivingInput() const
{
    for (unsigned long i = 0; i < Components.size(); ++i) {
        std::list<NUISystem::CComponent*> found;
        Components[i]->FindAllChildren(CCharString("COMPONENT_SAVE", -1), found);
        for (std::list<NUISystem::CComponent*>::iterator it = found.begin(); it != found.end(); ++it) {
            NUISystem::CComponent* child = *it;
            if (child && child->GetTargetStateIndex() == 3)
                return true;
        }
    }
    return false;
}''','Callees: the constructor 0x0042ABAF and the destructor 0x0042ABCA of the list base, FindAllChildren (slot 5), GetTargetStateIndex (slot 87).',opt=FY)
W('006edc50','CCombatManager::RegisterCombatant(attacker, attacked, flag) -- starts a fight: builds a trace line, whose output is compiled out, then registers both sides and updates the attackers of the attacked',L('006edc50'),328,'CTHING CTHING_STATEACCESS CCHARSTRING CDEFSTRINGTABLE CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CWORLD CWORLD_GETFRAMEASSTRING STLP_TREE_MFIND_NOINLINE STLP_TREE_CONSTFIND CCOMBATMANAGER_REGISTERATTACKEDCOMBATANT CCOMBATMANAGER_REGISTERCOMBATANT','fable_string.h stlport/fable_map.h engine/CDefString.h engine/CThing.h engine/CThingCreatureBase.h engine/CWorld.h engine/CCombatManager.h','''CCharString FABLE_FASTCALL operator+(const CCharString& left, const char* right);          // 0x0099F600
CCharString FABLE_FASTCALL operator+(const CCharString& left, const CCharString& right);   // 0x0099F570

inline void CombatTrace(const CCharString&) { }            // the trace output, compiled out

inline CCharString GetDefNameString(const CThing& thing)
{
    CCharString name = thing.GetDefName().GetString();
    return name;
}

void CCombatManager::RegisterCombatant(CThingCreatureBase& attacker, CThingCreatureBase& attacked, bool flag)
{
    CCharString attacker_name = GetDefNameString(attacker);
    CCharString attacked_name = GetDefNameString(attacked);
    CombatTrace(attacker_name + " attacking " + attacked_name + " on frame " + CWorld::GetFrameAsString());
    RegisterAttackedCombatant(attacker, attacked);
    RegisterAttackingCombatant(attacker, attacked, flag);
    UpdateAttackingCombatantsList(Combatants.find(attacked.GetUniqueID())->second, true);           // GetCombatantInfo 0x006E9390, expanded in Fable.exe
}''','Callees: CThing::GetDefName 0x004C7CC0, CDefStringTable::GetString 0x009D49B0, CWorld::GetFrameAsString 0x0049D880, RegisterAttackedCombatant\n0x006ED270, RegisterAttackingCombatant 0x006EDA80, UpdateAttackingCombatantsList 0x006ED030.')
