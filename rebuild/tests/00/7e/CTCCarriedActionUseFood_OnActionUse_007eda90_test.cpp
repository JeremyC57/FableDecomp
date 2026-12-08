// 007eda90 test: CTCCarriedActionUseFood::OnActionUse -- base hook first; the bonus def is applied only when the food's def has the
// sub-def AND the user has hero stats; "EAT_FOOD" is played when the user has a sound player (independently); the food is always
// killed; the sub-def reference taken by GetSubDef is released (deleted at zero). Local models mirror the row's statement order.
#include <stdio.h>
#include <string.h>
static int g_base = 0, g_apply = 0, g_play = 0, g_kill = 0, g_deleted = 0, g_order = 0, g_killOrder = 0, g_playOrder = 0;
static const void* g_appliedDef = 0;
struct CDefPointee { long RefCount; virtual void Destroy() { } virtual void Delete() { ++g_deleted; } };
template <class T> class CDefPointer { public:
    CDefPointee* Object;
    CDefPointer() : Object(0) { }
    ~CDefPointer() { if (Object) { CDefPointee* o = Object; if (--o->RefCount == 0) o->Delete(); Object = 0; } }
    T& operator*() const { return *(T*)Object; }
};
class CBonusItemDef : public CDefPointee { public: };
struct CThingDef { CBonusItemDef* Sub; bool GetSubDef(CDefPointer<const CBonusItemDef>* d) const {
    if (!Sub) return false; d->Object = Sub; ++Sub->RefCount; return true; } };
class CTCHeroStats { public: void ApplyBonusItemEffects(const CBonusItemDef& def) { ++g_apply; g_appliedDef = &def; } };
class CTCSoundPlayer { public: unsigned long PlayAttachedCriteria(const char* name, bool, bool, bool, long len) {
    if (strcmp(name, "EAT_FOOD") == 0 && len == -1) { ++g_play; g_playOrder = ++g_order; } return 0; } };
class CThing { public:
    CThingDef* Def; CTCHeroStats* Hero; CTCSoundPlayer* Sound;
    const CThingDef& PeekBaseDef() const { return *Def; }
    bool GetTC(CTCHeroStats** out) { if (!Hero) return false; *out = Hero; return true; }
    bool GetTC(CTCSoundPlayer** out) { if (!Sound) return false; *out = Sound; return true; }
    void Kill(bool) { ++g_kill; g_killOrder = ++g_order; }
};
class CTCActionUseBase { public: CThing* ParentThing; void OnActionUse(CThing&) { ++g_base; g_order = 0; }
    CThing& GetParentThing() { return *ParentThing; } };
struct CTCCarriedActionUseFood : CTCActionUseBase { void OnActionUse(CThing& user); };
void CTCCarriedActionUseFood::OnActionUse(CThing& user)
{
    CTCActionUseBase::OnActionUse(user);
    CDefPointer<const CBonusItemDef> bonus_item_def;
    if (GetParentThing().PeekBaseDef().GetSubDef(&bonus_item_def)) {
        CTCHeroStats* hero_stats = 0;
        if (user.GetTC(&hero_stats))
            hero_stats->ApplyBonusItemEffects(*bonus_item_def);
    }
    CTCSoundPlayer* sound_player = 0;
    if (user.GetTC(&sound_player))
        sound_player->PlayAttachedCriteria("EAT_FOOD", false, false, false, -1);
    ParentThing->Kill(true);
}
int main()
{
    int ok = 1;
    CBonusItemDef bonus; bonus.RefCount = 1;
    CThingDef def = { &bonus }, nodef = { 0 };
    CThing food = { &def, 0, 0 };
    CTCHeroStats hero; CTCSoundPlayer snd;
    CThing user = { 0, &hero, &snd };
    CTCCarriedActionUseFood use; use.ParentThing = &food;
    use.OnActionUse(user);
    if (g_base != 1 || g_apply != 1 || g_appliedDef != &bonus || g_play != 1 || g_kill != 1) ok = 0;
    if (!(g_playOrder < g_killOrder) || bonus.RefCount != 1 || g_deleted != 0) ok = 0;
    CThing user2 = { 0, 0, 0 };                       // no hero stats, no sound: still killed, reference released
    use.OnActionUse(user2);
    if (g_apply != 1 || g_play != 1 || g_kill != 2 || bonus.RefCount != 1) ok = 0;
    food.Def = &nodef;                                // no sub-def: nothing applied, sound still plays
    use.OnActionUse(user);
    if (g_apply != 1 || g_play != 2 || g_kill != 3) ok = 0;
    food.Def = &def; bonus.RefCount = 0;              // the use holds the last reference: deleted at release
    use.OnActionUse(user);
    if (g_deleted != 1 || g_apply != 2) ok = 0;
    printf(ok ? "007eda90_TEST PASS\n" : "007eda90_TEST FAIL\n");
    return ok ? 0 : 1;
}