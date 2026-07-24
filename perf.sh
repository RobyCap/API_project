perf record -g ./Open < test10.txt
perf report --hierarchy
rm perf.data 
