# Top-K words with processes and threads

Two C programs for Linux that find the **K most frequent words** across N input files, one using **child processes and POSIX shared memory** and one using **POSIX threads**, plus timing experiments that compare them.

Project 1 for **CS 342 Operating Systems**, Bilkent University, Spring 2023.

## Programs

| Program | Approach |
|---|---|
| `proctopk` | Forks one child per input file. Each child counts words and writes its top K into a shared-memory segment (`shm_open` + `mmap`); the parent merges the results. |
| `threadtopk` | Same task with one `pthread` per file, sharing results through global memory. |

Both use a linked list to count words and write the merged top-K list to an output file.

## Running

```bash
cd src
make
./proctopk   <K> <outfile> <N> <infile1> ... <infileN>
./threadtopk <K> <outfile> <N> <infile1> ... <infileN>
```

K is between 1 and 1000 and N between 1 and 10.

## Team

Mert Ünlü, Barış Tan Ünal
