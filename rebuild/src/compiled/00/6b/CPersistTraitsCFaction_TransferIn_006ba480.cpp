// Leaf: ?TransferIn@?$CPersistTraits@VCFaction@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAVCFaction@@@Z
#define FABLE_RETAIL_CFACTION_PERSIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_CCHARSTRING_TRANSFERIN_DECL
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#include "engine/CFaction.h"
#include "engine/CStringParser.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"

template<>
void CPersistTraits<CFaction>::TransferIn(CPersistContext& context, CStringParser& parser, CFaction& value)
{
    if (!parser.SkipPastString("Name"))
        return;
    CPersistTraits<CCharString> stringTraits;
    stringTraits.TransferIn(context, parser, value.Name);
    {
        if (!parser.SkipPastString("NumberOfAllies"))
            return;
        long numberOfAllies;
        CPersistTraitsSLONG::TransferIn(context, parser, numberOfAllies);
        for (long i = 0; i < numberOfAllies; ++i) {
            if (!parser.SkipPastString("Ally"))
                return;
            CCharString ally;
            stringTraits.TransferIn(context, parser, ally);
            value.AlliedFactions.insert(ally);
        }
    }
    {
        if (!parser.SkipPastString("NumberOfEnemies"))
            return;
        long numberOfEnemies;
        CPersistTraitsSLONG::TransferIn(context, parser, numberOfEnemies);
        for (long i = 0; i < numberOfEnemies; ++i) {
            if (!parser.SkipPastString("Enemy"))
                return;
            CCharString enemy;
            stringTraits.TransferIn(context, parser, enemy);
            value.EnemyFactions.insert(enemy);
        }
    }
    if (!parser.SkipPastString("EndFaction"))
        return;
}