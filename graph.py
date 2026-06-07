import matplotlib.pyplot as plt

threads = [1, 2, 4, 8]
time = [0.575, 0.493, 0.464, 0.572]

plt.plot(threads, time, marker='o')

plt.title("OpenMP Threads vs Execution Time")
plt.xlabel("Number of Threads")
plt.ylabel("Execution Time (seconds)")
plt.grid(True)

plt.show()