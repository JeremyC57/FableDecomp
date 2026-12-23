#!/bin/bash
# rebuild_lane.sh DEST: rebuild the whole Linux lane in a fresh container (about 10 minutes; a finished step is skipped, so it can be run again).
#   GAME_ID=<Drive id of the game .rar> PDB_IDS="Ego_r.pdb=<id> Ego_d.pdb=<id> FableWin.pdb=<id> FableWin.exe=<id>" bash rebuild_lane.sh $S
# The ids come from the owner (or from the other account's session). They are NOT in this repository and must not be written to it.
# Writes DEST/{wine,sdk,thirdparty,dl,pdb,census,...}, DEST/wine/env.sh and the coordinator scripts with DEST as their scratch path.
# Then: `source DEST/wine/env.sh` (never through a pipe), the five-row proof (printed at the end), `bash DEST/census/fill.sh 5` (about one hour).
set -u -o pipefail
D=${1:?usage: rebuild_lane.sh DEST}; mkdir -p "$D"; D=$(cd "$D" && pwd -P); R=$(git -C "$(dirname "$0")" rev-parse --show-toplevel); HERE=$(cd "$(dirname "$0")" && pwd)
LS=$R/tools/decomp_pipeline/libsig; mkdir -p "$D"/{log,wine,dl/vs2003,dl/rar,dl/game,sdk/dl,sdk/vs2003,sdk/gamecoda/dl,thirdparty,rc,"pdb/debug tlc",lfc,bk,hp_samples,p7_inflight,codex_review/kits,census/cache,census/logs,census/work}; bad=0
say() { echo "$(date +%T) $*"; }
fail() { say "FAILED: $*"; bad=1; }
sum() { [ -f "$2" ] && [ "$($1 "$2" | cut -d' ' -f1)" = "$3" ]; }                                   # sum sha1sum|sha256sum FILE HASH
get() { sum "$1" "$2" "$3" || curl -sS -L --retry 4 -o "$2" "$4"; sum "$1" "$2" "$3" || fail "checksum of $2"; }   # get SUMTOOL FILE HASH URL
drive() { echo "https://drive.usercontent.google.com/download?id=$1&export=download&confirm=t"; }

# 1. packages
if ! { command -v wine && command -v 7z && command -v unrar && command -v msiextract; } >/dev/null; then
  dpkg --add-architecture i386; { apt-get update; DEBIAN_FRONTEND=noninteractive apt-get install -y wine wine32:i386 binutils unrar p7zip-full msitools llvm; } > "$D/log/apt.log" 2>&1 || fail apt; fi
objdump -i | grep -q pe-i386 || fail "objdump has no pe-i386"; mkdir -p /run/user/0
python3 -c "import capstone" 2>/dev/null || python3 -m pip install -q capstone > "$D/log/pip.log" 2>&1; python3 -c "import capstone" || fail "Python package capstone (vtgate2.py, gen_data.py and others need it)"; say packages

# 2. downloads, side by side
(cd "$D/dl/vs2003" && get sha1sum VisualStudio2003.zip 298398e607a8e6033abe261987b94cab8fb57c24 https://archive.org/download/visual-studio-2003-unpacked/VisualStudio2003.zip; exit $bad) & P1=$!
(cd "$D/sdk/gamecoda/dl" && get sha256sum gc210.7z f5014ed0becfc4efc01866adc989c1837583fbd210ab3aed28999463c3e6c2d9 "https://archive.org/download/game-coda-2.10-pc/GameCODA%202.10%20PC.7z" \
  && { [ -d ../tree/CODA ] || { mkdir -p ../tree && cd ../tree && 7z x ../dl/gc210.7z '-xr!Media' > "$D/log/7z.log" 2>&1; }; }; exit $bad) & P2=$!
(python3 -I $LS/fetch_vendor_libs.py --dest "$D/thirdparty" --dl "$D/sdk/dl" > "$D/log/vendor.log" 2>&1) & P3=$!
(bash $R/tools/decomp_pipeline/linux_lane/setup_vc71_wine.sh "$D/wine" > "$D/log/setup.log" 2>&1 < /dev/null) & P4=$!
PIDS=()
for kv in ${PDB_IDS:-}; do n=${kv%%=*}
  case $n in Ego_r.pdb) h=8952d14d933b0c4b742ebc36b3ce7d55f86d53d9;; Ego_d.pdb) h=39acfd8545071fcaa53c2d6995c3220faa0e7579;; FableWin.pdb) h=e24282220607dc8939c911dd35837ac2090b8570;;
    FableWin.exe) h=7674d11aa4b081ec6e19d9b1a3b362841eeea060;; ego_r.exe) h=4b05f54cfc028e8f9c6a8136b0c61734b93254fe;; Ego_d.exe) h=c139fe9a1fed90425fc80fab3eb0527fdb518b20;; *) fail "unknown debug file $n"; continue;; esac
  (get sha1sum "$D/pdb/debug tlc/$n" $h "$(drive ${kv#*=})"; exit $bad) & PIDS+=($!); done
EXE="$D/dl/game/Fable The Lost Chapters/Fable.exe"; EH=39fd416ba23a91a89713ec80c789f57ddb22e2c8
(if ! sum sha1sum "$EXE" $EH && [ -n "${GAME_ID:-}" ]; then   # 2 GB: one connection takes about 25 minutes, twelve pieces take one
   cd "$D/dl/rar"; T=$(curl -sI -L -m 60 "$(drive $GAME_ID)" | tr -d '\r' | awk 'tolower($1)=="content-length:"{n=$2} END{print n}'); [ "${T:-0}" -gt 1000000 ] || { fail "no size for the game archive"; exit 1; }
   z=$(( (T+11)/12 )); q=(); for i in $(seq 0 11); do b=$((i*z)); e=$((b+z-1)); [ $e -ge $T ] && e=$((T-1)); curl -sS -L --retry 3 -r $b-$e -o $(printf 'p%02d.part' $i) "$(drive $GAME_ID)" & q+=($!); done; wait "${q[@]}"
   cat p??.part > full.rar; [ "$(stat -c %s full.rar)" = "$T" ] || { fail "size of the game archive"; exit 1; }; rm -f p??.part; cd ../game; unrar x -o+ -inul ../rar/full.rar; fi
 sum sha1sum "$EXE" $EH || fail "Fable.exe missing or of another version"; exit $bad) & P5=$!
for p in $P1 $P2 $P3 $P4 $P5 ${PIDS[@]+"${PIDS[@]}"}; do wait $p || fail "a download or setup step (see $D/log)"; done; say downloads

# 3. the RTM compiler, the VS 2003 headers and libraries, the rtm-vs2003 view
B='VisualStudio2003/Program Files/Microsoft Visual Studio .NET 2003'; V="$D/dl/vs2003/x/$B"
[ -f "$V/Vc7/bin/cl.exe" ] || { mkdir -p "$D/dl/vs2003/x"; unzip -q -o "$D/dl/vs2003/VisualStudio2003.zip" "$B/Vc7/bin/*" "$B/Vc7/include/*" "$B/Vc7/lib/*" "$B/Common7/IDE/mspdb71.dll" "$B/Common7/IDE/msobj71.dll" -d "$D/dl/vs2003/x" || fail unzip; }
W="$D/wine"; mkdir -p "$W/vc71rtm" "$W/vs2003lib" "$W/vc71rtm_vs2003"
[ -f "$W/vc71rtm/bin/msobj71.dll" ] || { cp -r "$V/Vc7/bin" "$W/vc71rtm/" && cp "$V/Common7/IDE/mspdb71.dll" "$V/Common7/IDE/msobj71.dll" "$W/vc71rtm/bin/"; } || fail "RTM compiler"
ln -sfn "$W/vc71/include" "$W/vc71rtm/include"; ln -sfn "$W/vc71/lib" "$W/vc71rtm/lib"; mkdir -p "$D/sdk/vs2003/include"; cp -r "$V/Vc7/include/." "$D/sdk/vs2003/include/"
while read -r h n; do sum sha1sum "$W/vs2003lib/$n" $h || cp "$V/Vc7/lib/$n" "$W/vs2003lib/"; sum sha1sum "$W/vs2003lib/$n" $h || fail "library $n"; done < <(sed -n "/<<'LIST'/,/^LIST/p" $LS/fetch_vs2003_libs.sh | grep -E '^[0-9a-f]{40} ')
(cd "$D/sdk/vs2003/include" && grep -v '^#' $LS/vs2003_include.sha1 | sha1sum -c --quiet) || fail "VS 2003 headers"
# after the vendor trees (both fetch the DirectX installer to the same .part file) and after the VS 2003 headers are in place (it takes them one by one from archive.org otherwise)
for i in 1 2 3; do FABLE_SDK="$D/sdk" python3 -I $LS/fetch_sdks.py > "$D/log/sdks.log" 2>&1 && break; [ $i = 3 ] && fail "SDKs (see log/sdks.log)"; sleep 10; done
ln -sfn "$W/vc71rtm/bin" "$W/vc71rtm_vs2003/bin"; ln -sfn "$D/sdk/vs2003/include" "$W/vc71rtm_vs2003/include"; ln -sfn "$W/vs2003lib" "$W/vc71rtm_vs2003/lib"; say compiler

# 4. env.sh and the coordinator scripts. Every scratch path of an earlier container becomes DEST.
sed "s|/tmp/claude-0/s/[0-9]*/scratchpad|$D|" $HERE/wine_env.sh > "$W/env.sh"
cp $HERE/*.sh $HERE/*.py "$D/"; rm -f "$D/wine_env.sh" "$D/rebuild_lane.sh"; cp $HERE/{ship.sh,ship_b.sh,reship.sh,slot_name_check.py} "$D/lfc/"
cp $R/tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/census/{agg.py,libproof.py,mkroot.sh,mv.py,nw.py} $R/rebuild/candidates/manual/pending/2026-12-14_full_census/tools/ovr.json $HERE/census/* "$D/census/"
sed -i -E "s#/tmp/claude-0/(s/[0-9]+|-home-user-FableDecomp/[0-9a-f-]+)/scratchpad#$D#g" "$D"/*.sh "$D"/*.py "$D"/lfc/* "$D"/census/*.sh "$D"/census/*.py
touch "$D/hp_samples/active.txt" "$D"/landq.{txt,done,aside,log}
git -C $R worktree prune; for w in wt_coord wt_census; do [ -e "$D/$w" ] || git -C $R worktree add -q --detach "$D/$w" HEAD || fail "worktree $w"; done
L=$R/rebuild/candidates/manual/naming/link_first/A_INFLIGHT_NOW.tsv; [ -n "$(ls "$D/p7_inflight" 2>/dev/null)" ] || { [ -f $L ] && awk -F'\t' -v d="$D/p7_inflight" 'NR>1{print $1 > (d"/"$2".txt")}' $L; }; say scripts

# 5. proof: both compilers answer, five landed rows match
source "$W/env.sh" >/dev/null 2>&1; export PYTHONDONTWRITEBYTECODE=1 FABLE_ROOT=$R; cd $R
timeout 100 wine $FABLE_VC71/bin/cl.exe 2>&1 | head -1 | grep -o 'Version 13.10.3077' || fail "RTM compiler does not answer"; timeout 100 wine $VC71_QFE/bin/cl.exe 2>&1 | head -1 | grep -o 'Version 13.10.4035' || fail "QFE compiler does not answer"
python3 tools/decomp_pipeline/linux_lane/lane_tools/recheck.py "$D/rc" 00406e30 004110d0 009b08c0 00adba40 00853830 > "$D/rc/recheck.log" 2>&1
timeout 300 python3 -u tools/decomp_pipeline/linux_lane/lane_tools/vland.py "$D/rc/payload.json" "$D/rc/oracle.tsv" --recheck-landed > "$D/rc/vland.log" 2>&1; grep -E '^WINS: 5$' "$D/rc/vland.log" || fail "five-row proof (see $D/rc/vland.log)"
[ $bad = 0 ] && say "LANE_OK $D" || say "LANE_NOT_OK (lines marked FAILED above)"; exit $bad
