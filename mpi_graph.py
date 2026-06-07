import matplotlib.pyplot as plt

processes = [1, 2, 4, 8]
time = [0.0627, 0.0362, 0.0239, 0.0133]

plt.plot(processes, time, marker='o')

plt.title("MPI Processes vs Execution Time")
plt.xlabel("Number of Processes")
plt.ylabel("Execution Time (seconds)")
plt.grid(True)

plt.show()