class CResource {
public:
    virtual ~CResource();   // 0x009FC550
};
struct Member;
// Leaf: ?CAIStateGroup_HoverWanderAroundThing_dtor@@YIXPAUCAIStateGroup_HoverWanderAroundThing@@@Z
// Naming (NF481 gen): 0x00453E1A ??1CCombatAbilityBlockingData@@UAE@XZ (was @Member_dtor_00453e1a@4, MEMBER)
class CCombatAbilityBlockingData { public: virtual ~CCombatAbilityBlockingData(); };  /* NF481: PDB declaration (bodiless, r3) */
struct Base;
extern void* const g_vtbl[1];
struct CAIStateGroup_HoverWanderAroundThing {
    void* vt;
    char pad[0x24];
    Member* m28;
};
void __fastcall CAIStateGroup_HoverWanderAroundThing_dtor(CAIStateGroup_HoverWanderAroundThing* self)
{
    reinterpret_cast<CCombatAbilityBlockingData*>((Member*)((char*)self + 0x28))->CCombatAbilityBlockingData::~CCombatAbilityBlockingData();
    self->vt = (void*)g_vtbl;
    ((CResource*)((Base*)self))->CResource::~CResource();
}