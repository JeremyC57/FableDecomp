#!/usr/bin/env python3
"""Verify authored candidates (byte-match + behaviour) and auto-land the wins.
Usage: python verify_and_land.py <workflow_output.json> <oracle.tsv>
       [--land] [--prune-outside-manifest] [--recheck-landed] [--qfe | --vs2003]
Env:   FABLE_ROOT, FABLE_VC71, FABLE_OBJDUMP override the Windows paths; FABLE_WINE=wine runs the
       VC7.1 tools through Wine (FABLE_VC71_LIB adds library directories, os.pathsep-separated).
       FABLE_VC71_VS2003: the genuine VS .NET 2003 toolset view (default FABLE_VC71) for `compiler: rtm-vs2003` rows.
A payload entry's optional `compiler` (the catalog's Compiler value: 'qfe4035' or 'rtm-vs2003') selects that row's toolset;
--qfe / --vs2003 force one toolset for every row and record it in the catalog entries --land writes.
       python verify_and_land.py --prune-fragment-report <report.md>
Without --land: dry-run report only. With --land: writes src/tests/catalog/oracle for wins.
A source graded toolchain_library (crawl/purity.py: a stub for VC7.1 library bytes, or for vendor code compiled from
unmodified source: `// Vendor-library:`) is never compiled or landed here: it prints LIBRARY_MATCH / LIBRARY_MISMATCH
from libsig/lib_verify.py (docs/pipeline/LIBRARY_SIGNATURES.md). A compiled row that also carries a `// Vendor-proof:`
line gets a `WARN VENDOR_PROOF_MISMATCH` line when lib_verify.py no longer proves that claim.
Candidates without an authoritative manifest function start are always rejected. The prune
flag removes already-landed outside-manifest rows from this specific authoring payload. The
report mode strictly validates and prunes a saved mid-function-fragment audit."""
import csv, json, re, struct, subprocess, os, sys
csv.field_size_limit(10**8)   # a 74 KB function (0x00CBFB7D) is a 150K-character oracle field, over csv's 128K default
from pathlib import Path

# Off Windows, an unset FABLE_ROOT means this checkout: the Windows default made `D:\Documents\FableTLC/rebuild/build/landverify`
# at the repo root of the Linux lane (WORK_ROOT is created at import).
ROOT = Path(os.environ.get("FABLE_ROOT", r"D:\Documents\FableTLC" if os.name == "nt" else str(Path(__file__).resolve().parents[2])))
VC = Path(os.environ.get("FABLE_VC71", r"D:\Tools\vc71"))
# FABLE_WINE=wine runs cl.exe/link.exe and the behaviour executables through Wine (the Linux
# lane); paths handed to the Windows tools are then spelled Z:\... (see wpath/tool_args).
WINE = os.environ.get("FABLE_WINE")
# Alternate 13.10.4035 QFE toolset (WinDDK 3790.1830 c1xx.dll+c2.dll). --qfe swaps the
# compiler binaries only; headers/libs stay RTM. See docs/pipeline/QFE4035_COMPILER_GATE.md.
QFE = Path(os.environ.get("VC71_QFE", r"D:\Tools\vc71-qfe4035"))
# Genuine VS .NET 2003 toolset view (Compiler='rtm-vs2003'; 0x00C298D0 READY.md, 2026-12-08): the RTM 13.10.3077 binaries with
# the VS .NET 2003 Vc7/include + lib (SHA-1 libsig/vs2003_include.sha1) for rows built on VC7.1's own Dinkumware headers (libpk).
# The Windows default D:\Tools\vc71 already is that install, so the default is FABLE_VC71; the Linux lane (whose FABLE_VC71
# includes the WinDDK 3790.1830 headers) sets FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003. Unlike --qfe, it swaps include and lib.
# Off Windows (Wine) there is no safe default: the lane's FABLE_VC71 carries the WinDDK headers, so use_vs2003() refuses until it is set.
VS2003 = Path(os.environ["FABLE_VC71_VS2003"]) if os.environ.get("FABLE_VC71_VS2003") else (None if WINE else VC)
TOOLSETS = ("qfe4035", "rtm-vs2003")   # the catalog's Compiler values ('' = the default FABLE_VC71)
CL_EXE = VC / "bin" / "cl.exe"   # active compiler (reset by use_qfe()/use_vs2003()/use_default())
CC_BIN = VC / "bin"             # active compiler's bin dir (for PATH)
INC_ROOT = VC                   # active toolset's include / lib root (VS2003 under use_vs2003(), else VC)
SP = ROOT / "rebuild" / "build"
WORK_ROOT = Path(os.environ.get("LANDVERIFY_WORK", SP / "landverify"))
WORK_ROOT.mkdir(parents=True, exist_ok=True)
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
sys.path.insert(0, str(Path(__file__).resolve().parent))
from artifact_layout import shard_directory
from crawl import purity
import check_portable_spellings
import reloc_identity
import standin_leaf
GENERIC_STRUCT_NAMES = {"T", "Sub", "Owner", "Slot", "Info", "Obj", "S", "Self", "This", "Inner",
                        "Foo", "Holder", "Mid", "MidObj"}

OBJDUMP = os.environ.get("FABLE_OBJDUMP", r"C:\Users\Cornelio\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin\objdump.exe")  # any binutils objdump that reads pe-i386 COFF
DS = re.compile(r"^\s*([0-9a-fA-F]+)\s+<(.+)>:$"); DB = re.compile(r"^\s*[0-9a-fA-F]+:\s+((?:[0-9a-fA-F]{2}\s+)+)")
RL = re.compile(r"^([0-9a-fA-F]{8})\s+\S+\s+.+$")

def vc71(s):
    # Agent payloads sometimes encode the five XML entities, but blanket
    # html.unescape() also rewrites valid C++ tokens such as `&empty;` to U+2205.
    # Decode only the markup entities that can actually wrap source text.
    for encoded, decoded in (("&lt;", "<"), ("&gt;", ">"), ("&quot;", '"'),
                             ("&apos;", "'"), ("&amp;", "&")):
        s = s.replace(encoded, decoded)
    s = s.replace("__thiscall", "__fastcall")
    return "\n".join(l for l in s.splitlines() if "static_assert" not in l)

# Code sections: plain `.text` COMDATs plus the `.text$yc` / `.text$yd` groups VC7.1 uses for
# dynamic initialisers of static-storage objects (`$E<n>`) and their atexit destructor thunks.
TEXTSEC_H = re.compile(r"^\s*\d+\s+\.text(?:\$\w+)?\s+")
TEXTSEC_D = re.compile(r"^Disassembly of section \.text(?:\$\w+)?:")
TEXTSEC_R = re.compile(r"^RELOCATION RECORDS FOR \[\.text(?:\$\w+)?\]:")
ANON_HASH = re.compile(r"\?A0x[0-9a-f]{8}")
def anon_norm(sym):
    return ANON_HASH.sub("?A0x", sym)
def obj_text(path, leaf):
    pr = subprocess.run([OBJDUMP,"-d","-z",str(path)],capture_output=True,text=True,check=True)
    fns,sec,cur=[],-1,None
    for line in pr.stdout.splitlines():
        if TEXTSEC_D.match(line): sec+=1;cur=None;continue   # .text and .text$yc/.text$yd (dynamic initialisers + atexit thunks)
        s=DS.match(line)
        if s:
            # COFF objdump prints basic-block labels (for example `$L779`) with
            # the same header syntax as function symbols. They are non-zero
            # offsets within the current .text contribution and must not split
            # the enclosing function, or parity sees only the prologue through
            # the first switch label. Real functions in these VC7.1 objects
            # begin at offset zero in their own .text/COMDAT contribution.
            if int(s.group(1), 16) == 0 or cur is None:
                cur={"symbol":s.group(2),"section":sec,"bytes":bytearray()};fns.append(cur)
            continue
        e=DB.match(line)
        if e and cur is not None: cur["bytes"].extend(bytes.fromhex(e.group(1)))
    if not fns: raise RuntimeError("no funcs")
    # An anonymous namespace's `?A0x<8 hex>` hash depends on the build path, so a leaf spelt with retail's hash (the PDB
    # spelling) matches the object's symbol with the hash digits treated as a wildcard.
    named=[f for f in fns if leaf and anon_norm(leaf) in anon_norm(str(f["symbol"]))]
    # A leaf that names no symbol (e.g. `class` V vs `struct` U in a mangled leaf) falls back to
    # the largest function: the bytes still gate the grade, but say so, as the symbol is a guess.
    if leaf and not named: print(f"  WARN leaf {leaf!r} matches no symbol in {Path(path).name}; graded the largest function", file=sys.stderr)
    # A function with exactly the leaf's name comes before one that only contains it: `_$E2` is no `_$E22` (0x01228F25).
    exact=[f for f in named if anon_norm(str(f["symbol"]))==anon_norm(leaf)]
    sel=max(exact or named or fns,key=lambda f:len(f["bytes"]))
    return bytes(sel["bytes"]),int(sel["section"]),str(sel["symbol"])

def funclet_pairs(obj, addr, retail, offset, built, parent=None):
    """[(offset, kind, symbol, retail target)] for the relocations of the `$L` slice an EH funclet row is graded on (the census
    worker's reading, 2026-12-14_full_census/tools/drv.py): the block and offset funclet_extractor picks, every objdump block of that
    section (objdump splits the contribution at each label), offsets relative to the slice."""
    out = subprocess.run([OBJDUMP, "-dr", "-w", str(obj)], capture_output=True, text=True).stdout
    blk, sec, lab, o = funclet_extractor(offset, len(retail), retail, parent)(obj, "")
    if built is None: built = blk   # the graded slice (what parity_of returns as the built bytes for a funclet row)
    bl = list(reloc_identity._blocks(out)); hit = [(bs, st) for bs, st, nm, ln, rel in bl if nm == lab]
    if not hit: raise RuntimeError("funclet label block not found: " + lab)
    sec0, s0 = hit[0]; pairs = []
    for bs, st, nm, ln, rel in bl:
        if bs != sec0: continue
        for ro, k, s_ in rel:
            off = ro - s0 - o
            if not (0 <= off and off + 4 <= len(retail)) or s_.startswith(reloc_identity.SKIP_PREFIXES): continue
            pairs.append((off, k, s_, reloc_identity.retail_target(int(addr, 16), off, k, retail, built)))
    return pairs

def funclet_extractor(offset, length, retail=None, parent=None):
    """Text extractor for an EH unwind funclet: VC7.1 emits a function's funclets and its
    `__ehhandler$` thunk as one separate `.text` contribution headed by a `$L<n>` label, in
    unwind-map order (the retail layout at 0x0121xxxx is the same block, so a funclet's
    oracle is `length` bytes at `offset` into that contribution). Returns the slice, its
    section, the label and the offset so parity_of can shift the relocation offsets."""
    def extract(path, leaf):
        pr = subprocess.run([OBJDUMP,"-d","-z",str(path)],capture_output=True,text=True,check=True)
        fns,sec,cur=[],-1,None
        for line in pr.stdout.splitlines():
            if TEXTSEC_D.match(line): sec+=1;cur=None;continue
            s=DS.match(line)
            if s:
                if int(s.group(1), 16) == 0 or cur is None:
                    cur={"symbol":s.group(2),"section":sec,"bytes":bytearray()};fns.append(cur)
                continue
            e=DB.match(line)
            if e and cur is not None: cur["bytes"].extend(bytes.fromhex(e.group(1)))
        cands=[f for f in fns if f["symbol"].startswith("$L") and len(f["bytes"])>=length]
        if not cands: raise RuntimeError("no funclet block")
        # A TU with several EH-framed functions (an inline base constructor emitted out of line
        # beside the parent) holds one `$L` block per function under /Gy; the parent's block is
        # the one that reproduces the oracle, so every block is tried, in section order.
        # VC7.1 orders a function's funclets by unwind state, which is not always the retail
        # address order, so when the expected offset does not reproduce the oracle look for the
        # slice anywhere in the block (relocation-masked compare), preferring the expected offset.
        if retail is not None and len(retail)==length:
            hits=[]
            for sel in cands:
                blk=bytes(sel["bytes"]); sec=int(sel["section"]); rel=obj_relocs(path,sec)
                order=[offset]+[o for o in range(0,len(blk)-length+1) if o!=offset]
                for o in order:
                    r=[x-o for x in rel if o<=x<o+length]
                    if mask(retail,r)==mask(blk[o:o+length],r): hits.append((blk[o:o+length],sec,str(sel["symbol"]),o)); break
                if hits and parent is None: return hits[0]   # no parent given: the first match, as before
            if len(hits)==1: return hits[0]
            if hits:
                # Several blocks reproduce the masked oracle (a TU that also emits an inline EH-framed function, e.g. the
                # SDK's inline ~CSalContext beside ~CSalPlatform, 0x012151C0; ruling 2026-12-20). The row's block is the
                # one its parent owns: the .text$x section associated with the parent's own function (`parent` = the
                # parent row's leaf, funclet_parent_leaf). With no owner match, the first is kept only when every hit's
                # in-slice relocation symbols agree; otherwise the choice would change the grade, so say so.
                own=coff_text_owners(path)
                mine=[h for h in hits if h[1]<len(own) and own[h[1]]==parent]
                if not mine:   # a Leaf line may give the mangled name's head only (e.g. ??0PKCDeferredBank@@, 0x012119F7), as obj_text accepts
                    mine=[h for h in hits if h[1]<len(own) and own[h[1]] and own[h[1]].startswith(parent)]
                if len(mine)==1: return mine[0]
                syms={tuple(s for ro,s in obj_reloc_syms(path,h[1]) if h[3]<=ro<h[3]+length) for h in hits}
                if len(syms)==1: return hits[0]
                raise RuntimeError(f"FUNCLET_AMBIGUOUS {len(hits)} $L blocks match and none is owned by {parent}")
        sel=cands[0]; blk=bytes(sel["bytes"]); sec=int(sel["section"])
        return blk[offset:offset+length],sec,str(sel["symbol"]),offset
    return extract

def funclet_parent_leaf(src):
    """The parent row's leaf for an EH funclet row: the `// Leaf:` line of the parent source the row #includes
    (rows carry `parent @ 0x...` and include the parent's .cpp). None when the parent source names no leaf."""
    m=re.search(r'#include\s+"(?:\.\./)*(?:rebuild/)?src/compiled/([^"]+)"', src or "")
    if not m: return None
    try: ps=(ROOT/"rebuild"/"src"/"compiled"/m.group(1)).read_text(encoding="utf-8",errors="replace")
    except OSError: return None
    lm=re.search(r"^//\s*Leaf:\s*(\S+)", ps, re.M)
    return lm.group(1) if lm else None

def coff_text_owners(path):
    """For each .text / .text$* section of a COFF object, in header order (objdump -d's order), the function that owns
    it: an associative COMDAT section (an EH function's .text$x block) maps to the section it is associated with."""
    d=Path(path).read_bytes()
    nsec,=struct.unpack_from("<H",d,2); symoff,nsym=struct.unpack_from("<II",d,8); opt,=struct.unpack_from("<H",d,16)
    strtab=symoff+nsym*18
    def sname(raw):
        if raw[:4]==b"\0\0\0\0":
            o,=struct.unpack_from("<I",raw,4); return d[strtab+o:d.index(b"\0",strtab+o)].decode("latin1")
        return raw.rstrip(b"\0").decode("latin1")
    secs=[]
    for i in range(nsec):
        n=d[20+opt+40*i:20+opt+40*i+8].rstrip(b"\0").decode("latin1")
        if n.startswith("/"): o=strtab+int(n[1:]); n=d[o:d.index(b"\0",o)].decode("latin1")
        secs.append(n)
    assoc={}; funcs={}; i=0
    while i<nsym:
        o=symoff+18*i; val,sn,typ,cls,naux=struct.unpack_from("<IhHBB",d,o+8); name=sname(d[o:o+8])
        if cls==3 and naux and 0<sn<=nsec and val==0 and name==secs[sn-1]:
            num,=struct.unpack_from("<H",d,o+18+12)
            if d[o+18+14]==5: assoc[sn]=num
        elif cls in (2,3) and 0<sn<=nsec and (typ>>4)==2 and val==0 and not name.startswith("$"):   # external or static function
            funcs.setdefault(sn,name)
        i+=1+naux
    return [funcs.get(assoc.get(k,k)) for k,n in enumerate(secs,1) if re.match(r"^\.text(?:\$\w+)?$",n)]

def obj_reloc_syms(path, sel):
    """[(offset, symbol)] of the relocations of the sel-th .text section (obj_relocs' numbering)."""
    hp=subprocess.run([OBJDUMP,"-h",str(path)],capture_output=True,text=True,check=True)
    flags=[];hl=hp.stdout.splitlines()
    for i,l in enumerate(hl):
        if TEXTSEC_H.match(l): flags.append("RELOC" in (hl[i+1] if i+1<len(hl) else ""))
    if sel>=len(flags) or not flags[sel]: return []
    bi=sum(flags[:sel+1])-1
    rp=subprocess.run([OBJDUMP,"-r",str(path)],capture_output=True,text=True,check=True)
    blocks=[];intext=False
    for l in rp.stdout.splitlines():
        if l.startswith("RELOCATION RECORDS FOR ["):
            intext=bool(TEXTSEC_R.match(l))
            if intext: blocks.append([])
            continue
        if intext:
            m=re.match(r"^([0-9a-fA-F]{8})\s+\S+\s+(\S+)",l.strip())
            if m: blocks[-1].append((int(m.group(1),16),m.group(2)))
    return blocks[bi] if bi<len(blocks) else []

def obj_relocs(path, sel):
    hp=subprocess.run([OBJDUMP,"-h",str(path)],capture_output=True,text=True,check=True)
    flags=[];hl=hp.stdout.splitlines()
    for i,l in enumerate(hl):
        if TEXTSEC_H.match(l): flags.append("RELOC" in (hl[i+1] if i+1<len(hl) else ""))
    if sel>=len(flags) or not flags[sel]: return []
    bi=sum(flags[:sel+1])-1
    rp=subprocess.run([OBJDUMP,"-r",str(path)],capture_output=True,text=True,check=True)
    blocks=[];intext=False;ts=-1
    for l in rp.stdout.splitlines():
        if l.startswith("RELOCATION RECORDS FOR ["):
            intext=bool(TEXTSEC_R.match(l))
            if intext: ts+=1;blocks.append([])
            continue
        if intext:
            m=RL.match(l.strip())
            if m: blocks[ts].append(int(m.group(1),16))
    return blocks[bi] if bi<len(blocks) else []

def mask(p,offs):
    r=bytearray(p)
    for o in offs:
        for i in range(o,min(o+4,len(r))): r[i]=0
    return bytes(r)

def use_qfe():
    """Switch the parity compiler to the 13.10.4035 QFE toolset. Fails loudly if absent."""
    global CL_EXE, CC_BIN
    clexe = QFE / "bin" / "cl.exe"
    if not clexe.exists():
        raise FileNotFoundError(
            f"QFE-4035 toolset not found: {clexe}\nInstall the 13.10.4035 compiler "
            f"(c1xx.dll+c2.dll+cl.exe from WinDDK 3790.1830) there, or set $VC71_QFE. "
            f"See docs/pipeline/QFE4035_COMPILER_GATE.md")
    CL_EXE, CC_BIN = clexe, QFE / "bin"

def use_vs2003():
    """Switch to the genuine VS .NET 2003 toolset view: its cl.exe, include and lib. Fails loudly if absent."""
    global CL_EXE, CC_BIN, INC_ROOT
    if VS2003 is None:
        raise FileNotFoundError("VS 2003 toolset view not set: export FABLE_VC71_VS2003 (the Wine lane's FABLE_VC71 has the WinDDK headers)")
    clexe = VS2003 / "bin" / "cl.exe"
    if not clexe.exists() or not (VS2003 / "include" / "vector").exists():
        raise FileNotFoundError(
            f"VS 2003 toolset view not found: {VS2003} (needs bin/cl.exe and include/vector)\nPoint $FABLE_VC71_VS2003 at RTM "
            f"13.10.3077 bin + the VS .NET 2003 Vc7/include (SHA-1 tools/decomp_pipeline/libsig/vs2003_include.sha1) + lib.")
    CL_EXE, CC_BIN, INC_ROOT = clexe, VS2003 / "bin", VS2003

def use_default():
    """Back to the default parity compiler (FABLE_VC71)."""
    global CL_EXE, CC_BIN, INC_ROOT
    CL_EXE, CC_BIN, INC_ROOT = VC / "bin" / "cl.exe", VC / "bin", VC

def use_toolset(name):
    """Select the parity toolset for a catalog `Compiler` value ('' or None = the default FABLE_VC71)."""
    use_default()
    if name == "qfe4035": use_qfe()
    elif name == "rtm-vs2003": use_vs2003()
    elif name: raise ValueError(f"unknown Compiler value {name!r} (known: {', '.join(TOOLSETS)})")

def toolset_env(e):
    """`e` for the active toolset (use_vs2003): its include directory in place of FABLE_VC71's, and its lib directory ahead of
    FABLE_VC71's (the VS 2003 libs must come first, the lane's stay as a fallback). `e` itself for the default and QFE toolsets."""
    if INC_ROOT == VC: return e
    e2 = dict(e)
    for k, sub, keep in (("INCLUDE", "include", False), ("LIB", "lib", True)):
        old, new = wpath(VC / sub), wpath(INC_ROOT / sub)
        e2[k] = ";".join((new + ";" + x if keep else new) if x == old else x for x in e2.get(k, "").split(";"))
    return e2

def wpath(p):
    """A path as the VC7.1 tools must see it: unchanged on Windows, Z:\\... under Wine."""
    s = str(p)
    if WINE and s.startswith("/"):
        return "Z:" + s.replace("/", "\\")
    return s

def tool_args(args):
    """Translate the path-bearing arguments of a cl.exe/link.exe command for the Wine lane.
    Switches (/O2, /nologo, /GS ...) never contain a second slash; Unix paths always do."""
    if not WINE:
        return list(args)
    out = []
    for a in args:
        for pre in ("/Fo", "/Fe", "/Fa", "/out:"):
            if a.startswith(pre) and a[len(pre):].startswith("/"):
                a = pre + wpath(a[len(pre):]); break
        else:
            if a.startswith("/") and "/" in a[1:]:
                a = wpath(a)
        out.append(a)
    return out

def run_tool(exe, args, e):
    cmd = ([WINE] if WINE else []) + [str(exe)] + tool_args(args)
    return subprocess.run(cmd, capture_output=True, text=True, errors="replace", env=e)

def env():
    e=dict(os.environ)
    # FABLE_HDR_OVERLAY (optional, os.pathsep-separated): directories searched before rebuild/include, so a chunk agent can
    # grade a row against a corrected copy of an engine header (e.g. <ws>/hdr/engine/CFoo.h) before the coordinator lands it.
    # A repo header that includes the corrected one still resolves the repo copy (MSVC searches the including file's own
    # directory first): put that includer in the overlay too.
    ov=[Path(x) for x in os.environ.get("FABLE_HDR_OVERLAY","").split(os.pathsep) if x]
    inc=[VC/"include"]+ov+[ROOT/"rebuild"/"include"]
    lib=[VC/"lib"]+[Path(x) for x in os.environ.get("FABLE_VC71_LIB","").split(os.pathsep) if x]
    if WINE:
        e["INCLUDE"]=";".join(wpath(x) for x in inc); e["LIB"]=";".join(wpath(x) for x in lib)
        e.setdefault("WINEDEBUG","-all")
        return e
    e["PATH"]=str(CC_BIN)+";"+str(VC/"bin")+";"+e["PATH"]
    e["INCLUDE"]=";".join(str(x) for x in inc);e["LIB"]=";".join(str(x) for x in lib);return e

def cl(args,e): return run_tool(CL_EXE, args, toolset_env(e))

# Shared-header policy (CLAUDE.md "Shared headers"; widened 2026-11-20 with the owner's approval): a row may not define its own
# model of a class that has a shared header. A definition is `class|struct Name [: bases] {` in the row text with comments and
# string literals removed; the header is engine/<Name>.h or libpk/<Name>.h in FABLE_HDR_OVERLAY (so a set that adds a new header
# is checked against it before landing) or in rebuild/include. Including that header does NOT exempt a row that still defines the
# class: string literals are gone when the includes are read, so only the <engine/X.h> form would, and no row should use it for
# that. Keep it so (measured 2026-12-24: 1,230 landed rows include the header with quotes and define the class all the same).
# Known false report: `class Outer::Inner {` counts as a definition of Outer (27 landed rows).
_DEF_RE = re.compile(r"\b(?:class|struct)\s+([A-Za-z_]\w*)\s*(?::[^{;()]*)?\{")
_INC_RE = re.compile(r'#\s*include\s*[<"]([^">]+)[">]')
SHARED_HEADER_DIRS = ("engine", "libpk")

def _strip_comments_and_strings(t):
    t = re.sub(r"/\*.*?\*/", " ", t, flags=re.S)
    t = re.sub(r"//[^\n]*", "", t)
    return re.sub(r'"(?:\\.|[^"\\\n])*"', '""', t)

def shared_header_roots():
    return [Path(x) for x in os.environ.get("FABLE_HDR_OVERLAY", "").split(os.pathsep) if x] + [ROOT / "rebuild" / "include"]

def shared_header_redefinitions(src, roots=None):
    """[(class name, 'engine/X.h' | 'libpk/X.h')] for each class the source defines locally although a shared header exists."""
    roots = shared_header_roots() if roots is None else roots
    t = _strip_comments_and_strings(src); incs = set(_INC_RE.findall(t)); out = []
    for m in _DEF_RE.finditer(t):
        sn = m.group(1)
        for d in SHARED_HEADER_DIRS:
            rel = f"{d}/{sn}.h"
            if any((r / rel).exists() for r in roots):
                if rel not in incs and (sn, rel) not in out: out.append((sn, rel))
                break
        else:
            # NPlayerGui's drawer classes live in engine/NPlayerGui_<Class>.h (no engine/<Class>.h): RHP17-3, HP18's count.
            rel = f"engine/NPlayerGui_{sn}.h"
            if any((r / rel).exists() for r in roots) and rel not in incs and (sn, rel) not in out: out.append((sn, rel))
    return out

def sanitize(s): return re.sub(r"[^A-Za-z0-9]","",s)

def make_base(module, leaf, addr):
    """Generate a Windows-safe, address-unique candidate basename.

    Some STL/template module names are hundreds of characters after
    sanitization. NTFS path components are capped at 255 chars, so cap the
    descriptive portion and rely on the address suffix for uniqueness.
    """
    m = sanitize(module or "_global")
    l = sanitize(leaf or "function")
    base = f"{m[:80]}_{l[:48]}_{addr}"
    return base[:180]

def cataloged_addresses(catp):
    if not catp.exists():
        return set()
    return {m.group(1).lower() for m in re.finditer(r"Address\s*=\s*'([0-9a-fA-F]{8})'", catp.read_text(encoding="utf-8"))}

def insert_catalog_entries(text, entries):
    """Append generated blocks to $catalog without touching later arrays."""
    catalog_start = text.index("$catalog = @(")
    close = text.index("\n)", catalog_start)
    return text[:close] + "\n" + "\n".join(entries) + text[close:]

def manifest_addresses():
    path = ROOT / "rebuild" / "manifest" / "functions.tsv"
    rows = list(csv.DictReader(open(path, encoding="utf-8-sig"), delimiter="\t"))
    check_manifest_intact(rows)
    return {
        row["address"].lower().replace("0x", "")
        for row in rows
        if row.get("address")
    }

def check_manifest_intact(rows):
    """Refuse to run against a manifest that lost its merged `_gapscan` starts.

    `tools/bootstrap_rebuild_tree.py` rebuilds functions.tsv from the Ghidra exports, and the
    7,529 xref-confirmed starts merged by `crawl/manifest_add_gaps.py` are NOT reproducible
    from those -- so a regeneration silently drops them (57,097 -> 49,568 rows). The failure
    is silent and wrong rather than loud: candidates at perfectly good addresses get rejected
    as OUTSIDE_MANIFEST and their work is thrown away.

    The invariant is self-updating: if any LANDED source is a gapscan reconstruction, the
    manifest must still carry `_gapscan` rows.
    """
    if any(row.get("module") == "_gapscan" for row in rows):
        return
    catalog = ROOT / "rebuild" / "build_candidates.ps1"
    if not catalog.exists() or "gapscan_sub" not in catalog.read_text(encoding="utf-8"):
        return
    raise SystemExit(
        "MANIFEST REGRESSED: rebuild/manifest/functions.tsv has no `_gapscan` rows, but the\n"
        "catalog contains landed gapscan reconstructions. Something regenerated the manifest\n"
        "from the Ghidra exports and dropped the merged function starts, so this run would\n"
        "reject valid candidates as OUTSIDE_MANIFEST.\n"
        "Recover with:  git checkout HEAD -- rebuild/manifest/functions.tsv\n"
        "or re-merge:   python tools/decomp_pipeline/crawl/manifest_add_gaps.py --write")

def prune_catalog_blocks(text, addresses):
    """Remove simple top-level catalog object blocks for the specified addresses."""
    lines = text.splitlines(keepends=True)
    output = []
    removed = 0
    index = 0
    while index < len(lines):
        if "[pscustomobject]@{" not in lines[index]:
            output.append(lines[index])
            index += 1
            continue
        block = [lines[index]]
        index += 1
        while index < len(lines):
            block.append(lines[index])
            index += 1
            if re.match(r"^\s*}\s*,?\s*$", block[-1]):
                break
        match = re.search(r"Address\s*=\s*'([0-9a-fA-F]{8})'", "".join(block))
        if match and match.group(1).lower() in addresses:
            removed += 1
        else:
            output.extend(block)
    return "".join(output), removed

def prune_outside_manifest(addresses, catp):
    """Undo candidates from one authoring payload that lack a catalog function start."""
    addresses = {address.lower().replace("0x", "") for address in addresses}
    if not addresses:
        return
    catalog, removed_blocks = prune_catalog_blocks(catp.read_text(encoding="utf-8"), addresses)
    catp.write_text(catalog, encoding="utf-8")

    oracle_path = ROOT / "rebuild" / "oracles" / "auto-re-candidates.tsv"
    oracle_rows = list(csv.DictReader(open(oracle_path, encoding="utf-8-sig"), delimiter="\t"))
    kept = [row for row in oracle_rows if row["address"].lower().replace("0x", "") not in addresses]
    with open(oracle_path, "w", encoding="utf-8", newline="") as stream:
        writer = csv.DictWriter(
            stream,
            delimiter="\t",
            fieldnames=["address", "name", "length", "bytes"],
            lineterminator="\n",
        )
        writer.writeheader()
        writer.writerows(kept)

    removed_files = 0
    for address in addresses:
        patterns = (
            (ROOT / "rebuild" / "src" / "compiled", f"*_{address}.cpp"),
            (ROOT / "rebuild" / "tests", f"*_{address}_test.cpp"),
        )
        for directory, pattern in patterns:
            for path in directory.rglob(pattern):
                path.unlink()
                removed_files += 1
    print(
        f"PRUNED OUTSIDE_MANIFEST addresses={len(addresses)} "
        f"catalog_blocks={removed_blocks} files={removed_files}"
    )

def prune_fragment_report(report_path, catp):
    """Prune the addresses listed in a mid-function-fragment Markdown report.

    This is deliberately strict: a stale report must not be able to remove a function that
    has since become an authoritative manifest start, or an address no longer in the catalog.
    """
    report = report_path.read_text(encoding="utf-8")
    addresses = {
        match.group(1).lower()
        for match in re.finditer(r"^\|\s*([0-9a-fA-F]{8})\s*\|", report, re.MULTILINE)
    }
    if not addresses:
        raise SystemExit(f"no fragment addresses found in {report_path}")

    manifest = manifest_addresses()
    now_authoritative = sorted(addresses & manifest)
    if now_authoritative:
        raise SystemExit(
            "REFUSING PRUNE: report contains authoritative manifest starts: "
            + ", ".join(now_authoritative[:10])
        )

    cataloged = cataloged_addresses(catp)
    missing = sorted(addresses - cataloged)
    if missing:
        raise SystemExit(
            "REFUSING PRUNE: report contains addresses absent from the catalog: "
            + ", ".join(missing[:10])
        )

    print(
        f"FRAGMENT REPORT OK addresses={len(addresses)} "
        "authoritative=0 missing_from_catalog=0"
    )
    prune_outside_manifest(addresses, catp)

BASE_FLAGS=["/O2","/Oy","/W3"]
# Extra flag variants tried when the base flags miss. Retail Fable.exe was built
# by VC7.1 QFE 4035, whose /GS stack-cookie and /Oa (assume-no-aliasing) codegen
# differ from our RTM 3077. Several functions only reach byte-parity with these;
# BASE_FLAGS is always tried first so a win here can only upgrade a DIFFER, never
# regress an existing match. The winning extra flags are recorded per-catalog-entry
# (CompilerFlags) so the real build reproduces the exact retail bytes.
EXTRA_FLAGSETS=[[], ["/GS"], ["/Oa"], ["/GS","/Oa"], ["/EHsc"]]   # /EHsc: a few retail modules (0x00C09000..) carry fs:[0] EH frames
# Row objects define use_ansi.h's include guard (owner, 2026-11-26; NF461, NF468). Under the lane's /ML, VC7.1's
# <new> -> <exception> -> <xstddef> -> yvals.h -> use_ansi.h writes /DEFAULTLIB:"libcp" into every row object that reaches it;
# retail was /MD (MSVCP71), so that directive is a lane artefact. The define removes it and changes nothing else: NF468 compiled
# 57,159 of the 57,160 landed rows both ways (0x00A7A5E0 does not compile at HEAD): 12,441 differ only by that .drectve token,
# 44,713 are identical, the 5 /Zi rows differ
# only in debug sections (as two plain compiles do), grades never change. Row compiles only (parity_of): the /Od behaviour tests
# keep libcp, which a test that calls new(std::nothrow) needs at link (0x00CAE9B0); a /MD or /MT row keeps the msvcprt /
# libcpmt directive the header picks for it.
ROW_DEFINES=["/D_USE_ANSI_CPP"]
def row_defines(flags):
    return [] if any(f in ("/MD","/MDd","/MT","/MTd") for f in flags) else list(ROW_DEFINES)

def library_proof(addr, src):
    """LIBRARY_MATCH / LIBRARY_MISMATCH for a toolchain_library stub (tools/decomp_pipeline/libsig/lib_verify.py:
    re-extract the library member, mask its relocations, compare with Fable.exe at FABLE_EXE)."""
    try:
        sys.path.insert(0, str(Path(__file__).resolve().parent / "libsig"))
        import lib_verify
        claim = lib_verify.parse_claim(src)
        if not claim:
            return "LIBRARY_MISMATCH", "no Toolchain-library / Vendor-library claim line"
        if claim["address"] != int(addr, 16):
            return "LIBRARY_MISMATCH", f"claim names 0x{claim['address']:08X}, row is {addr}"
        if not os.environ.get("FABLE_EXE"):
            return "LIBRARY_UNVERIFIED", "FABLE_EXE unset (lib_verify.py needs the retail exe)"
        ok, why = lib_verify.verify(claim)
        return ("LIBRARY_MATCH" if ok else "LIBRARY_MISMATCH"), why
    except Exception as ex:   # a missing library directory or exe is a failed proof, never a pass
        return "LIBRARY_UNVERIFIED", f"{type(ex).__name__}: {ex}"

def parity_of(srctext, addr, leaf, retail, work, e, extra=(), base_flags=None, text_extractor=None):
    """Compile one TU and grade its .text against the retail oracle bytes.

    Returns (status, built_bytes, section). Status is MATCH / RELOCATION_MATCH /
    DIFFER(NvM) / SRC_FAIL / OBJDUMP_ERR. Module-level so retype_landed.py and the
    jump-table lander can reuse it; `text_extractor` swaps obj_text for the raw-COFF
    reader when a function embeds a jump table."""
    flags = list(BASE_FLAGS if base_flags is None else base_flags)
    extract = text_extractor or obj_text
    sp=work/f"{addr}.cpp"; sp.write_text(srctext,encoding="utf-8")
    obj=work/f"{addr}.obj"; obj.unlink(missing_ok=True)
    cp=cl(["/nologo","/c"]+flags+list(extra)+row_defines(flags+list(extra))+[f"/Fo{obj}",str(sp)],e)
    if cp.returncode or not obj.exists(): return "SRC_FAIL",None,None
    try:
        res=extract(obj,leaf); built,sec=res[0],res[1]; roff=res[3] if len(res)>3 else 0
    except Exception: return "OBJDUMP_ERR",None,None
    # LANDVERIFY_STRICT_LEAF=1 (option S units; NF376 pilot, NF379): one object serves several catalog addresses, so obj_text's
    # largest-function fallback, or a leaf that is a substring of a TU-mate's symbol, would grade the wrong function. The graded symbol
    # must BE the leaf (an anonymous-namespace leaf `...@?A0x` is a prefix: its hash depends on the build path). Scoped to the grade:
    # obj_text's other callers (land_scripted, pk_all, reloc_identity) keep their behaviour; funclet slices (text_extractor) are exempt.
    if os.environ.get("LANDVERIFY_STRICT_LEAF")=="1" and text_extractor is None and leaf:
        gsym=str(res[2]) if len(res)>2 else ""
        if anon_norm(gsym)!=anon_norm(leaf) and not (leaf.endswith("?A0x") and gsym.startswith(leaf)):
            return f"LEAF_MISMATCH({gsym[:60]})",None,None
    rel=[r-roff for r in obj_relocs(obj,sec) if r>=roff]
    if retail==built: return "MATCH",built,sec
    if mask(retail,rel)==mask(built,rel): return "RELOCATION_MATCH",built,sec
    return f"DIFFER({len(built)}v{len(retail)})",built,sec

def behaviour_of(test_text, addr, patt, work, e, sobj=None):
    """Compile+link+run the behaviour test. PASS / FAIL / TCC_FAIL / LINK_FAIL.

    Tries a self-contained test link first, then falls back to linking the source
    object (`sobj`, the last parity_of() compile) with the test object."""
    tp=work/f"{addr}.test.cpp"; tp.write_text(test_text,encoding="utf-8")
    tobj=work/f"{addr}.t.obj"; exe=work/f"{addr}.exe"; tobj.unlink(missing_ok=True); exe.unlink(missing_ok=True)
    tc=cl(["/nologo","/c","/Od","/W3",f"/Fo{tobj}",str(tp)],e)
    if tc.returncode!=0 or not tobj.exists():
        return "TCC_FAIL"
    def _run_exe():
        rn=subprocess.run(([WINE] if WINE else [])+[str(exe)],capture_output=True,text=True,errors="replace",env=e)
        ok=rn.returncode==0 and re.search(re.escape(patt),rn.stdout or "")
        if not ok:  # diagnosis only, on stderr: what the failing test itself said (the verdict does not use it)
            cut=lambda s: s if len(s)<=1500 else s[:1000]+" [...] "+s[-500:]
            print(f"  TEST OUTPUT {addr}: exit code {rn.returncode}, wanted {ascii(patt)}, stdout {ascii(cut(rn.stdout or ''))}, stderr {ascii(cut(rn.stderr or ''))}", file=sys.stderr)
        return "PASS" if ok else "FAIL"
    lk=run_tool(VC/"bin"/"link.exe",["/nologo",f"/out:{exe}",str(tobj)],toolset_env(e))
    if lk.returncode==0 and exe.exists():
        return _run_exe()
    if sobj is not None and Path(sobj).exists():
        exe.unlink(missing_ok=True)
        lk2=run_tool(VC/"bin"/"link.exe",["/nologo",f"/out:{exe}",str(sobj),str(tobj)],toolset_env(e))
        if lk2.returncode==0 and exe.exists():
            return _run_exe()
    return "LINK_FAIL"

def main():
    catp = ROOT/"rebuild"/"build_candidates.ps1"
    if "--prune-fragment-report" in sys.argv:
        index = sys.argv.index("--prune-fragment-report")
        try:
            report_path = Path(sys.argv[index + 1])
        except IndexError:
            raise SystemExit("--prune-fragment-report requires a Markdown report path")
        prune_fragment_report(report_path, catp)
        return
    outf=Path(sys.argv[1]); oraclef=Path(sys.argv[2]); land="--land" in sys.argv
    prune="--prune-outside-manifest" in sys.argv
    qfe="--qfe" in sys.argv
    vs2003="--vs2003" in sys.argv
    if qfe and vs2003: raise SystemExit("--qfe and --vs2003 exclude each other")
    forced="qfe4035" if qfe else ("rtm-vs2003" if vs2003 else None)   # one toolset for every row; else each entry's `compiler`
    recheck="--recheck-landed" in sys.argv   # dry-run already-landed rows again (lane control)
    if qfe:
        use_qfe(); print(f"[toolset] QFE-4035 compiler: {CL_EXE}")
    if vs2003:
        use_vs2003(); print(f"[toolset] VS 2003 view: {VS2003}")
    active=forced or ""
    data=json.loads(outf.read_text(encoding="utf-8"))["result"]["authored"]
    oracle_rows=list(csv.DictReader(open(oraclef,encoding="utf-8-sig"),delimiter="\t"))
    required_oracle_fields={"address", "name", "length", "bytes"}
    missing_fields=required_oracle_fields-set(oracle_rows[0] if oracle_rows else ())
    if missing_fields:
        raise SystemExit(
            "oracle TSV is missing required columns: " + ", ".join(sorted(missing_fields))
        )
    malformed=[]
    for row in oracle_rows:
        address=row["address"].lower().replace("0x", "")
        try:
            payload=bytes.fromhex(row["bytes"])
            declared_length=int(row["length"])
        except (TypeError, ValueError):
            malformed.append(address or "<blank>")
            continue
        if len(payload) != declared_length:
            malformed.append(address or "<blank>")
    if malformed:
        raise SystemExit("oracle TSV has malformed rows: " + ", ".join(malformed[:10]))
    orc={r["address"].lower():r for r in oracle_rows}
    e=env(); wins=[]
    # Retail is not uniformly /O2: some TUs shipped unoptimised, which shows up as
    # frame-pointer bodies (`push ebp; mov ebp,esp; ...`). 396 of the un-landed bodies
    # <=64 bytes have that shape, so the sweep has to be able to turn optimisation OFF.
    PRAGMAS=["", '#pragma optimize("s",on)', '#pragma optimize("t",on)',
             '#pragma optimize("g",on)', '#pragma optimize("",off)']
    known_manifest = manifest_addresses()
    outside_manifest = {
        c["address"].lower().replace("0x", "")
        for c in data
        if c["address"].lower().replace("0x", "") not in known_manifest
    }
    if prune:
        prune_outside_manifest(outside_manifest, catp)
    landed_addrs = cataloged_addresses(catp)
    print(f"{'addr':10} {'parity':16} {'behav':6} name")
    for c in data:
        addr=c["address"].lower().replace("0x","")
        name=c.get("name") or (orc.get(addr,{}).get("name")) or f"sub_{addr}"
        # An explicit `leaf` picks the object symbol (substring of the mangled name) when the
        # display leaf cannot: a `~Class` destructor is `??1Class@@...` in the object, so a TU
        # that also emits a larger `??_G`/vector-destructor-iterator body would be mis-selected.
        leaf=c.get("leaf") or name.rsplit("::",1)[-1]
        if addr in outside_manifest:
            print(f"{addr:10} {'OUTSIDE_MANIFEST':16} {'-':6} {name}")
            continue
        if addr in landed_addrs and not recheck: continue  # skip already-landed
        o=orc.get(addr)
        if not o: print(f"{addr:10} {'NO_ORACLE':16} {'-':6} {name}"); continue
        work=shard_directory(WORK_ROOT, addr, leaf=True); work.mkdir(parents=True, exist_ok=True)
        src0=vc71(c["source_cpp"]); tst=vc71(c["test_cpp"]); patt=c["pass_pattern"]; mod=c.get("module","_global")
        # Per-row toolset (the catalog's Compiler value, carried by recheck.py as `compiler`), unless --qfe / --vs2003 forces one.
        want=forced or (c.get("compiler") or "")
        if want!=active:
            try: use_toolset(want)
            except (FileNotFoundError, ValueError) as ex:
                use_toolset(active); print(f"{addr:10} {'NO_TOOLSET':16} {'-':6} {name}  {str(ex).splitlines()[0]}"); continue
            active=want
        # Grade toolchain_library: a documentation stub for bytes the linker copies from a VC7.1 library member
        # (no body to compile). Re-prove it from the library instead and never land it from a payload.
        if purity.classify(src0) == "toolchain_library":
            st, why = library_proof(addr, src0)
            print(f"{addr:10} {st:16} {'-':6} {name}  {why}")
            continue
        # Purity gate: hand-written machine code is an oracle, not a reconstruction (CONTRIBUTING.md).
        if not purity.is_genuine(src0):
            print(f"{addr:10} {'NOT_GENUINE':16} {'-':6} {name}"); continue
        # Portability gate (owner, 2026-11-08): MSVC's `__forceinline` is spelled FABLE_FORCEINLINE (fable_compiler.h).
        bare_fi=check_portable_spellings.bare_forceinline_lines(src0)+check_portable_spellings.bare_forceinline_lines(tst)
        if bare_fi:
            print(f"{addr:10} {'NOT_PORTABLE':16} {'-':6} {name}  bare __forceinline (use FABLE_FORCEINLINE)"); continue
        # Shared-header policy: warn when a candidate redeclares a class that already has an
        # engine header, or models `this` with a throwaway struct name. LANDVERIFY_STRICT_HEADERS=1
        # turns the warnings into rejections.
        hdr_warn=[]
        for sn, rel in shared_header_redefinitions(src0):
            hdr_warn.append(f"SHARED_HEADER_AVAILABLE {sn} ({rel})")
        for sm in re.finditer(r"\b(?:struct|class)\s+([A-Za-z_]\w*)\s*\{", src0):
            sn=sm.group(1)
            if sn in GENERIC_STRUCT_NAMES and (ROOT/"rebuild"/"include"/"engine"/f"{mod}.h").exists():
                hdr_warn.append(f"GENERIC_STRUCT module={mod} (use engine/{mod}.h)")
        for w_ in hdr_warn: print(f"{addr:10} WARN {w_}")
        if hdr_warn and os.environ.get("LANDVERIFY_STRICT_HEADERS")=="1" and os.environ.get("LANDVERIFY_CLEANUP_DIR"):
            # owner cleanup exception (EXTRA_RULES 2026-12-21): the exact (address, class) pairs of the kit's LOCAL_MODEL_CLEANUP.tsv,
            # through the one implementation the gate's step 1e uses (kit/hdr_gate.py). Every other warning still refuses the row.
            kd_=str(ROOT/"tools"/"decomp_pipeline"/"linux_lane"/"lane_tools"/"coordinator"/"kit")
            if kd_ not in sys.path: sys.path.insert(0,kd_)
            import hdr_gate as HG_
            pr_=HG_.cleanup_pairs(os.environ["LANDVERIFY_CLEANUP_DIR"]); a_=addr.lower().replace("0x","")
            for w_ in [w for w in hdr_warn if HG_.cleanup_exception(w,a_,pr_)]:
                hdr_warn.remove(w_); print(f"{addr:10} CLEANUP_EXCEPTION {w_}")
        if hdr_warn and os.environ.get("LANDVERIFY_STRICT_HEADERS")=="1":
            print(f"{addr:10} {'HEADER_POLICY':16} {'-':6} {name}"); continue
        retail=bytes.fromhex(o["bytes"])
        # Optional per-entry extras: `flags` (known-good extra compiler flags, e.g. the parent's
        # /EHsc for a funclet) and `funclet_offset` (this entry is an EH unwind funclet of the
        # TU's function: compare `len(retail)` bytes at that offset of the `$L` block).
        pre=list(c.get("flags") or [])
        fparent=funclet_parent_leaf(src0) if c.get("funclet_offset") is not None else None
        ext=funclet_extractor(int(c["funclet_offset"]), len(retail), retail, fparent) if c.get("funclet_offset") is not None else None
        # try base source/flags, then a pragma x extra-flag sweep (permuter integrated).
        src=src0; winflags=pre; st,_,_=parity_of(src, addr, leaf, retail, work, e, extra=pre, text_extractor=ext)
        # a strict-leaf miss (LANDVERIFY_STRICT_LEAF=1) is the source's naming, not its flags: no pragma / flag sweep
        if not st.startswith(("MATCH","RELOCATION","LEAF_MISMATCH")):
            done=False
            # a retail body that opens with the EH prologue (push -1 ; push handler) can only match
            # under /EHsc: try that flag set first instead of last (saves ~20 compiles per row).
            sweep=list(EXTRA_FLAGSETS)
            if retail[:3]==b"\x6a\xff\x68" and ["/EHsc"] in sweep: sweep.remove(["/EHsc"]); sweep.insert(0,["/EHsc"])
            for xf in sweep:
                for P in PRAGMAS:
                    if not xf and not P: continue  # already tried base above
                    cand=(P+"\n"+src0) if P else src0
                    st2,_,_=parity_of(cand, addr, leaf, retail, work, e, extra=pre+xf, text_extractor=ext)
                    if st2.startswith(("MATCH","RELOCATION")):
                        src=cand; winflags=pre+xf
                        tag=(P.split('(')[1].split(',')[0] if P else "")
                        if xf: tag=(tag+" "+" ".join(xf)).strip()
                        st=st2+(f"[{tag}]" if tag else ""); done=True; break
                if done: break
        # recompile the winning (src, winflags) last so sobj holds the winning object
        built_final=None
        if st.startswith(("MATCH","RELOCATION")):
            _,built_final,_=parity_of(src, addr, leaf, retail, work, e, extra=winflags, text_extractor=ext)
        sobj=work/f"{addr}.obj"  # source object from the last parity_of(src) compile
        # Relocation-target identity: a RELOCATION_MATCH masks call/global operands, so the
        # source may still name the wrong callee, global or float pool (see reloc_identity.py).
        # In-row inconsistencies reject; catalog conflicts and label disagreements warn
        # (LANDVERIFY_STRICT_RELOCS=1 rejects those too). Funclet slices are not checked.
        relpairs=[]
        if st.startswith(("MATCH","RELOCATION")) and ext is None:
            try: relh,relw,relpairs=reloc_identity.check(ROOT, OBJDUMP, sobj, leaf, addr, retail, built=built_final)
            except Exception as ex: relh,relw=[],[f"RELOC_CHECK_ERROR: {ex}"]
            for w_ in relw: print(f"{addr:10} WARN {w_}")
            for h_ in relh: print(f"{addr:10} {h_}")
            if relh or (relw and os.environ.get("LANDVERIFY_STRICT_RELOCS")=="1"):
                print(f"{addr:10} {'RELOC_IDENTITY':16} {'-':6} {name}"); continue
        # A3.4 (advisor 2026-12-15): an EH funclet's pairs are read from its graded `$L` slice (check() is skipped there), so the table
        # records them too; and a pair whose external, non-placeholder symbol the table binds at another target holds the row
        # (retail has no ICF: one of the two bindings is wrong; per-TU / internal / stand-in symbols are recorded and flagged).
        if st.startswith(("MATCH","RELOCATION")) and ext is not None:
            try: relpairs=funclet_pairs(sobj, addr, retail, int(c["funclet_offset"]), built_final, fparent)
            except Exception as ex: print(f"{addr:10} WARN RELOC_FUNCLET_PAIRS: {ex}"); relpairs=[]
        if st.startswith(("MATCH","RELOCATION")):
            sec_=[(p_[2],p_[3]) for p_ in relpairs if reloc_identity.second_target(ROOT,p_[2],p_[3],sobj)=="refuse"]
            for s_,t_ in sec_: print(f"{addr:10} RELOC_SECOND_TARGET: {s_} -> {t_:08x}; the table binds it at {', '.join('%08x' % x for x in sorted(reloc_identity.bindings_targets(ROOT)[s_]))}")
            if sec_: print(f"{addr:10} {'RELOC_SECOND_TARGET':16} {'-':6} {name}"); continue
        # LITERAL_DIFF (non-blocking, NF388 2026-11-24): a string literal is a relocation operand, so a row that passes the wrong
        # text still grades RELOCATION_MATCH (0x00B1AE00 returned "Bounding Sphere" where retail pushes 0x0129F5E8 "CPSCLight").
        # Compare each string the object defines at a relocation of the graded function with the retail bytes the paired retail
        # instruction names (reloc_identity.literal_check). Printed on its own, never through relw: LANDVERIFY_STRICT_RELOCS
        # must not start rejecting on it before the audit's findings are fixed.
        if st.startswith(("MATCH","RELOCATION")) and ext is None:
            exe_=os.environ.get("FABLE_EXE","")
            try:
                lits_=reloc_identity.literal_check(OBJDUMP, sobj, leaf, addr, retail, exe_, built=built_final) if exe_ and Path(exe_).exists() else "noexe"
                if lits_=="noexe":
                    # only worth a line when the function relocates a string the object defines
                    if any(s_.startswith(("??_C@","$SG")) for _o,_k,s_ in (reloc_identity.function_relocs(OBJDUMP, sobj, leaf, len(retail)) or [])):
                        print(f"{addr:10} WARN LITERAL_UNCHECKED FABLE_EXE unset (the literal check reads the retail image)")
                else:
                    for off_,k_,sym_,ob_,rb_,eq_,va_,wide_ in (lits_ or []):
                        if eq_: continue
                        rs_=reloc_identity.retail_string(exe_,va_,wide_)
                        print(f"{addr:10} WARN LITERAL_DIFF +{off_:x} {sym_}: object {reloc_identity.literal_text(ob_,wide_)}, "
                              f"retail 0x{va_:08X} {rs_ if rs_ is not None else 'UNMAPPED'}")
            except Exception as ex: print(f"{addr:10} WARN LITERAL_CHECK_ERROR {type(ex).__name__}: {ex}")
        # STANDIN_LEAF (non-blocking): the graded symbol is a stand-in, not the catalog function's name (standin_leaf.py).
        if st.startswith(("MATCH","RELOCATION")) and ext is None:
            try:
                import contextlib, io
                with contextlib.redirect_stderr(io.StringIO()): gsym=obj_text(sobj, leaf)[2]   # the leaf WARN is printed already
                why_=standin_leaf.standin(gsym, o.get("name") or (mod+"::"+name if mod!="_global" else name))
                if why_: print(f"{addr:10} WARN STANDIN_LEAF {why_}")
            except Exception as ex: print(f"{addr:10} WARN STANDIN_CHECK_ERROR {type(ex).__name__}: {ex}")
        beh=behaviour_of(tst, addr, patt, work, e, sobj)
        if "// Vendor-proof:" in src0:   # provenance line of a hand-written vendor row (keep, label as library)
            vst, vwhy = library_proof(addr, src0)
            if vst != "LIBRARY_MATCH": print(f"{addr:10} WARN VENDOR_PROOF_{vst.split('_',1)[1]} {vwhy}")
        print(f"{addr:10} {st:16} {beh:6} {name}")
        if st.startswith(("MATCH","RELOCATION_MATCH")) and beh=="PASS":
            base=make_base(mod, name.rsplit("::",1)[-1], addr)   # file names use the display leaf, not the symbol selector
            wins.append({"addr":addr,"name":name,"leaf":leaf,"module":mod,"status":st,"pass":patt,"base":base,
                         "src":src,"test":tst,"oracle_row":o,"flags":list(winflags),"relocs":relpairs,"compiler":active,"obj":str(sobj)})
    print(f"\nWINS: {len(wins)}")
    for w in wins: print(f"  {w['addr']} {w['status']} {w['module']}::{w['leaf']}")
    if land and wins:
        srcdir=ROOT/"rebuild"/"src"/"compiled"; tdir=ROOT/"rebuild"/"tests"
        entries=[]
        for w in wins:
            src_shard=shard_directory(srcdir, w["addr"]); src_shard.mkdir(parents=True, exist_ok=True)
            test_shard=shard_directory(tdir, w["addr"]); test_shard.mkdir(parents=True, exist_ok=True)
            source_rel=f"{w['addr'][:2]}/{w['addr'][2:4]}/{w['base']}.cpp"
            test_rel=f"{w['addr'][:2]}/{w['addr'][2:4]}/{w['base']}_test.cpp"
            (srcdir/source_rel).write_text(w["src"],encoding="utf-8")
            (tdir/test_rel).write_text(w["test"],encoding="utf-8")
            flagline=""
            if w.get("flags"):
                flagline=f"        CompilerFlags = '{' '.join(BASE_FLAGS+w['flags'])}'\n"
            # Record the toolset so the real build recompiles QFE wins with 13.10.4035
            # (RTM cannot reproduce their bytes; docs/pipeline/QFE4035_COMPILER_GATE.md) and VS 2003 wins on the genuine headers.
            compilerline=f"        Compiler = '{w['compiler']}'\n" if w.get("compiler") else ""
            entries.append("    [pscustomobject]@{\n"
                f"        Address = '{w['addr']}'\n        Module = '{w['module']}'\n"
                f"        Source = '{source_rel}'\n        TestSource = '{test_rel}'\n"
                f"{flagline}{compilerline}        PassPattern = '{w['pass']}'\n    }}")
        # Insert into the $catalog array itself.  The build driver declares
        # other arrays after the catalog, so searching backwards from a later
        # marker can accidentally splice entries into $requestedAddresses.
        text=catp.read_text(encoding="utf-8")
        text=insert_catalog_entries(text, entries)
        catp.write_text(text,encoding="utf-8")
        # append oracle rows
        oracle_catalog = ROOT/"rebuild"/"oracles"/"auto-re-candidates.tsv"
        existing_oracle_addresses = {
            row["address"].lower().replace("0x", "")
            for row in csv.DictReader(open(oracle_catalog, encoding="utf-8-sig"), delimiter="\t")
        }
        with open(oracle_catalog,"a",encoding="utf-8",newline="") as f:
            for w in wins:
                if w["addr"] not in existing_oracle_addresses:
                    r=w["oracle_row"]; f.write(f"{w['addr']}\t{r['name']}\t{r['length']}\t{r['bytes']}\n")
                    existing_oracle_addresses.add(w["addr"])
        # remember every symbol->retail-target binding so later rows cannot rebind a symbol silently
        for w in wins:
            wr_,fl_,rf_=reloc_identity.record_bindings(ROOT, w["addr"], [(p_[2],p_[3]) for p_ in w.get("relocs",[])], w.get("obj"))
            for s_,t_ in fl_: print(f"  {w['addr']} BINDING_FLAGGED {s_} -> {t_:08x} (per-TU / internal / stand-in at a second target)")
            for s_,t_ in rf_: print(f"  {w['addr']} BINDING_REFUSED {s_} -> {t_:08x} (external name at a second target)")
        print(f"\nLANDED {len(wins)} wins into src/compiled + tests + catalog + oracle")
        for w in wins: print(f"  {w['base']}")

if __name__=="__main__": main()
