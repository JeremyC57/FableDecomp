// Leaf: ?CCreatureGenerationFamilyDef_scalar_deleting_destructor@@YIPAXPAVCCreatureGenerationFamilyDef@@HI@Z
#pragma optimize("s",on)
class CCreatureGenerationFamilyDef { public: virtual ~CCreatureGenerationFamilyDef(); };   // 0x00456010

void* __fastcall CCreatureGenerationFamilyDef_scalar_deleting_destructor(CCreatureGenerationFamilyDef* def, int edx_unused, unsigned int flags)
{
    (void)edx_unused;
    def->CCreatureGenerationFamilyDef::~CCreatureGenerationFamilyDef();
    if (flags & 1)
        operator delete(def);
    return def;
}
