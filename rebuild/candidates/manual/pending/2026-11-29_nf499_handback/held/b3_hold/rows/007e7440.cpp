// Leaf: ?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ
struct Inner; typedef void (__fastcall* VFn)(Inner*);
struct Inner { void** vtbl; };
class CScriptGameResourceObjectScriptedThingBase { public: char pad[0x4]; Inner* inner;
    virtual void UnsheatheWeapons();
};
void CScriptGameResourceObjectScriptedThingBase::UnsheatheWeapons()
{
    CScriptGameResourceObjectScriptedThingBase* thing = this;
    Inner* p = thing->inner;
    if (p)
    {
        VFn fn = *reinterpret_cast<VFn*>(*reinterpret_cast<char**>(p) + 0x64);
        fn(p);
    }
}
// Flatten route (flatten_pilot v5, NF330): CScriptGameResourceObjectScriptedThingBase_UnsheatheWeapons -> CScriptGameResourceObjectScriptedThingBase::UnsheatheWeapons, the PDB member (NF499 pdb2 identity basis: both PDB name sets, one overload, the catalog label); class model: the row's local class model.
