import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
print("PROGRAM STARTED")
# 1. Read benchmark data
data = pd.read_csv("../results/benchmark_final.csv")

N = data["N"].values
nodes = data["nodes_bitmask"].values

# 2. Log transformation
log_nodes = np.log(nodes)

# 3. Linear regression on log-transformed data
b, a = np.polyfit(N, log_nodes, 1)

# 4. Calculate predicted values
predicted_log = a + b * N

# 5. Calculate R-squared
ss_res = np.sum((log_nodes - predicted_log) ** 2)
ss_tot = np.sum((log_nodes - np.mean(log_nodes)) ** 2)

r_squared = 1 - ss_res / ss_tot

# 6. Convert back to exponential model
A = np.exp(a)
growth_base = np.exp(b)

print("===== CURVE FITTING RESULTS =====")
print(f"A = {A:.8f}")
print(f"b = {b:.6f}")
print(f"Growth base = {growth_base:.6f}")
print(f"R-squared = {r_squared:.6f}")

print("\nFitted model:")
print(f"Nodes(N) = {A:.8f} * exp({b:.6f} * N)")
print(f"Nodes(N) = {A:.8f} * {growth_base:.6f}^N")

# 7. Plot measured nodes and fitted curve
N_fit = np.linspace(N.min(), N.max(), 200)
nodes_fit = A * np.exp(b * N_fit)

plt.figure(figsize=(10, 6))

plt.scatter(N, nodes, label="Measured nodes")
plt.plot(N_fit, nodes_fit, label="Exponential fit")

plt.yscale("log")

plt.xlabel("Board size (N)")
plt.ylabel("Nodes explored (log scale)")
plt.title("N-Queens Bitmask Solver - Search Tree Growth")

plt.grid(True, which="both", linestyle="--", alpha=0.5)
plt.legend()

plt.savefig("../results/node_growth.png", dpi=300)
plt.show()
print("PROGRAM FINISHED")