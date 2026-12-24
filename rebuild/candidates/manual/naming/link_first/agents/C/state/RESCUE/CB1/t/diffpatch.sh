#!/bin/bash
# diffpatch.sh NAME [EXTRA PATH...]: make k/C_NAME.patch again from v12/NAME/orig (the text before) and blt (the text now)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=$1; shift; Q=$L/v12/$N; G=$Q/g; rm -rf "${Q:?}/g"; mkdir -p $G; cd $G; git init -q .; git config core.autocrlf false; cp -r $Q/orig/rebuild .; git add -A; git -c user.name=x -c user.email=x@x commit -qm a
for f in $(grep "^diff --git" $L/k/C_$N.patch | sed 's/.* b\///') "$@"; do mkdir -p $(dirname $f); cp $L/blt/$f $f; done; git add -A; git diff --cached --binary > $L/k/C_$N.patch; grep -c "^diff" $L/k/C_$N.patch; cd $L; rm -rf "${Q:?}/g"
