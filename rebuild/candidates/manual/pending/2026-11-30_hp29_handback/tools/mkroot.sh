#!/usr/bin/env bash
# mkroot.sh <name>: $A/work/root_<name>: every repo top-level entry symlinked (ln -sfn), rebuild/ a real dir with every entry
# symlinked except include -> $A/work/inc_<name>, build -> $A/work/build_<name>; work -> $A/work/rwork_<name>.
set -e
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP29
R=/home/user/FableDecomp; n=$1; T=$A/work/root_$n
mkdir -p $T/rebuild $A/work/build_$n $A/work/rwork_$n
for e in $(ls -A $R); do
  case $e in .git|rebuild|work) continue;; esac
  ln -sfn $R/$e $T/$e
done
ln -sfn $A/work/rwork_$n $T/work
for e in $(ls -A $R/rebuild); do
  case $e in include|build) continue;; esac
  ln -sfn $R/rebuild/$e $T/rebuild/$e
done
ln -sfn $A/work/inc_${INC:-$n} $T/rebuild/include
ln -sfn $A/work/build_$n $T/rebuild/build
echo ROOT_OK $T
