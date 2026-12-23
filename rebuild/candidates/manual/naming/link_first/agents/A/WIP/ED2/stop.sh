#!/bin/bash
# stop.sh KIT : stops my own build.sh / finish.sh of KIT with its process group, by pid, and puts the tree back
for g in $(ps -eo pgid,args | grep -E "keep/ED2/(build|finish).sh $1" | grep -v grep | awk '{print $1}' | sort -u); do for p in $(ps -eo pid,pgid | awk -v g=$g '$2==g{print $1}'); do kill $p; done; done; sleep 2; bash $KEEP/restore.sh
