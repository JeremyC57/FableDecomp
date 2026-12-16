#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "stlport/fable_map.h"
enum EHeroTrainableStatType { EHeroTrainableStatType_Force32 = 0x7fffffff };
struct SExpSpendUndo {                               // Ego_r.pdb: four list<long> + nine longs (retail lists 12 bytes)
public:
    unsigned char Lists[0x30];                      // Generals, Strengths, Skills, Wills (+0x00..+0x24)
    long Levels;                                    // +0x30
    long General, Strength, Skill, Will;            // +0x34..+0x40
    long aGeneral, aStrength, aSkill, aWill;        // +0x44..+0x50
    ~SExpSpendUndo();                               // 0x005797FA
};
typedef std::pair<const EHeroTrainableStatType, SExpSpendUndo> V;
typedef std::_Rb_tree<EHeroTrainableStatType, V, std::_Select1st<V>, std::less<EHeroTrainableStatType>, std::allocator<V> > CPortTree;
template void CPortTree::erase(CPortTree::iterator);
