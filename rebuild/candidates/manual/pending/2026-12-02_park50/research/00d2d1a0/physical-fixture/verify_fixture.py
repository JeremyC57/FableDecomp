"""Build and exercise BattleMinion::Main with the original compiler and allocator."""

import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("workspace", type=Path, help="Empty scratch directory visible to Wine")
parser.add_argument("--repo", type=Path, default=os.environ.get("FABLE_ROOT", "."))
parser.add_argument("--compiler-runner", default=os.environ.get("FABLE_WINE"), help="Optional host for cl.exe")
args = parser.parse_args()
repo = args.repo.resolve()
work = args.workspace.resolve()
receipt = Path(__file__).resolve().parent
work.mkdir(parents=True, exist_ok=True)
sys.path.insert(0, str(repo / "tools/decomp_pipeline"))
import verify_and_land as verifier

sources = repo / "rebuild/src/compiled/00/d2"
research = repo / "rebuild/candidates/manual/pending/2026-12-02_park50/research/00d2d1a0"
production = work / "production"
fixture = work / "fixture-headers"
production.mkdir()
for line in (receipt / "production-headers.patch").read_text().splitlines():
    if line.startswith("--- a/"):
        relative = Path(line[6:])
        path = production / relative
        path.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(repo / relative, path)
subprocess.run(["patch", "-s", "-p1", "-i", str(receipt / "production-headers.patch")], cwd=production, check=True)
shutil.copytree(production, fixture)
subprocess.run(["patch", "-s", "-p1", "-i", str(receipt / "test-declarations.patch")], cwd=fixture, check=True)

def compile_source(name, source, overlay, switches):
    env = verifier.env()
    env["INCLUDE"] = verifier.wpath(overlay / "rebuild/include") + ";" + env["INCLUDE"]
    obj = work / (name + ".obj")
    command = [str(verifier.CL_EXE)] + verifier.tool_args(
        ["/nologo", "/c", *switches, "/D_USE_ANSI_CPP", "/Fo" + str(obj), str(source)]
    )
    if args.compiler_runner:
        command.insert(0, args.compiler_runner)
    subprocess.run(command, cwd=work, env=env, check=True)
    return obj

def link(label, objects, expect_missing_main=False):
    exe = work / (label + ".exe")
    result = verifier.run_tool(verifier.VC / "bin/link.exe", ["/nologo", "/out:" + str(exe), *map(str, objects)], verifier.env())
    report = (result.stdout or "") + (result.stderr or "")
    print(report, end="")
    if expect_missing_main:
        assert result.returncode and "LNK1120: 1 unresolved externals" in report
        assert "?Main@CBattleMinion@CQ_EndGameFocalSitesScript@NScript@@EAEXXZ" in report
        return
    result.check_returncode()
    command = ([verifier.WINE] if verifier.WINE else []) + [str(exe)]
    result = subprocess.run(command, cwd=work, env=verifier.env(), check=True, capture_output=True, text=True)
    print(label, result.stdout.strip())
    assert "00d2d1a0_TEST PASS (585 scenarios)" in result.stdout

primary = compile_source("main", research / "00d2d1a0.cpp", production, verifier.BASE_FLAGS)
other = compile_source("canonical-dtor", research / "continuation/84-byte-destructor.cpp", production, verifier.BASE_FLAGS)
allocator = compile_source("allocator", next(sources.glob("*CBattleMinion_Alloc_00d2c340.cpp")), fixture, verifier.BASE_FLAGS)
test = compile_source("scenario", receipt / "behavior.cpp", fixture, ["/Od", "/W3"])
peers = compile_source("omitted-peers", receipt / "control-dependencies.cpp", fixture, verifier.BASE_FLAGS)
link("without-main", [allocator, peers, test], expect_missing_main=True)
link("forward", [primary, allocator, test])
link("reverse", [test, allocator, primary])
link("canonical-destructor", [other, allocator, test])
