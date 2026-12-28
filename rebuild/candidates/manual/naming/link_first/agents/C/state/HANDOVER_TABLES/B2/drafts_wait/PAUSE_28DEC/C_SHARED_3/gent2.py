"""gent2.py: test of 004e82c7; the order, places and callees are read from Fable.exe"""
import sys,os,capstone,re
sys.path.insert(0,'x5'); import fn
c=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); K={0x4e85ae:'t',0x45228f:'d',0x4e850a:'e',0x431102:'l',0x466a47:'v',0x43314a:'b',0x431143:'s'}
T=[]; off=None
for i in c.disasm(fn.rd(0x4e82c7,579),0x4e82c7):
    m=re.match(r'(?:lea \w+, \[e(?:si|di|bx) \+ (0x[0-9a-f]+)\]|add \w+, (0x[0-9a-f]+))$',i.mnemonic+' '+i.op_str)
    if m: off=int(m[1] or m[2],16)
    if i.mnemonic=='call': T.append((K[int(i.op_str,16)],off))
print(len(T),len(set(o for _,o in T)),T[:4],T[-2:]); assert len(T)==43 and len(set(o for _,o in T))==43
NM={'t':'??$TransferVector@W4EVillageTaskType@@@CPersistContext@@QAEXAAV?$vector@W4EVillageTaskType@@V?$allocator@W4EVillageTaskType@@@std@@@std@@@Z','v':'??$TransferVector@J@CPersistContext@@QAEXAAV?$vector@JV?$allocator@J@std@@@std@@@Z','d':'VCDefString@@','e':'W4EVillageStanceToHero@@','l':'J','b':'_N','s':'VCCharString@@'}
for k in 'delbs': NM[k]='??$Transfer@%s@CPersistContext@@QAEXAA%s@Z'%(NM[k],NM[k])
import subprocess
D=set(re.findall(r'(\?\?\$Transfer\S+)',subprocess.run(['python3','-I','s2/ud.py','s3/004e82c7.obj'],capture_output=True,text=True).stdout)); assert set(NM.values())==D,(set(NM.values())^D)
st=''.join('extern "C" void __fastcall On_%s(void* context, int, void* member) { Record(context, member, \'%s\'); }\n'%(k,k) for k in 'tdelvbs')
cl={'t':'class CPersistContext'}
t='''// Behaviour test for 0x004E82C7: CVillageDef::Transfer(CPersistContext&)
// It links the row's own object. Expected: 43 members, each handed once to the transfer function of its type; order, places and functions are read from the code of Fable.exe.
#include <stdio.h>
#include <string.h>
#include <stddef.h>
enum EVillageStanceToHero { }; enum EVillageTaskType { };
class CDefString; class CCharString;
namespace std { template <class T> class allocator; template <class T, class A> class vector; }
static int g_fails, g_count; static int g_context[4], g_object[0x10C / 4 + 2];
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\\n", __LINE__, #c); } } while (0)
struct Step { char kind; int place; };                                              // t vector of tasks, d CDefString, e EVillageStanceToHero, l long, v vector of long, b bool, s CCharString
static const Step g_steps[] = {
'''
for i in range(0,43,10): t+='    '+' '.join("{ '%s', 0x%X },"%x for x in T[i:i+10])+'\n'
t+='''};
static void Record(void* context, void* member, char kind)
{
    CHECK(context == g_context && g_count < 43);
    if (g_count < 43 && (g_steps[g_count].kind != kind || (char*)member - (char*)(g_object + 1) != g_steps[g_count].place)) { ++g_fails; printf("step %d: %c at %X, expected %c at %X\\n", g_count, kind, (int)((char*)member - (char*)(g_object + 1)), g_steps[g_count].kind, g_steps[g_count].place); }
    ++g_count;
}
class CPersistContext { public: template <class T> void Transfer(T& member); template <class T> void TransferVector(T& member); template <class T> void TransferVector(std::vector<T, std::allocator<T> >& member); };
template <> void CPersistContext::Transfer<CDefString>(CDefString& m) { Record(this, &m, 'd'); }
template <> void CPersistContext::Transfer<EVillageStanceToHero>(EVillageStanceToHero& m) { Record(this, &m, 'e'); }
template <> void CPersistContext::Transfer<long>(long& m) { Record(this, &m, 'l'); }
template <> void CPersistContext::Transfer<bool>(bool& m) { Record(this, &m, 'b'); }
template <> void CPersistContext::Transfer<CCharString>(CCharString& m) { Record(this, &m, 's'); }
template <> void CPersistContext::TransferVector<long>(std::vector<long, std::allocator<long> >& m) { Record(this, &m, 'v'); }
template <> void CPersistContext::TransferVector<EVillageTaskType>(std::vector<EVillageTaskType, std::allocator<EVillageTaskType> >& m) { Record(this, &m, 't'); }
extern "C" void __fastcall Function(void* object, int, void* context);
#pragma comment(linker, "/alternatename:@Function@12=?Transfer@CVillageDef@@UAEXAAVCPersistContext@@@Z")
int main()
{
    CHECK(sizeof g_steps / sizeof g_steps[0] == 43);
    memset(g_object, 0x5A, sizeof g_object); static int before[sizeof g_object / 4]; memcpy(before, g_object, sizeof before);
    for (int round = 1; round <= 2; ++round) { g_count = 0; Function(g_object + 1, 0, g_context); CHECK(g_count == 43); CHECK(!memcmp(before, g_object, sizeof before)); }
    printf(g_fails ? "004e82c7_TEST FAIL\\n" : "004e82c7_TEST PASS\\n");
    return g_fails ? 1 : 0;
}
'''
t=t.replace(' template <class T> void TransferVector(T& member);',''); open('s3/tests/004e82c7.cpp','w').write(t)
