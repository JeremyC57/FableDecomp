import os
exec(open(os.environ['L']+'/gsd/w1.py').read().split("put('00774100'")[0])
put('006d7960',D('CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR','CDEFCLASSBASE_GETSUBDEF_CHEROTITLEDEF_SIZE_BODY','CHEROTITLEDEF_TYPENAME','CHEROTITLEDEF','CHEROTITLEDEF_MEMBERS')+B.replace('#define FABLE_RETAIL_CSHOPDEF_STATGETTYPENAME_INLINE\n','').replace('#define FABLE_RETAIL_CTCSHOP\n','')+D('CTHING_GETTC_EXPANDED','CWIDESTRING','STLP_MAP','CMAINGAMECOMPONENT','CMAINGAMECOMPONENT_TEXTBANK','CTCHEROSTATS','CTCHERO_TITLEGUITEXT','CHEROEXPERIENCEDEF_LEVELTITLES','CTCHEROSTATS_SERIALISE','CTCHEROSTATS_FOLLOWER_LIMIT','CTCHEROEXPERIENCE','CTCHEROEXPERIENCE_TOTALSTAT','CTCHEROEXPERIENCE_GETFULLHEROTITLE')+I('stlport/fable_containers.h','engine/CThing.h','engine/CThingBaseDef.h','engine/CHeroTitleDef.h','engine/CGameDefinitionManager.h','engine/CMainGameComponent.h','engine/NGameText_CDataBank.h','engine/CTCHero.h','engine/CTCHeroStats.h','engine/CHeroExperienceDef.h','engine/CTCHeroExperience.h','engine/CDefClassBase_GetSubDef.h')+'''
CWideString CTCHeroExperience::GetFullHeroTitle() const
{
    const CTCHero* hero;
    ParentThing->PeekTC(TCI_HERO, &hero);
    CWideString title = hero->GetTitleGuiText();
    const CTCHeroStats* hero_stats;
    ParentThing->PeekTC(TCI_HERO_STATS, &hero_stats);
    for (long i = PDef->HeroLevelTitles.size() - 1; i >= 0; --i) {
        CDefPointer<const CDefClassBase> def = GetDefinitionManager().GetPDefFromGlobalIndex(PDef->HeroLevelTitles[i]);
        CDefPointer<const CHeroTitleDef> title_def;
        def->GetSubDef(&title_def);
        if (!title_def.IsNull() && title_def->IsAutomatic && hero_stats->GetRenownLevel() >= title_def->RequiredRenownLevel
            && GetTotalStatLevel(HERO_STAT_STRENGTH) >= title_def->RequiredStrengthExpLevel
            && GetTotalStatLevel(HERO_STAT_SKILL) >= title_def->RequiredSkillExpLevel
            && GetTotalStatLevel(HERO_STAT_WILL) >= title_def->RequiredWillExpLevel) {
            CIVCountedPointer<const NGameText::CTextEntry> text = CMainGameComponent::Get()->GetTextBank().GetPTextEntry(title_def->HeroTitleGuiTag, true);
            if (!text.IsNull()) {
                if (title != (const unsigned short*)L"")
                    title += (const unsigned short*)L" - ";
                title += text->GetText();
                break;
            }
        }
    }
    return title;
}
''')
