// CCodeSectionManager::ScalarDeletingDestructor(unsigned flags) -- destroy the manager, optionally release its storage.
// Retail009F1540,28 bytes after padding trim. RTTI0129C764 identifies the owner;
// this wrapper calls the complete destructor009F1560 and operator delete00BFE9BC.
class CCodeSectionManager;
// Naming (NF481 gen): 0x009F1560 ??1CCodeSectionManager@@UAE@XZ (was ?DestroyCodeSectionManager@@YIXPAVCCodeSectionManager@@@Z, MEMBER)
class CCodeSectionManager { public: virtual ~CCodeSectionManager(); };  /* NF481: PDB declaration (bodiless, r3) */ // 009F1560, member ABI
void* __fastcall CCodeSectionManager_ScalarDeletingDestructor(CCodeSectionManager* self,int,unsigned int flags) {
 reinterpret_cast<CCodeSectionManager*>(self)->CCodeSectionManager::~CCodeSectionManager();
 if(flags&1) operator delete(self);
 return self;
}