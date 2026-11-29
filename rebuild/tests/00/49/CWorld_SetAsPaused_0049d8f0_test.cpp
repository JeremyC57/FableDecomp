#include "rebuild_abi.h"
#include <cstdio>
class CWorld { public: char pad[0xa4]; bool m_paused; void SetAsPaused(bool v); };   // model of ?SetAsPaused@CWorld@@IAEX_N@Z (public here: main calls it)
void CWorld::SetAsPaused(bool v){ if(v!=m_paused) m_paused=v; }
int main(){ CWorld o; o.m_paused=false; o.SetAsPaused(true);
 if(o.m_paused!=1){std::printf("B1\n");return 1;}
 std::printf("SP_49d8f0_OK\n"); return 0; }