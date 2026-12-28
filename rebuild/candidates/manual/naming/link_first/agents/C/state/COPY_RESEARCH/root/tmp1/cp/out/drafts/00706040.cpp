// Leaf: ?UpdateHiddenModifiers@CTCHeroAttachableAppearanceModifiers@@AAEXXZ
// CTCHeroAttachableAppearanceModifiers::UpdateHiddenModifiers() -- marks every modifier visible, then hides any lower-layer modifier whose hide mask overlaps a visible higher-layer modifier
#include "fable_compiler.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_INLINE                  // GetDef<T> as a plain inline body: retail expands it here
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEMODIFIERDEF_SIZE_BODY  // the same for 0x0057FF92
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY               // homes 0x00485033 / 0x0048550C
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CDefinitionManager.h"
#include "engine/CAppearanceModifierDef.h"
class CThingObjectDef : public CDefClassBase { public: };
class CGameDefinitionManager : public CDefinitionManager { public: };   // RTTI CGameDefinitionManager : CDefinitionManager
template<class T> struct vector {
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
};
struct CModifierEntry {
    long DefIndex;
    bool Visible;                                       // +0x04
};
class CTCBase {
public:
    virtual void v00();
    void* Thing;
    unsigned char _pad08[4];
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0
};
class CTCHeroAttachableAppearanceModifiers : public CTCBase {
public:
    unsigned char _pad0c[0x30 - 0x0c];
    vector< vector<CModifierEntry> > AppearanceModifiers;   // +0x30
    private:
    void UpdateHiddenModifiers();
    public:
};

void CTCHeroAttachableAppearanceModifiers::UpdateHiddenModifiers()
{
    for (int layer = 0; layer < 3; ++layer) {
        vector<CModifierEntry>& v = AppearanceModifiers._M_start[layer];
        for (CModifierEntry* e = v._M_start; e != v._M_finish; ++e)
            e->Visible = true;
    }
    for (int i = 2; i > 0; --i) {
        vector<CModifierEntry>& upper = AppearanceModifiers._M_start[i];
        for (CModifierEntry* e = upper._M_start; e != upper._M_finish; ++e) {
            CDefPointer<const CThingObjectDef> def;
            CDefPointer<const CAppearanceModifierDef> mod;
            if (!e->Visible)
                continue;
            if (!GetDefinitionManager().GetDef(e->DefIndex, &def))
                continue;
            if (def->GetSubDef(&mod)) {
                unsigned long mask = mod->CoversBodyAreaFlags;
                for (int j = i - 1; j >= 0; --j) {
                    vector<CModifierEntry>& lower = AppearanceModifiers._M_start[j];
                    for (CModifierEntry* l = lower._M_start; l != lower._M_finish; ++l) {
                        CDefPointer<const CThingObjectDef> ldef;
                        CDefPointer<const CAppearanceModifierDef> lmod;
                        if (!GetDefinitionManager().GetDef(l->DefIndex, &ldef))
                            continue;
                        if (ldef->GetSubDef(&lmod) && (lmod->CoversBodyAreaFlags & mask))
                            l->Visible = false;
                    }
                }
            }
        }
    }
}

// Copies: VC7.1 writes the pick-any copies (??_G, templates) at the END of the TU, in the optimize mode that holds there. Retail's
// CDefinitionManager::GetDef<CThingObjectDef> (0x0042B040) and CDefPointer<const CAppearanceModifierDef>::SetDynamicCast (0x00592E9E) is a size-mode body, so the size mode is switched on after the row's own code.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
