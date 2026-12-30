# w1.sh ROW: one row's test
S=SCRATCH; cd $S/lanes/CD2/x24; nice -n 19 timeout 60 bash run7.sh $1 </dev/null 2>&1 | sed 's/Z:.*rt.//' | cut -c1-${C:-700}
