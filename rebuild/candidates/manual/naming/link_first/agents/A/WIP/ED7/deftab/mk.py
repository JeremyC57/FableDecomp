"""mk.py : the patch for 0x009D4A40 (second source file away), against the head; writes new/ and deftab.patch"""
import os,subprocess; W=os.environ['W'].rstrip('/')+'/'; D=os.path.dirname(os.path.abspath(__file__))+'/'
head=lambda p: subprocess.check_output(['git','show','HEAD:'+p],cwd=W).decode('utf-8')
def rep(t,*r):
    for a,b in r: assert t.count(a)==1,(t.count(a),a); t=t.replace(a,b)
    return t
N={}
S='rebuild/src/compiled/00/9d/CDefStringTable_SetTablePath_009d4a40.cpp'; T='rebuild/tests/00/9d/CDefStringTable_SetTablePath_009d4a40_test.cpp'; P='rebuild/build_bootstrap.ps1'; C='rebuild/integration/phase6_runtime_boundary.cpp'; M='rebuild/RUNNABLE.md'; NT='rebuild/tests/00/9d/CDefStringTable_SetTableFilename_009d4a40_test.cpp'; B='rebuild/integration/phase6_definition_table_boundary.cpp'
nl='\r\n' if '\r\n' in head(P) else '\n'; q=lambda s: s.replace('\n',nl)
N[S]=N[T]=None
N[P]=rep(head(P),('CDefStringTable_SetTablePath_009d4a40.cpp','CDefStringTable_SetTableFilename_009d4a40.cpp'),('CDefStringTable_SetTablePath_009d4a40_test.cpp','CDefStringTable_SetTableFilename_009d4a40_test.cpp'),
("'FABLETLC_DEF_TABLE_PATH_BEHAVIOR PASS'","'009d4a40_TEST PASS'"),("'definition string-table pathname setter'","'CDefStringTable::SetTableFilename'"),
(q("    Join-Path $rebuildRoot 'integration\\phase6_runtime_boundary.cpp'\n"),q("    Join-Path $rebuildRoot 'integration\\phase6_runtime_boundary.cpp'\n$phase6DefinitionTableBoundarySource =\n    Join-Path $rebuildRoot 'integration\\phase6_definition_table_boundary.cpp'\n")),
(q("    Join-Path $outDir 'phase6_runtime_boundary.obj'\n"),q("    Join-Path $outDir 'phase6_runtime_boundary.obj'\n$phase6DefinitionTableBoundaryObject =\n    Join-Path $outDir 'phase6_definition_table_boundary.obj'\n")),
(q("    $phase6RuntimeBoundarySource,\n"),q("    $phase6RuntimeBoundarySource,\n    $phase6DefinitionTableBoundarySource,\n")),
(q("        throw 'Failed to compile the exact Phase 6 definition-table boundary.'\n    }\n"),q("""        throw 'Failed to compile the exact Phase 6 definition-table boundary.'
    }

    & (Join-Path $vcRoot 'bin\\cl.exe') @compileOptions `
        "/Fo$phase6DefinitionTableBoundaryObject" `
        $phase6DefinitionTableBoundarySource
    if (
        $LASTEXITCODE -ne 0 -or
        -not (Test-Path -LiteralPath $phase6DefinitionTableBoundaryObject)
    ) {
        throw 'Failed to compile the Phase 6 definition-table file-name boundary.'
    }
""")))
a=q("        $phase6RuntimeBoundaryObject,\n"); assert N[P].count(a)==2; N[P]=N[P].replace(a,a+q("        $phase6DefinitionTableBoundaryObject,\n"))
N[C]=rep(head(C),("namespace\n{\n    CDefStringTable g_DefinitionTable;","// integration/phase6_definition_table_boundary.cpp; engine/CDefStringTable.h has another class of the same name, so it cannot be read here.\nvoid FableSetDefinitionTableFilename(void* table, const CWideString& filename);\n\nnamespace\n{\n    CDefStringTable g_DefinitionTable;"),
("    reinterpret_cast<CDefStringTableRecovered*>(\n        &g_DefinitionTable)->SetTablePath(recoveredPath);\n","    FableSetDefinitionTableFilename(&g_DefinitionTable, recoveredPath);\n"))
N[M]=rep(head(M),('| CDefStringTableRecovered::SetTablePath |','| CDefStringTable::SetTableFilename |'),('CDefStringTable_SetTablePath_009d4a40.cpp','CDefStringTable_SetTableFilename_009d4a40.cpp'))
G='rebuild/integration/gfmain_calls.tsv'; N[G]=rep(head(G),('CDefStringTableRecovered::SetTablePath','CDefStringTable::SetTableFilename'),('CDefStringTable_SetTablePath_009d4a40.cpp','CDefStringTable_SetTableFilename_009d4a40.cpp')) if 'CDefStringTable_SetTablePath_009d4a40.cpp' in head(G) else rep(head(G),('CDefStringTableRecovered::SetTablePath','CDefStringTable::SetTableFilename'))
A='rebuild/ARTIFACT_INDEX.tsv'; N[A]=rep(head(A),('CDefStringTable_SetTablePath_009d4a40.cpp','CDefStringTable_SetTableFilename_009d4a40.cpp'),('CDefStringTable_SetTablePath_009d4a40_test.cpp','CDefStringTable_SetTableFilename_009d4a40_test.cpp'))
N[B]='''// Part of the bootstrap program only, not of the game: Fable.exe has no such function. It lets phase6_runtime_boundary.cpp call the landed CDefStringTable::SetTableFilename 0x009D4A40.
// Both models of the class have the file name at +0x30.
#include "engine/CDefStringTable.h"

void FableSetDefinitionTableFilename(void* table, const CWideString& filename)
{
    static_cast<CDefStringTable*>(table)->SetTableFilename(filename);
}
'''
N[NT]='''// Behaviour test of 0x009D4A40, CDefStringTable::SetTableFilename(const CWideString&), run on the row's own object.
// Expected from the code of Fable.exe: CWideString::operator= 0x0099B7D0 is called once, for the string at +0x30 of the table, with the given string. Nothing else is written.
#include <cstdio>
#include <cstring>
#include <setjmp.h>
static char g_table[0x38], g_name[4]; static int g_calls, g_fails; static jmp_buf g_before, g_after;
extern "C" const void* __fastcall Assign(void* self, int, const void* from) { ++g_calls; if (self != g_table + 0x30 || from != g_name) { ++g_fails; printf("operator=: +%ld\\n", (long)((char*)self - g_table)); } return self; }
extern "C" void __fastcall Function(void* self, int, const void* name);
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@Assign@12")
#pragma comment(linker, "/alternatename:@Function@12=?SetTableFilename@CDefStringTable@@QAEXABVCWideString@@@Z")
int main()
{
    for (int run = 0; run < 3; ++run) {
        char was[sizeof g_table]; memset(g_table, 0x11 * run, sizeof g_table); memcpy(was, g_table, sizeof was); g_calls = 0;
        setjmp(g_before); Function(g_table, 0, g_name); setjmp(g_after);
        if (g_calls != 1 || memcmp(was, g_table, sizeof was) || memcmp(g_before, g_after, 20)) { ++g_fails; printf("run %d: %d calls\\n", run, g_calls); }
    }
    printf(g_fails ? "009d4a40_TEST FAIL\\n" : "009d4a40_TEST PASS\\n"); return g_fails ? 1 : 0;
}
'''
out=b''
for d in ('a','b'): subprocess.run(['rm','-r',D+d]) if os.path.isdir(D+d) else 0
for f,x in N.items():
    for d,y in (('a',None if f==B else head(f)),('b',x)):
        if y is not None: p=D+d+'/'+f; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',newline='').write(y)
r=subprocess.run(['git','diff','--no-index','--no-prefix','a','b'],cwd=D,capture_output=True).stdout.decode('utf-8','surrogateescape')
open(D+'deftab.patch','w',newline='',errors='surrogateescape').write(r); print(r.count('\ndiff ')+1,'files'); print(subprocess.run(['git','apply','--check','--numstat',D+'deftab.patch'],cwd=W,capture_output=True,text=True))
