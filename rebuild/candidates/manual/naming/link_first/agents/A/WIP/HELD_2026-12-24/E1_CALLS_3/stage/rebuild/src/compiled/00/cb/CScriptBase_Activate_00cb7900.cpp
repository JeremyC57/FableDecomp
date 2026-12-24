// Leaf: ?Activate@CScriptBase@@QAEXXZ
class CScriptBase;

struct CScriptBaseVtbl {
    void (__fastcall *slot0)(CScriptBase*);
    void (__fastcall *slot1)(CScriptBase*);
    void (__fastcall *slot2)(CScriptBase*);
    void (__fastcall *slot3)(CScriptBase*);
};

class CScriptBase { public: void Activate(); public:
    CScriptBaseVtbl* vtbl;
};

void CScriptBase::Activate()
{
    this->vtbl->slot3(this);
    this->vtbl->slot1(this);
}