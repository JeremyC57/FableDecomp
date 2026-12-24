#include <cstdio>

class CDefClassBase;

class CThingSwitchDefLayout { public:
    char pad[0x70];
    int f70;
};

// NF335 (NF324 Q2): the row now defines the PDB member CThingSwitchDef::Copy
// (?Copy@CThingSwitchDef@@UAEXPBVCDefClassBase@@@Z).
// The test calls it qualified through a pointer to this declaration-only model, cast from the test's object:
// no body and never constructed, so the test emits no vftable and no copy of the row's symbol. The row's base-class copy
// callee is CThingBaseDef::operator= 0x00463950 (??4CThingBaseDef@@QAEAAV0@ABV0@@Z): the stub below defines it.
class CThingBaseDef { public:
    CThingBaseDef& operator=(const CThingBaseDef& src);
};
class CThingSwitchDef { public:
    virtual void Copy(const CDefClassBase*);
};

static void* g_self;
static const void* g_src;

CThingBaseDef& CThingBaseDef::operator=(const CThingBaseDef& src)
{
    g_self = this;
    g_src = &src;
    return *this;
}

int main()
{
    CThingSwitchDefLayout dst; dst.f70 = 0;
    CThingSwitchDefLayout srcObj; srcObj.f70 = 0x12345678;
    ((CThingSwitchDef*)(&dst))->CThingSwitchDef::Copy((const CDefClassBase*)&srcObj);
    if (dst.f70 == 0x12345678 && g_self == &dst && g_src == (const void*)&srcObj)
        printf("004644fa_TEST PASS\n");
    else
        printf("FAIL %x\n", dst.f70);
    return 0;
}