// Leaf: ?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ
struct Inner; typedef void (__fastcall* VFn)(Inner*);
struct Inner { void** vtbl; };
class CScriptGameResourceObjectScriptedThingBase { public: char pad[0x4]; Inner* inner;
    virtual void ClearAllActions();
};
void CScriptGameResourceObjectScriptedThingBase::ClearAllActions()
{
    CScriptGameResourceObjectScriptedThingBase* thing = this;
    Inner* p = thing->inner;
    if (p)
    {
        VFn fn = *reinterpret_cast<VFn*>(*reinterpret_cast<char**>(p) + 0x54);
        fn(p);
    }
}
// Flatten route (flatten_pilot v5, NF330): CScriptGameResourceObjectScriptedThingBase_ClearAllActions -> CScriptGameResourceObjectScriptedThingBase::ClearAllActions, the PDB member (NF499 pdb2 identity basis: both PDB name sets, one overload, the catalog label); class model: the row's local class model.
