import matplotlib.pyplot as plt  # Ensure this line is at the top

# Example data for testing
sizes = [5000, 10000, 15000, 20000, 25000, 30000]
quicksort_times = [0.0012, 0.0024, 0.0035, 0.0046, 0.0058, 0.0069]
bubble_sort_times = [0.0234, 0.0912, 0.2101, 0.3692, 0.5750, 0.8264]

# Plot the data
plt.plot(sizes, quicksort_times, label="Quicksort", marker='o')
plt.plot(sizes, bubble_sort_times, label="Bubble Sort", marker='o')

# Add labels and title
plt.xlabel("Number of Elements")
plt.ylabel("Execution Time (seconds)")
plt.title("Quicksort vs Bubble Sort Execution Time")

# Add legend
plt.legend()

# Show the plot
plt.show()
