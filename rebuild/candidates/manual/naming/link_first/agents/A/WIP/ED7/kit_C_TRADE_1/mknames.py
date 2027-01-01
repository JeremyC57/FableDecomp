"""mknames.py : tests/00/5a/CTCInventoryTradeOutside.h, CTCInventoryTradeNames.h and the tests of the 28 start-up and exit rows of the unit 0x005A04F7"""
import os,re,csv
W=os.environ['W']+'/'; K=os.environ['L']+'/kit_C_TRADE_1/'; d=K+'st/rebuild/tests/00/5a/'
X=[x for x in open(K+'tt/ext.txt').read().split() if x.startswith('?') and x[:4] not in('??3@','??2@')]
D=('?PMainGameComponent@','?g_TradeTypeCategories@','?PSoundManager@','?PClass@')
o='''// For a test that runs the object of the unit 0x005A04F7 (tc_inventory_trade.cpp, part 1) with stand-ins of its own: whatever the unit calls or reads outside and the
// test does not define goes to Outside, which ends the test. ROW is the address of the row.
extern "C" void __cdecl Outside() { printf("%s: a function is called that the test has no stand-in for\\n", ROW); exit(3); }
extern "C" int OutsideData[256]; int OutsideData[256];
'''
for x in X: o+='#pragma comment(linker, "/alternatename:%s=%s")\n'%(x,'_OutsideData' if x.startswith(D) else '_Outside')
open(d+'CTCInventoryTradeOutside.h','w').write(o)
rows=list(csv.DictReader(open(K+'strings_28.tsv'),delimiter='\t'))
n='''// The fourteen names that the unit 0x005A04F7 makes before main (0x0121A935 .. 0x0121AAAE) and ends at exit (0x01228F25 .. 0x01228FA7). The constructor, the destructor and
// atexit are stand-ins that write down what they get. A test defines ROW, PASS and Row(), which is called in main.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long D;
struct Name { D object; const char* text; long length; void (__cdecl* ends)(); };   // one name: its object, the text and the length given to the constructor, and what it registers for the exit
static Name g_names[40]; static int g_made, g_late; static D g_ended[40]; static int g_ends;
struct Two { D v[2]; };
extern "C" D __fastcall MakeName(D self, D, Two a) { Name& n = g_names[g_made++ % 40]; n.object = self; n.text = (const char*)a.v[0]; n.length = (long)a.v[1]; n.ends = 0; return self; }
extern "C" void __fastcall EndName(D self, D) { g_ended[g_ends++ % 40] = self; }
extern "C" int __cdecl atexit(void (__cdecl* ends)()) { if (!g_made || g_names[(g_made - 1) % 40].ends) ++g_late; else g_names[(g_made - 1) % 40].ends = ends; return 0; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeName@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndName@8")
#include "CTCInventoryTradeOutside.h"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("%s: %s\\n", ROW, #c); } } while (0)
// The start-up function at place `k` of the unit: it makes one object with that text and the length -1, and registers the function that ends it.
static void Starts(int k, const char* text) { CHECK(g_made == 14 && !g_late && !g_ends); const Name& n = g_names[k]; CHECK(n.object && !strcmp(n.text, text) && n.length == -1 && n.ends); for (int i = 0; i < 14; ++i) CHECK(i == k || (g_names[i].object != n.object && g_names[i].ends != n.ends && strcmp(g_names[i].text, text))); }
// The function that the start-up function at place `k` registers: it ends that object, once, and nothing else.
static void Ends(int k, const char* text) { Starts(k, text); if (!g_names[k].ends) return; g_names[k].ends(); CHECK(g_ends == 1 && g_ended[0] == g_names[k].object && g_made == 14); }
static void Row();
int main() { Row(); printf(g_fails ? "%s FAIL\\n" : "%s\\n", g_fails ? ROW : PASS); return g_fails != 0; }
'''
open(d+'CTCInventoryTradeNames.h','w').write(n)
rows=[r for r in rows if (r['start-up'] or '').startswith('0121')]; assert len(rows)==14
for k,r in enumerate(rows):
    for col,f,w in(('start-up','Starts','made before main, as the %s of the fourteen names of the unit'),('exit','Ends','ended at exit by the function that its start-up function registers')):
        a=r[col]; nm=r['name of the object in the unit']; lit=r['literal in Fable.exe']
        th='first second third fourth fifth sixth seventh eighth ninth tenth eleventh twelfth thirteenth last'.split()[k]
        open(K+'tests/%s.cpp'%a,'w').write('// Behaviour test of 0x%s, run on the object of the unit 0x005A04F7: %s is %s\n#define ROW "%s"\n#define PASS "@PASS@"\n#include "../tests/00/5a/CTCInventoryTradeNames.h"\nstatic void Row() { %s(%d, "%s"); }\n'%(a.upper(),nm,w%th if '%' in w else w,a,f,k,lit))
