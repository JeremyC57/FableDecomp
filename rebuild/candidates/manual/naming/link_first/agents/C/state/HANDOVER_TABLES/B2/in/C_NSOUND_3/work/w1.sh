cd SCRATCH/lanes/CD2/n3; while ! grep -q R1DONE tests.log; do sleep 5; done; rm -f k1.log; bash k2.sh
