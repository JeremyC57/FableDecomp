"""Compile the Firefly candidates, exercise their virtual entry point, and compare assignment owners."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("workspace", type=Path, help="A new scratch directory visible to the lane Wine runner")
parser.add_argument("--repo", type=Path, default=os.environ.get("FABLE_ROOT", "."))
parser.add_argument("--compiler-runner", default=os.environ.get("FABLE_WINE"))
args = parser.parse_args()
repo = args.repo.resolve()
work = args.workspace.resolve()
receipt = Path(__file__).resolve().parent
work.mkdir(parents=True, exist_ok=True)
os.environ["FABLE_ROOT"] = str(repo)
sys.path.insert(0, str(repo / "tools/decomp_pipeline"))
sys.path.insert(0, str(repo / "tools/decomp_pipeline/linux_lane/lane_tools/pk_all"))
import verify_and_land as verifier
import pk_all

production = work / "production"
fixture_headers = work / "fixture-headers"
production.mkdir()
for line in (receipt / "production-headers.patch").read_text().splitlines():
    if line.startswith("--- a/"):
        relative = Path(line[6:])
        target = production / relative
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(repo / relative, target)
subprocess.run(["patch", "-s", "-p1", "-i", str(receipt / "production-headers.patch")],
               cwd=production, check=True)
shutil.copytree(production, fixture_headers)
subprocess.run(["patch", "-s", "-p1", "-i", str(receipt / "test-declarations.patch")],
               cwd=fixture_headers, check=True)

def compile_source(name, source, overlay, flags):
    env = verifier.env()
    env["INCLUDE"] = verifier.wpath(overlay / "rebuild/include") + ";" + env["INCLUDE"]
    obj = work / (name + ".obj")
    command = [str(verifier.CL_EXE)] + verifier.tool_args(
        ["/nologo", "/c", *flags, "/D_USE_ANSI_CPP", "/Fo" + str(obj), str(source)]
    )
    if args.compiler_runner:
        command.insert(0, args.compiler_runner)
    subprocess.run(command, cwd=work, env=env, check=True)
    return obj

main_symbol = "?Main@CUndeadRisingFirefly@CQ_UndeadRisingScript@NScript@@EAEXXZ"
assignment = "??4CScriptThing@@QAEAAV0@ABV0@@Z"

def compare(obj, symbol, address, extent, expected):
    symbols, sections, raw, relocations = pk_all.coff(obj)
    section, start, end, _ = pk_all.functions(symbols, sections)[symbol]
    body = raw(section)[start:end]
    target = pk_all.rd(address, extent)
    positions = [offset - start for offset, _, _ in relocations(section) if start <= offset < end]
    built = verifier.mask(body, positions)
    original = verifier.mask(target, positions)
    diff = abs(len(built) - len(original)) + sum(left != right for left, right in zip(built, original))
    assert (len(body), diff) == expected, (symbol, len(body), diff)
    if not diff:
        hard, weak, proven = verifier.reloc_identity.check(
            repo, verifier.OBJDUMP, obj, symbol, "%08x" % address, target, built=body
        )
        assert not hard and not weak, (hard, weak)
        print(obj.name, symbol, len(body), "bytes and", len(proven), "verified relocations")
    else:
        print(obj.name, symbol, len(body), "bytes;", diff, "masked positional differences")

def link(label, objects, expected_owner=None, omit_main=False):
    exe = work / (label + ".exe")
    flags = ["/nologo", "/out:" + str(exe)] + (["/MAP"] if expected_owner else [])
    result = verifier.run_tool(verifier.VC / "bin/link.exe", flags + list(map(str, objects)), verifier.env())
    detail = (result.stdout or "") + (result.stderr or "")
    print(detail, end="")
    if omit_main:
        assert result.returncode and "LNK1120: 1 unresolved externals" in detail and main_symbol in detail
        return
    result.check_returncode()
    if expected_owner:
        lines = (work / (label + ".map")).read_text().splitlines()
        choices = [line for line in lines if assignment in line]
        assert len(choices) == 1 and choices[0].rstrip().endswith(" " + expected_owner.name), choices
        print("Assignment selected by linker", expected_owner.name)
    command = ([verifier.WINE] if verifier.WINE else []) + [str(exe)]
    result = subprocess.run(command, cwd=work, env=verifier.env(), capture_output=True, text=True, check=True)
    assert "00e0ca50_TEST PASS (6300 scenarios)" in result.stdout
    print(label, result.stdout.strip())

archive = repo / "rebuild/candidates/manual/pending/2026-11-28_codex_pass31/auth30b_archive/00e0ca50"
compiled = repo / "rebuild/src/compiled/00"
base = compile_source("firefly", archive / "c0.cpp", production, verifier.BASE_FLAGS)
shared = compile_source("shared", receipt / "shared-assignment.cpp", production, verifier.BASE_FLAGS)
allocator = compile_source("allocator", next((compiled / "e0").glob("*Firefly_Alloc_00e0c970.cpp")),
                           fixture_headers, verifier.BASE_FLAGS)
owner = compile_source("assignment", next((compiled / "8a").glob("*008ab980.cpp")), production, verifier.BASE_FLAGS)
scenario = compile_source("scenario", receipt / "behavior.cpp", fixture_headers, ["/Od", "/W3"])
peers = compile_source("peers", receipt / "control-dependencies.cpp", fixture_headers, verifier.BASE_FLAGS)
compare(base, main_symbol, 0xe0ca50, 1223, (1223, 0))
compare(base, assignment, 0x8ab980, 74, (51, 59))
compare(shared, main_symbol, 0xe0ca50, 1223, (1151, 810))
compare(shared, assignment, 0x8ab980, 74, (74, 0))
compare(owner, assignment, 0x8ab980, 74, (74, 0))
link("without-main", [allocator, scenario, peers], omit_main=True)
link("forward", [base, allocator, scenario])
link("reverse", [scenario, allocator, base])
link("shared-assignment", [shared, allocator, scenario])
link("owner-last", [base, allocator, scenario, owner], expected_owner=base)
link("owner-first", [owner, scenario, allocator, base], expected_owner=owner)
