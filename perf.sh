perf record -g ./api_proj < test13.txt
perf report --hierarchy
rm perf.data
rm perf.data.old
