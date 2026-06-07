import matplotlib.pyplot as plt

# ---------------- OPENMP ----------------
omp_threads = [1, 2, 4, 8]
omp_time = [0.753, 0.575, 0.464, 0.572]

omp_speedup = [omp_time[0] / t for t in omp_time]

plt.plot(omp_threads, omp_speedup, marker='o')
plt.title("OpenMP Speedup")
plt.xlabel("Threads")
plt.ylabel("Speedup")
plt.grid()
plt.show()


# ---------------- MPI ----------------
mpi_proc = [1, 2, 4, 8]
mpi_time = [0.0627, 0.0362, 0.0239, 0.0133]

mpi_speedup = [mpi_time[0] / t for t in mpi_time]

plt.plot(mpi_proc, mpi_speedup, marker='o')
plt.title("MPI Speedup")
plt.xlabel("Processes")
plt.ylabel("Speedup")
plt.grid()
plt.show()


# ---------------- CUDA ----------------
cuda_block = [64, 128, 256, 512, 1024]
cuda_time = [2.9672, 2.1520, 2.1453, 2.1463, 2.1305]

cuda_speedup = [cuda_time[0] / t for t in cuda_time]

plt.plot(cuda_block, cuda_speedup, marker='o')
plt.title("CUDA Speedup vs Block Size")
plt.xlabel("Threads per Block")
plt.ylabel("Speedup")
plt.grid()
plt.show()


# ---------------- FINAL COMPARISON ----------------
labels = ["Serial (baseline)", "OpenMP best", "MPI best", "CUDA best"]
values = [1.0, max(omp_speedup), max(mpi_speedup), max(cuda_speedup)]

plt.bar(labels, values)
plt.title("Final Comparison of All Models")
plt.ylabel("Speedup")
plt.grid(axis='y')
plt.show()