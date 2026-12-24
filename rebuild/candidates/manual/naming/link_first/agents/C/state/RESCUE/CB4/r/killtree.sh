# killtree.sh PID: stops my own process PID and its children (never a wineserver)
k(){ for c in $(pgrep -P $1); do k $c; done; kill $1 2>/dev/null; }; k $1
