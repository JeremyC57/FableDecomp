#define FABLE_TEST_LINK_SUBJECT
#define FABLE_TEST_GUI_CACHE_DECLARATIONS
#include "00438570.cpp"
#include <assert.h>
#include <string.h>
#include <stdio.h>
static unsigned managerStorage[48],defStorage[4][800];static unsigned lookups,managers,strings,current;
CDefPointer<const CPlayerGuiDef> CPlayerGui::PGuiDef;
CCountedPointer<CGameDefinitionManager> CGameDefinitionManager::PClass;
struct ManagerFixture: CGameDefinitionManager {
    static void setManager(void* value) { *reinterpret_cast<void**>(&PClass)=value; }
};
CCharString::CCharString(const char* name,long length){assert(length==-1&&!strcmp(name,"PLAYER_GUI_PC"));*reinterpret_cast<const char**>(this)=name;++strings;}
CCharString::~CCharString(){assert(strings==1);--strings;}
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromInstantiationName(const CCharString& name) const {
    assert(this==reinterpret_cast<CDefinitionManager*>(managerStorage) && strings==1);
    assert(!strcmp(*reinterpret_cast<const char* const*>(&name),"PLAYER_GUI_PC"));++lookups;
    CDefPointer<const CDefClassBase> result; ++defStorage[current][1];
    *reinterpret_cast<void**>(&result)=defStorage[current];return result;
}
int main(){ManagerFixture::setManager(managerStorage);unsigned cases=0;const CPlayerGuiDef** slot=reinterpret_cast<const CPlayerGuiDef**>(&CPlayerGui::PGuiDef);
    for(unsigned i=0;i<8192;++i){current=(i>>2)&3;unsigned resident=i&3;bool warm=(i&16)!=0;
        for(unsigned j=0;j<4;++j)defStorage[j][1]=5;
        const CPlayerGuiDef* saved=reinterpret_cast<const CPlayerGuiDef*>(defStorage[resident]);*slot=warm?saved:0;
        const CPlayerGuiDef* expected=warm?saved:reinterpret_cast<const CPlayerGuiDef*>(defStorage[current]);lookups=managers=0;
        assert(&CPlayerGui::PeekGuiDef()==expected&&*slot==expected);
        assert(&CPlayerGui::PeekGuiDef()==expected && lookups==(warm?0u:1u) && !strings);for(unsigned j=0;j<4;++j)assert(defStorage[j][1]==5u+unsigned(!warm&&j==current));++cases;
    }*slot=0;printf("%u cached and lazy GUI-definition cases, 16384 production calls\n00438570_TEST PASS\n",cases);return 0;
}
