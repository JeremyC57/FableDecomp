#define FABLE_TEST_LINK_SUBJECT
#ifdef FABLE_TEST_WITH_TREE
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#endif
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
// Leaf: ?IsDefenderDueForAttack@CCombatManager@@QBE_NABUCCombatantInfo@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE

#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_CCOMBATMANAGER_GETCOMBATANTINFO_INLINE
#define FABLE_RETAIL_CCOMBATMANAGER_ISDEFENDERDUEFORATTACK
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_WHISPER_POTION_COMBAT_PASS29
#define FABLE_RETAIL_COMBAT_MANAGER_DEFENDER_TRACE_PASS32
#include "engine/CThingCreatureBase.h"
#include "engine/CDefString.h"
#include "engine/CCombatManager.h"
#include "engine/CCombatSequenceBase.h"
#include "engine/CAttackPatternDef.h"
#include "engine/NCreatureMode.h"


CDefStringTable GDefStringTable;
inline CWideString::CWideString() : PStringData(0) {}
inline CWideString::~CWideString() {}
static bool attackable, melee, break_into_melee;
static int diagnostics, bad;
static const char* expected_message;
inline CCharString::CCharString(const char*, long):PStringData(0) {}
inline CCharString::~CCharString() {}
inline CCharString::CCharString(const CCharString& o):PStringData(o.PStringData) {}
inline CDefString CThing::GetDefName() const
{
    CDefString s;
    long tag=17;memcpy(&s,&tag,sizeof tag);return s;
}
inline CCharString CDefStringTable::GetString(long index) const
{
    if(index!=17) ++bad;
    return CCharString("creature");
}
inline CCharString __fastcall operator+(const CCharString&, const char* text)
{
    if(!expected_message || strcmp(expected_message,text)) ++bad;
    ++diagnostics; return CCharString(text);
}
inline bool __fastcall NCreatureMode::IsAbleToBeAttacked(const CThing&) {return attackable;}
static bool __fastcall is_melee(void*) { return melee; }
static bool __fastcall breaks_into_melee(void*) { return break_into_melee; }
template<class T> static T& at(void* object,unsigned off)
{
    return *reinterpret_cast<T*>(static_cast<unsigned char*>(object)+off);
}
struct TreeNode { unsigned color;TreeNode* parent;TreeNode* left;TreeNode* right;unsigned __int64 key; };
struct AttackerTreeNode { TreeNode base;void* creature; };
struct CombatTreeNode { TreeNode base;unsigned long words[(sizeof(CCombatantInfo)+3)/4]; };
template<class T> static void verifySymbol(T ptr) { if (!ptr) abort(); }
int main()
{
    verifySymbol(&CThing::GetDefName);
    verifySymbol(&CDefStringTable::GetString);
    verifySymbol(&NCreatureMode::IsAbleToBeAttacked);
    typedef CCharString (__fastcall *Join)(const CCharString&,const char*);
    verifySymbol(static_cast<Join>(&operator+));
    { CCharString s("test"); CCharString copy(s); }

    unsigned long manager_data[(sizeof(CCombatManager)+3)/4]={0},defender[(sizeof(CCombatantInfo)+3)/4]={0};
    unsigned long creature[3][(sizeof(CThingCreatureBase)+3)/4]={0},sequence[(sizeof(CCombatSequenceBase)+3)/4]={0};
    unsigned long pattern[(sizeof(CAttackPatternDef)+3)/4]={0}; long instructions[3]={-2,0,3};
    at<void*>(pattern,0x3c)=instructions; at<void*>(defender,0)=creature; at<void*>(defender,0x64)=pattern;
    AttackerTreeNode list[2]={0};TreeNode head={0},index={0};CombatTreeNode combatants[2]={0};void* sequence_ptrs[4]={sequence,0,sequence,0};
    void* funcs[9]={0};funcs[7]=(void*)is_melee;funcs[8]=(void*)breaks_into_melee;at<void*>(sequence,0)=funcs;
    at<void*>(defender,0x34)=&head;at<void*>(manager_data,0x10)=&index;
    for(int k=0;k<2;++k) {
        unsigned __int64 uid=((unsigned __int64)(k+1)<<40)+19;
        at<unsigned __int64>(creature[k+1],0x18)=uid;list[k].creature=creature[k+1];
        list[k].base.key=uid;combatants[k].base.key=uid;
        at<void*>(combatants[k].words,0x28)=sequence_ptrs;
    }
    head.left=head.parent=&list[0].base;head.right=&list[1].base;list[0].base.parent=&head;
    list[0].base.right=&list[1].base;list[1].base.parent=&list[0].base;
    index.left=index.parent=&combatants[0].base;index.right=&combatants[1].base;combatants[0].base.parent=&index;
    combatants[0].base.right=&combatants[1].base;combatants[1].base.parent=&combatants[0].base;
    CCombatManager& manager=*reinterpret_cast<CCombatManager*>(manager_data);
    CCombatantInfo& info=*reinterpret_cast<CCombatantInfo*>(defender);
    unsigned count=0;
    for(int a=0;a<2;++a)for(int n=0;n<3;++n)for(int x=-1;x<2;++x)for(int y=-1;y<2;++y)
      for(int v=0;v<4;++v)for(int running=0;running<2;++running)for(int p=0;p<3;++p) {
        attackable=a!=0;at<unsigned>(defender,0x38)=n;at<long>(combatants[0].words,0x24)=x;
        at<long>(combatants[1].words,0x24)=y;melee=(v&1)!=0;break_into_melee=(v&2)!=0;
        at<unsigned char>(sequence,4)=(unsigned char)running;at<long>(defender,0x68)=p;
        bool other=n>1 && (x>=0||y>=0) && (melee || break_into_melee) && running!=0;
        expected_message=!attackable?" - not attack - based on : mode":other?" - not attack - based on : other attackers":
                         instructions[p]<=0?" - not attack - based on : attack patterns":0;
        diagnostics=bad=0;
        bool result=manager.IsDefenderDueForAttack(info);
        if(result!=(expected_message==0) || diagnostics!=(expected_message?1:0) || bad) {
            printf("case %u a=%d n=%d x=%d y=%d p=%d result=%d bad=%d\n",count,a,n,x,y,p,result,bad);return 1;
        }
        ++count;
      }
    printf("%u cases\n006e97f0_TEST PASS\n",count);return 0;
}

#ifndef FABLE_TEST_WITH_TREE
// Instantiate the normal search from the shared map for the standalone fixture.
namespace std {
typedef pair<const unsigned __int64, CCombatantInfo> DefenderEntry;
template _Rb_tree_node<DefenderEntry>* _Rb_tree<unsigned __int64, DefenderEntry,
    _Select1st<DefenderEntry>, less<unsigned __int64>, allocator<DefenderEntry> >
    ::_M_find<unsigned __int64>(const unsigned __int64&) const;
}
#endif
