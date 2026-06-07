Project Overview

This project implements k-mer counting and frequency analysis on a DNA sequence dataset (FASTA format).
The goal is to compare performance between different parallel computing models:

Serial C implementation
OpenMP (shared memory CPU parallelism)
MPI (distributed memory parallelism)
CUDA (GPU acceleration)

The dataset used is an E. coli genome DNA sequence containing millions of characters.

Problem Definition

A k-mer is a substring of length k extracted from a DNA sequence.

Example (k = 3):
DNA = ACGTG
k-mers = ACG, CGT, GTG

The program counts frequency of each k-mer in the genome.

 Implementations
1. Serial Version
Single-threaded C program
Baseline performance
2. OpenMP Version
Uses CPU multi-threading
Compile with -fopenmp
3. MPI Version
Uses multiple processes
Distributed memory model
4. CUDA Version
GPU acceleration using NVIDIA CUDA
Thread block size experiments (64, 128, 256, 512, 1024)

Project Structure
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
├── report.pdf
└── README.md

 Requirements
Tools Used
GCC (MinGW / MSYS2)
OpenMP support (-fopenmp)
MPI (MSYS2 / OpenMPI)
NVIDIA CUDA Toolkit (nvcc)
Python (for graphs)
Check installations
gcc --version
nvcc --version
mpicc --version
mpirun --version

 How to Compile & Run
🔹 Serial
gcc serial.c -o serial.exe
./serial.exe
🔹 OpenMP
gcc openmp.c -fopenmp -o openmp.exe
OMP_NUM_THREADS=4 ./openmp.exe
🔹 MPI
mpicc mpi.c -o mpi
mpirun -n 4 ./mpi
🔹 CUDA
nvcc kmer.cu -o kmer.exe -ccbin "<MSVC path>"
./kmer.exe

To test different configurations:

kmer.exe 64
kmer.exe 128
kmer.exe 256
kmer.exe 512
kmer.exe 1024

Performance Summary (Example Results)
Model	Best Performance
Serial	Baseline (slowest)
OpenMP	Moderate speedup
MPI	High scalability
CUDA	Best performance

CUDA Results
Threads per Block	Time (ms)
64	2.9672
128	2.1520
256	2.1453
512	2.1463
1024	2.1305

Key Observations
OpenMP improves performance using CPU threads.
MPI scales well across processes.
CUDA provides the highest speedup due to GPU parallelism.
Performance saturates beyond optimal thread configuration.

 Outputs Included
Execution screenshots
Performance graphs
CUDA scaling analysis
MPI speedup results
OpenMP thread scaling