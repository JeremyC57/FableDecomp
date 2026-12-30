# go2.sh ROWS (in the background, output w/go.out, end word GODONE)
bash go.sh "$@" > w/go.out 2>&1; echo GODONE >> w/go.out
