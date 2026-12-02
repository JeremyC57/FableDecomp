"""Build and run GuardChatter through its landed spawned-function callback."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("workspace", type=Path, help="A new scratch directory visible to Wine")
parser.add_argument("--repo", type=Path, default=os.environ.get("FABLE_ROOT", "."))
parser.add_argument("--compiler-runner", default=os.environ.get("FABLE_WINE"))
args = parser.parse_args()
repo = args.repo.resolve()
work = args.workspace.resolve()
receipt = Path(__file__).resolve().parent
work.mkdir(parents=True, exist_ok=True)
os.environ["FABLE_ROOT"] = str(repo)
sys.path.insert(0, str(repo / "tools/decomp_pipeline"))
import verify_and_land as verifier

research = repo / "rebuild/candidates/manual/pending/2026-12-02_park50/research/00da71e0"
production = work / "production"
fixture_headers = work / "fixture-headers"
production.mkdir()

def apply_header_patch(patch, folder):
    for line in patch.read_text().splitlines():
        if line.startswith("+++ b/"):
            relative = Path(line[6:])
            target = folder / relative
            target.parent.mkdir(parents=True, exist_ok=True)
            if (repo / relative).is_file() and not target.exists():
                shutil.copyfile(repo / relative, target)
    subprocess.run(["patch", "-s", "-p1", "-i", str(patch)], cwd=folder, check=True)

for patch in sorted(research.glob("*.patch")):
    apply_header_patch(patch, production)
shutil.copytree(production, fixture_headers)
apply_header_patch(receipt / "test-declarations.patch", fixture_headers)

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

def link(label, objects, missing_symbol=None):
    exe = work / (label + ".exe")
    result = verifier.run_tool(verifier.VC / "bin/link.exe",
                               ["/nologo", "/out:" + str(exe), *map(str, objects)], verifier.env())
    details = (result.stdout or "") + (result.stderr or "")
    print(details, end="")
    if missing_symbol:
        assert result.returncode and "LNK1120: 1 unresolved externals" in details and missing_symbol in details
        return
    result.check_returncode()
    command = ([verifier.WINE] if verifier.WINE else []) + [str(exe)]
    result = subprocess.run(command, cwd=work, env=verifier.env(), text=True, capture_output=True, check=True)
    assert "00da71e0_TEST PASS (2250 scenarios)" in result.stdout
    print(label, result.stdout.strip())

base = verifier.BASE_FLAGS
archive = repo / "rebuild/candidates/manual/pending/2026-11-28_codex_pass31/auth30b_archive/00da71e0/c0.cpp"
callback_file = next((repo / "rebuild/src/compiled/00/da").glob("*00da77f0.cpp"))
guard = compile_source("guard", receipt / "predicate-scalar.cpp", production, [*base, "/d2inlS57", "/d2inlT60"])
old = compile_source("archived", archive, production, [*base, "/d2inlS64"])
callback = compile_source("callback", callback_file, production, base)
scenario = compile_source("fixture", receipt / "behavior.cpp", fixture_headers, ["/Od", "/W3"])
row_peers = compile_source("row-peers", receipt / "omission-peers.cpp", production, base)
callback_peers = compile_source("callback-peers", receipt / "omission-peers.cpp", production,
                                [*base, "/DOMIT_SPAWNED_CALLBACK"])
link("without-row", [scenario, callback, row_peers], "?GuardChatter@CQ_MinionClifftopChaseScript@NScript@@QAEXVCScriptThing@@@Z")
link("without-callback", [scenario, guard, callback_peers],
     "?SuspendableProcess@?$CSpawnedFunc1@VCQ_MinionClifftopChaseScript@NScript@@VCScriptThing@@@@UAEXXZ")
link("forward", [guard, callback, scenario])
link("reverse", [scenario, callback, guard])
link("archive", [old, callback, scenario])
