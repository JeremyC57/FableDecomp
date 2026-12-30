O=SCRATCH/lanes/CB3/nc6/w3.out; for i in $(seq 59); do [ -s $O ] && break; sleep 10; done; cat $O | cut -c1-600; date +%T
