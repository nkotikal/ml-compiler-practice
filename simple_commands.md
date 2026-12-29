# MLGO priority advisor commands

Run these from `~/llvm/mlc/priority`.

## Collect a training log

```bash
./llvm-build/bin/clang -O3 -c evals/sample.c \
  -mllvm -regalloc-enable-priority-advisor=development \
  -mllvm -regalloc-priority-training-log=logs/priority.log \
  -o evals/sample.o
```

## Read the log as text

```bash
python3 ~/llvm/llvm-project/llvm/lib/Analysis/models/log_reader.py logs/priority.log > logs/priority.txt
```

## Check whether the features are still zero

```bash
grep -E '^(li_size|stage|weight):' logs/priority.txt | sort | uniq -c
```
