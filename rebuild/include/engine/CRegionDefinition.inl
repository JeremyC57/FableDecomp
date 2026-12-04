static FABLE_FORCEINLINE void AssignRegionDefinition(CCharString& currentName, CDefPointer<const CRegionDef>& definition, const CCharString& name)
{
    currentName = name;
    long index = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(currentName);
    if (index > 0)
        CGameDefinitionManager::Get().GetDef(index, &definition);
}
