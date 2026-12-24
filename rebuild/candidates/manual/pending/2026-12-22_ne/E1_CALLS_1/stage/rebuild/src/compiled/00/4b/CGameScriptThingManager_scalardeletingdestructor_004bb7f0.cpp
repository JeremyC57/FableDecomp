// Leaf: ?CGameScriptThingManager_scalar_deleting_destructor@@YIPAXPAVCGameScriptThingManager@@HI@Z
class CGameScriptThingManager { public: ~CGameScriptThingManager(); public:
    void* vftable;
};


void operator delete(void*);

void* __fastcall CGameScriptThingManager_scalar_deleting_destructor(CGameScriptThingManager* manager, int edx_unused, unsigned int flags)
{
    ((CGameScriptThingManager*)(manager))->~CGameScriptThingManager();
    if (flags & 1)
        operator delete(manager);
    return manager;
}