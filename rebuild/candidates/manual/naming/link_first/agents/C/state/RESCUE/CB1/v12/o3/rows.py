ctor('004db3db','CTCDiceGame','CTCBase','00686800','0124093C','CTCDiceGame',38,'\n    , NumberOfPlayers(0)\n    , CurrentPlayer(0)',': no players, no current player',B+'#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE   // called: 0x004A96F0\n',late=1)
X=open('src/004db3db.cpp','a'); X.write('''
namespace {   // Fidelity: scaffolding, not retail (never called): a second use of the destructor, as in the unit of Fable.exe, keeps VC7.1 from expanding it in the deleting destructor
void DestroyDiceGame(CTCDiceGame* game) { game->CTCDiceGame::~CTCDiceGame(); }
}
'''); X.close()
dt('004d607c','004db3db','CTCDiceGame'); gg('004db417','004db3db','CTCDiceGame','0124093C')
alloc('004dce1d','CTCDiceGame','004db3db','CTCDiceGame'); itype('004db401','CTCDiceGame','0124093C','TCI_DICE_GAME',6,'CTCDiceGame'); cname('004db407','CTCDiceGame','004d6069','0124093C','CTCDiceGame'); stat('004d6069','004db407','CTCDiceGame')
ctor('004db433','CTCPlot','CTCDiceGame','004db3db','012409B4','CTCPlot',24,d=B+'#define FABLE_RETAIL_CTCBASE\n')
gg('004db461','004db433','CTCPlot','012409B4'); alloc('004dce3a','CTCPlot','004db433','CTCPlot'); itype('004db44b','CTCPlot','012409B4','TCI_PLOT',6,'CTCPlot'); cname('004db451','CTCPlot','004d608f','012409B4','CTCPlot'); stat('004d608f','004db451','CTCPlot')

ctor('004e0afb','CTCGatherPointBuilding','CTCGatherPointBase','004e0aab','01242264','CTCGatherPointBuilding',24,d=B+'#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL\n#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL\n')
gg('004e290e','004e0afb','CTCGatherPointBuilding','01242264'); alloc('004e28f1','CTCGatherPointBuilding','004e0afb','CTCGatherPointBuilding'); cname('004e0b13','CTCGatherPointBuilding','004d4901','01242264','CTCGatherPointBuilding'); stat('004d4901','004e0b13','CTCGatherPointBuilding')
ctor('004e0b23','CTCGatherPointRadialArea','CTCGatherPointBase','004e0aab','012422E4','CTCGatherPointRadialArea',24,d=B+'#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL\n#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL\n')
gg('004e2947','004e0b23','CTCGatherPointRadialArea','012422E4'); alloc('004e292a','CTCGatherPointRadialArea','004e0b23','CTCGatherPointRadialArea'); cname('004e0b3b','CTCGatherPointRadialArea','004d4914','012422E4','CTCGatherPointRadialArea'); stat('004d4914','004e0b3b','CTCGatherPointRadialArea')

LB=B+'#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CTCCREATUREITEMLEVITATIONBASE_MEMBERS\n'
ctor('004de742','CTCCreatureItemLevitationHero','CTCCreatureItemLevitationBase','004de6b6','0124167C','CTCCreatureItemLevitationHero',24,d=LB+'#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE\n')
gg('004e09e4','004de742','CTCCreatureItemLevitationHero','0124167C'); alloc('004e09c7','CTCCreatureItemLevitationHero','004de742','CTCCreatureItemLevitationHero'); cname('004de75a','CTCCreatureItemLevitationHero','004d45a1','0124167C','CTCCreatureItemLevitationHero'); stat('004d45a1','004de75a','CTCCreatureItemLevitationHero')
def one(a,c,sig,sym,vt,slot,body,desc,h,n,d=B,cst='',ret='',inc=''):
    w(a,f"""// {c}::{sig}{cst} -- {desc}
// Leaf: {sym}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {n} byte{'s' if n>1 else ''}, slot {slot} of the class table 0x{vt}.
// Name: {N}.
{d}{inc}#include "engine/{h}.h"
#pragma optimize("s", on)

{ret} {c}::{sig}{cst}
{{
{body}}}
""")
one('004de76a','CTCCreatureItemLevitationHero','GetLeafType()','?GetLeafType@CTCCreatureItemLevitationHero@@UBE?AW4ELevitationLeaves@CTCCreatureItemLevitationBase@@XZ','0124167C',28,'    return LEVITATION_HERO_PICK_UP_FEED_BACK;\n','which kind of levitation this is','CTCCreatureItemLevitationHero',3,cst=' const',ret='CTCCreatureItemLevitationBase::ELevitationLeaves')
one('004de76d','CTCCreatureItemLevitationHero','GetMaxNumItems()','?GetMaxNumItems@CTCCreatureItemLevitationHero@@MBEJXZ','0124167C',30,'    return 1;\n','one item at a time','CTCCreatureItemLevitationHero',4,cst=' const',ret='long')
one('004de771','CTCCreatureItemLevitationHero','DropItems()','?DropItems@CTCCreatureItemLevitationHero@@MAEXXZ','0124167C',29,'','does nothing','CTCCreatureItemLevitationHero',1,ret='void')
LI='#include "engine/ETCInterfaceType.h"\n'
one('004de6e5','CTCCreatureItemLevitationBase','GetInterfaceType()','?GetInterfaceType@CTCCreatureItemLevitationBase@@UBE?AW4ETCInterfaceType@@XZ','0124156C',21,'    return TCI_CREATURE_ITEM_LEVITATION;\n','the interface type of the component','CTCCreatureItemLevitationBase',4,d=LB,inc=LI,cst=' const',ret='ETCInterfaceType')
one('004de6e9','CTCCreatureItemLevitationBase','HasFrameUpdate()','?HasFrameUpdate@CTCCreatureItemLevitationBase@@UBE_NXZ','0124156C',8,'    return true;\n','the component wants a call each frame','CTCCreatureItemLevitationBase',3,d=LB,inc=LI,cst=' const',ret='bool')
one('004de6ec','CTCCreatureItemLevitationBase','LeafUpdate()','?LeafUpdate@CTCCreatureItemLevitationBase@@MAEXXZ','0124156C',31,'','does nothing: a derived class has its own','CTCCreatureItemLevitationBase',1,d=LB,inc=LI,ret='void')
ctor('004de6b6','CTCCreatureItemLevitationBase','CTCBase','00686800','0124156C','CTCCreatureItemLevitationBase',47,'\n    , NumItems(0)\n    , LastAddFrame(0)',': no items',LB+'#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY   // called: 0x004AB490\n#include "engine/ETCInterfaceType.h"\n')
X=open('src/004de6b6.cpp','a'); X.write('''
namespace {   // Fidelity: scaffolding, not retail (never called): a second use of the destructor, as in the unit of Fable.exe, keeps VC7.1 from expanding it in the deleting destructor
void DestroyLevitation(CTCCreatureItemLevitationBase* levitation) { levitation->CTCCreatureItemLevitationBase::~CTCCreatureItemLevitationBase(); }
}
#pragma optimize("", on)   // the copies of the list templates are the ones of the units compiled for speed (0x004AB470 0x004AC030)
'''); X.close()
dt('004de6ed','004de6b6','CTCCreatureItemLevitationBase'); gg('004e0968','004de6b6','CTCCreatureItemLevitationBase','0124156C')
