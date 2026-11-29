// Leaf: ?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ
struct Inner; typedef void (__fastcall* VFn)(Inner*);
struct Inner { void** vtbl; };
class CScriptGameResourceObjectScriptedThingBase { public: char pad[0x4]; Inner* inner;
    virtual void DropGenericBox();
};
void CScriptGameResourceObjectScriptedThingBase::DropGenericBox()
{
    CScriptGameResourceObjectScriptedThingBase* thing = this;
    Inner* p = thing->inner;
    if (p)
    {
        VFn fn = *reinterpret_cast<VFn*>(*reinterpret_cast<char**>(p) + 0x60);
        fn(p);
    }
}
// Flatten route (flatten_pilot v5, NF330): CScriptGameResourceObjectScriptedThingBase_DropGenericBox -> CScriptGameResourceObjectScriptedThingBase::DropGenericBox, the PDB member (NF499 pdb2 identity basis: both PDB name sets, one overload, the catalog label); class model: the row's local class model.
