// Flags: /O2 /Oy /W3 /Gr
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
// Leaf: ?AddSubComponent@CBase@NCameraModes@@QAEXV?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@_N@Z
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CYLINDER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#define FABLE_RETAIL_STLP_VECTOR_ERASE_NOINLINE
#include "fable_assert.h"
#include "engine/NCameraModes_Types.h"
#include "engine/CCameraModeDef.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CPhysicsLeaf.h"
#include "stlport/fable_algorithm.h"
namespace NCameraModes {
class CIsOfType {
public:
    explicit CIsOfType(ESubComponentType type) : Type(type) {}
    bool operator()(CCountedPointer<CSubComponentBase>& component)
    {
        return component->GetType() == Type;
    }
private:
    ESubComponentType Type;
};

inline bool CBase::HasSubComponent(ESubComponentType type)
{
    std::vector<CCountedPointer<CSubComponentBase> >::const_iterator it;
    it = std::find_if(SubComponents.begin(), SubComponents.end(), CIsOfType(type));
    return it != SubComponents.end();
}
void CBase::AddSubComponent(CCountedPointer<CSubComponentBase> component, bool replace)
{
    if (component.Get()) {
        ESubComponentType type = component->GetType();
        if (!replace) {
            FABLE_RETAIL_ASSERT_ARM(!HasSubComponent(type));
        } else {
            if (HasSubComponent(type))
                RemoveSubComponent(type);
        }
        SubComponents.push_back(component);
    }
}
inline void CBase::RemoveSubComponent(ESubComponentType type)
{
    FABLE_RETAIL_ASSERT_ARM(HasSubComponent(type));
    SubComponents.erase(std::find_if(SubComponents.begin(), SubComponents.end(), CIsOfType(type)));
}
}
