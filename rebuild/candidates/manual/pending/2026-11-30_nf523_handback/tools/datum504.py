#!/usr/bin/env python3
"""datum504.py <batch dir>: NF504 item 3a (F503-1 + coordinator note), the stand-in binders of two converted datums respelled onto the
datums' PDB names (data route R481-1: the class type has a header, so the header's real type is declared; no type pun):
  0x013CA7F8 ?PFont@CMovieSubtitles@@1V?$CCountedPointer@VCFontBank@@@@A            binder 0x009BD910 (was ?g_pSubtitleFont@@3PAVCFontBank@@A)
  0x013D2E14 ?PEmitterDatabase@NParticleEngine@@3V?$CCountedPointer@VCParticleEmitterDatabase@NParticleEngine@@@@A
             binders 0x00AEB6D0, 0x00AEB850, 0x00AEB8C0 (was ?g_ParticleEmitterDatabase@@3UCEmitterDatabasePointer@@A)
For the 0x013D2E14 binders the stand-in CParticleEmitterDatabase (global struct) goes too: engine/CParticleEmitterDatabase.h with its landed
opt-in FABLE_RETAIL_CPARTICLEEMITTERDATABASE_GETEMITTERTEMPLATE (the 0x00AEB790 form), so the GetEmitterTemplate callee binds its PDB name.
Reads HEAD from the working tree, writes <batch>/rows/<addr>.cpp and orig/; every edit is asserted to apply exactly once."""
import os, re, sys, shutil
R = "/home/user/FableDecomp"; B = sys.argv[1]
def cat():
    ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); ent = {}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower()
        if a and kv.get("Source"): ent[a] = kv
    return ent
ent = cat()
for d in ("rows", "orig/rows", "orig/tests", "tests", "evidence", "head"): os.makedirs(f"{B}/{d}", exist_ok=True)
def one(s, a, b):
    assert s.count(a) == 1, (a[:60], s.count(a)); return s.replace(a, b)
NOTE_PE = ("// Naming (NF504 item 3a, F503-1): the stand-in static ?g_ParticleEmitterDatabase@@3UCEmitterDatabasePointer@@A (and its stand-in\n"
           "//   CEmitterDatabasePointer / global CParticleEmitterDatabase models) respelled onto the datum's PDB name\n"
           "//   ?PEmitterDatabase@NParticleEngine@@3V?$CCountedPointer@VCParticleEmitterDatabase@NParticleEngine@@@@A (0x013D2E14; NF503 t2 unit\n"
           "//   0x012244B0 / 0x0122AB70 defines it) through engine/CCountedPointer.h and engine/CParticleEmitterDatabase.h (opt-in GETEMITTERTEMPLATE,\n"
           "//   the 0x00AEB790 form): GetEmitterTemplate now binds its PDB name ?GetEmitterTemplate@CParticleEmitterDatabase@NParticleEngine@@QAEPAVCParticleEmitter@2@J_N@Z.\n")
PE_DECL = ("#define FABLE_RETAIL_CPARTICLEEMITTERDATABASE_GETEMITTERTEMPLATE\n#include \"engine/CCountedPointer.h\"\n#include \"engine/CParticleEmitterDatabase.h\"\n"
           "namespace NParticleEngine {\nextern CCountedPointer<CParticleEmitterDatabase> PEmitterDatabase;   // 0x013D2E14\n}\n")
for a in sys.argv[2:]:
    src = f"{R}/rebuild/src/compiled/{ent[a]['Source']}"; s = open(src, encoding="utf-8").read()
    shutil.copy(src, f"{B}/orig/rows/{a}.cpp")
    if ent[a].get("TestSource") and os.path.exists(f"{R}/rebuild/tests/{ent[a]['TestSource']}"):
        shutil.copy(f"{R}/rebuild/tests/{ent[a]['TestSource']}", f"{B}/orig/tests/{a}_test.cpp")
    if a == "009bd910":
        s = one(s, "class CFontBank;\nextern CFontBank* g_pSubtitleFont;                          // 0x013CA7F8\n",
                "class CFontBank;\n#include \"engine/CCountedPointer.h\"\n")
        s = one(s, "    void Play(float time, bool display);\n};\n",
                "    void Play(float time, bool display);\nprotected:\n    static CCountedPointer<CFontBank> PFont;                // 0x013CA7F8 (Ego_r / FableWin protected static)\npublic:\n};\n")
        assert s.count("*g_pSubtitleFont") == 2
        s = s.replace("*g_pSubtitleFont", "*PFont")
        s = s.rstrip("\n") + ("\n// Naming (NF504 item 3a, F503-1): the stand-in global ?g_pSubtitleFont@@3PAVCFontBank@@A respelled onto the datum's PDB name\n"
                              "//   ?PFont@CMovieSubtitles@@1V?$CCountedPointer@VCFontBank@@@@A (0x013CA7F8; NF503 t2 unit 0x01224080 / 0x0122A700 defines it): a\n"
                              "//   protected static member of the local CMovieSubtitles model (R481-6, non-virtual), typed by engine/CCountedPointer.h; `*PFont` is\n"
                              "//   the header's operator* (`*Data`, Data at +0), the same load the stand-in pointer made.\n")
    else:
        if a == "00aeb6d0":
            s = one(s, "struct CParticleEmitterDatabase {\n    CEmitter* GetEmitterTemplate(long handle, bool flag);    // 0x00AE89E0 (Ego_r.pdb: second parameter bool)\n};\n"
                       "struct CEmitterDatabasePointer {                   // static CCountedPointer<CParticleEmitterDatabase>\n"
                       "    CParticleEmitterDatabase* Object;\n    SCountBlock*              Block;\n"
                       "    CParticleEmitterDatabase* operator->() const { return Object; }\n};\n"
                       "extern CEmitterDatabasePointer g_ParticleEmitterDatabase;   // 0x013D2E14\n", PE_DECL)
        else:
            s = one(s, "struct CParticleEmitterDatabase {\n    CParticleEmitter* GetEmitterTemplate(long handle, bool flag);   // 0x00AE89E0\n};\n", "")
            s = one(s, "struct CEmitterDatabasePointer {           // static CCountedPointer<CParticleEmitterDatabase>\n"
                       "    CParticleEmitterDatabase* Object;\n    SCountBlock*              Block;\n"
                       "    CParticleEmitterDatabase* operator->() const { return Object; }\n};\n"
                       "extern CEmitterDatabasePointer g_ParticleEmitterDatabase;   // 0x013D2E14\n", PE_DECL)
            s = one(s, "struct SCountBlock;\n", "")
        s = one(s, "g_ParticleEmitterDatabase->", "NParticleEngine::PEmitterDatabase->")
        s = s.rstrip("\n") + "\n" + NOTE_PE
    open(f"{B}/rows/{a}.cpp", "w", encoding="utf-8").write(s)
    if a == "009bd910":
        # R490-3: the landed test models the class and defines the stand-in global; it takes the same declaration edit, defines the PDB
        # static and points its Data word at the fixture (a derived helper reaches the protected static)
        t = open(f"{B}/orig/tests/{a}_test.cpp", encoding="utf-8").read()
        t = one(t, "class CFontBank;\nextern CFontBank* g_pSubtitleFont;                          // 0x013CA7F8\n", "class CFontBank;\n#include \"engine/CCountedPointer.h\"\n")
        t = one(t, "    void Play(float time, bool display);\n};\n",
                "    void Play(float time, bool display);\nprotected:\n    static CCountedPointer<CFontBank> PFont;                // 0x013CA7F8 (Ego_r / FableWin protected static)\npublic:\n};\n")
        t = one(t, "CFontBank* g_pSubtitleFont = (CFontBank*)g_dispRaw;\n",
                "CCountedPointer<CFontBank> CMovieSubtitles::PFont;   // NF504: the row binds the PDB static (was the stand-in g_pSubtitleFont)\n"
                "struct NF504_PFontFixture : CMovieSubtitles { static void Set(void* p) { PFont.Data = (CFontBank*)p; } };\n")
        t = one(t, "    *(void**)((unsigned char*)g_sysRaw + 0x60) = g_dispRaw;\n",
                "    *(void**)((unsigned char*)g_sysRaw + 0x60) = g_dispRaw;\n    NF504_PFontFixture::Set(g_dispRaw);\n")
        open(f"{B}/tests/{a}_test.cpp", "w", encoding="utf-8").write(t); print(a, "test written")
    print(a, "written")
open(f"{B}/rows.txt", "w").write("".join(a + "\n" for a in sys.argv[2:]))
