import matplotlib.pyplot as plt

# CUDA results
threads = [64, 128, 256, 512, 1024]
times = [2.9672, 2.1520, 2.1453, 2.1463, 2.1305]

# -----------------------------
# Graph 1: Execution Time
# -----------------------------
plt.figure()
plt.plot(threads, times, marker='o')
plt.xlabel("Threads per Block")
plt.ylabel("Execution Time (ms)")
plt.title("CUDA Performance - Execution Time")
plt.grid(True)
plt.show()

# -----------------------------
# Graph 2: Speedup
# -----------------------------
base = times[0]  # 64 threads baseline
speedup = [base / t for t in times]

plt.figure()
plt.plot(threads, speedup, marker='o')
plt.xlabel("Threads per Block")
plt.ylabel("Speedup")
plt.title("CUDA Performance - Speedup")
plt.grid(True)
plt.show()