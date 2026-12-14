#define FABLE_TEST_LINK_SUBJECT
#define FABLE_TEST_GAME_DEFINITION_MANAGER_DECLARATIONS
#include "0044c6b0.cpp"
#include <assert.h>
#include <stdio.h>
CCountedPointer<CGameDefinitionManager> CGameDefinitionManager::PClass;
struct ManagerFixture : CGameDefinitionManager { static void set(void* p) { *reinterpret_cast<void**>(&PClass)=p; } };
static unsigned storage[17][96];
int main(){unsigned seed=4077;for(unsigned i=0;i<16384;++i){seed=1664525u*seed+1013904223u;void* p=storage[(seed>>8)%17];ManagerFixture::set(p);assert(&CGameDefinitionManager::Get()==p);}
ManagerFixture::set(0);puts("16384 live singleton pointer replacements\n0044c6b0_TEST PASS");return 0;}
