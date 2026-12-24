import os; exec(open(os.environ['L']+'/gsd/base.py').read())
Q=D('CCHARSTRING','DEF_CLASS_BASE','CCLASS','BASE_OBJECT','CDEFSTRINGTABLE','CRESOURCELIST','CRESOURCE','CDEFINITIONMANAGER','CDEFPOINTER_SETDYNAMICCAST_REREAD','CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY','CLOTHING_DEFS','CINVENTORYITEMDEF_STATGETTYPENAME','CINVENTORYITEMDEF_TYPENAME_INLINE','CDEFPOINTER_CINVENTORYITEMDEF_RELEASE_SIZE_BODY','CDEFCLASSBASE_GETSUBDEF_CINVENTORYITEMDEF_SIZE_BODY')
put('0071ce80',Q+D('STLP_LIST','STLP_VECTOR','STLP_SET','STLP_MAP','STLP_PASS22_FLARE_ABI','CTCBASE','CTHING','CTATTOODEF','CTCAPPEARANCEMORPHBASE','HERO_MORPH_SERIALISE_PASS29','CTCHEROMORPH_TATTOONAMES','NGAMETEXT_GETPTEXTENTRY','CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR','CMAINGAMECOMPONENT','CMAINGAMECOMPONENT_TEXTBANK')+I('fable_string.h','stlport/fable_containers.h','stlport/fable_map.h','engine/CSubDefClassBase.h','engine/CDefPointer.h','engine/CThing.h','engine/CThingBaseDef.h','engine/CInventoryItemDef.h','engine/CDefClassBase_GetSubDef.h','engine/NGameText_CDataBank.h','engine/CMainGameComponent.h','engine/CTCHeroMorph.h')+'''
void CTCHeroMorph::GetTattooNames(std::vector<CWideString>& names)
{
    for (unsigned long i = 0; i < Tattoos.size(); ++i) {
        CDefPointer<const CInventoryItemDef> item;
        Tattoos[i]->GetSubDef(&item);
        CIVCountedPointer<const NGameText::CTextEntry> entry =
            CMainGameComponent::Get()->GetTextBank().GetPTextEntry(item->ItemDescription, true);
        if (!entry.IsNull()) {
            CWideString text = entry->GetText();
            names.push_back(text);
        }
    }
}
''')
