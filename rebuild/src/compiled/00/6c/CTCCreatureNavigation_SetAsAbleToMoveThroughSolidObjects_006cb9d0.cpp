// Leaf: ?SetAsAbleToMoveThroughSolidObjects@CTCCreatureNavigation@@QAEX_N@Z
struct CObj;
struct CObjVtbl {
    void (__fastcall *slots[32])(CObj*);
};
struct CObj {
    CObjVtbl* vtbl;
};
class CTCCreatureNavigation { public:
    char pad0[0x0c];
    CObj* obj;
    char pad1[0x55 - 0x10];
    bool flag;
    void SetAsAbleToMoveThroughSolidObjects(bool able);
};

void CTCCreatureNavigation::SetAsAbleToMoveThroughSolidObjects(bool able)
{
    if (able != flag) {
        CObj* o = obj;
        o->vtbl->slots[0x48/4](o);
    }
    flag = able;
}