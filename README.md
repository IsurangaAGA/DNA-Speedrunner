# Parallel k-mer Counting and Frequency Analysis

A high-performance implementation of **k-mer counting** on DNA sequences using multiple parallel computing models. This project compares the execution performance of CPU and GPU parallelization techniques on a large **E. coli genome** dataset.

## Project Overview

A **k-mer** is a substring of length **k** extracted from a DNA sequence. K-mer analysis is widely used in bioinformatics for genome assembly, sequence alignment, mutation detection, and genomic research.

This project implements the same k-mer counting algorithm using four different computing models:

- Serial C (Single-threaded)
- OpenMP (Shared-memory parallelism)
- MPI (Distributed-memory parallelism)
- CUDA (GPU acceleration)

The primary objective is to compare their execution performance and scalability.

## Problem Definition

Given a DNA sequence, extract every substring of length **k** and count the frequency of each unique k-mer.

### Example

DNA Sequence

```text
ACGTG
```

For **k = 3**

```text
ACG
CGT
GTG
```

Frequency Table

| k-mer | Count |
|-------|------:|
| ACG | 1 |
| CGT | 1 |
| GTG | 1 |

## Features

- Efficient k-mer extraction
- Frequency counting of all unique k-mers
- Performance comparison across different parallel programming models
- CUDA thread block size experiments
- Execution time analysis
- Performance graphs and scalability evaluation

## Implementations

### 1. Serial Implementation

- Language: C
- Single-threaded execution
- Used as the performance baseline

### 2. OpenMP Implementation

- Shared-memory parallelism
- Multi-threaded CPU execution
- Compiled using `-fopenmp`

### 3. MPI Implementation

- Distributed-memory parallelism
- Multiple processes communicate using MPI
- Suitable for cluster or multi-node environments

### 4. CUDA Implementation

- GPU-based parallel processing
- NVIDIA CUDA Toolkit
- Evaluates different thread block sizes

Thread configurations tested:

- 64
- 128
- 256
- 512
- 1024

## Project Structure

```text
kmer-assignment/
│
├── serial/
│   └── serial.c
│
├── openmp/
│   └── openmp.c
│
├── mpi/
│   └── mpi.c
│
├── cuda/
│   └── kmer.cu
│
├── data/
│   └── genome.fna
│
├── graphs/
│
├── report.pdf
│
└── README.md
```

## Dataset

The project uses an **E. coli genome** stored in FASTA (`.fna`) format.

Dataset characteristics:

- DNA genome sequence
- Millions of nucleotides
- Real-world bioinformatics dataset

## Requirements

### Software

- GCC
- OpenMP
- MPI (OpenMPI / MSYS2)
- NVIDIA CUDA Toolkit
- Python (for graph generation)

### Verify Installation

```bash
gcc --version
mpicc --version
mpirun --version
nvcc --version
```

## Compilation and Execution

### Serial

Compile

```bash
gcc serial.c -o serial.exe
```

Run

```bash
./serial.exe
```

### OpenMP

Compile

```bash
gcc openmp.c -fopenmp -o openmp.exe
```

Run

```bash
OMP_NUM_THREADS=4 ./openmp.exe
```

### MPI

Compile

```bash
mpicc mpi.c -o mpi
```

Run

```bash
mpirun -n 4 ./mpi
```

### CUDA

Compile

```bash
nvcc kmer.cu -o kmer.exe -ccbin "<MSVC Path>"
```

Run

```bash
./kmer.exe
```

Run with different thread block sizes

```bash
kmer.exe 64
kmer.exe 128
kmer.exe 256
kmer.exe 512
kmer.exe 1024
```

## Performance Results

### Overall Comparison

| Implementation | Performance |
|----------------|-------------|
| Serial | Baseline |
| OpenMP | Moderate speedup |
| MPI | High scalability |
| CUDA | Best performance |

### CUDA Thread Block Performance

| Threads per Block | Time (ms) |
|------------------:|----------:|
| 64 | 2.9672 |
| 128 | 2.1520 |
| 256 | 2.1453 |
| 512 | 2.1463 |
| 1024 | **2.1305** |

## Performance Analysis

### OpenMP

- Improves CPU utilization using multiple threads.
- Performance depends on the number of available CPU cores.

### MPI

- Scales efficiently with additional processes.
- Suitable for distributed computing environments.

### CUDA

- Achieves the fastest execution time.
- GPU processes thousands of k-mers simultaneously.
- Performance improves with larger thread blocks until saturation.

## Outputs

The project includes:

- Execution screenshots
- Performance comparison graphs
- CUDA scaling analysis
- MPI speedup analysis
- OpenMP thread scaling
- Final project report

## Learning Outcomes

This project demonstrates:

- Parallel programming concepts
- Shared-memory computing with OpenMP
- Distributed-memory computing with MPI
- GPU programming using CUDA
- Performance benchmarking
- Bioinformatics data processing

## Technologies Used

- C
- OpenMP
- MPI
- NVIDIA CUDA
- GCC
- Python
- FASTA genome dataset
