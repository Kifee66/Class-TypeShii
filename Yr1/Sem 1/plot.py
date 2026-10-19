import numpy as np
import matplotlib.pyplot as plt

# Create values for Good A
good_a = np.linspace(0, 10, 100)

# Concave PPF: Increasing opportunity cost (bowed outward)
concave_ppf = 10 - (good_a**2) / 10

# Convex PPF: Decreasing opportunity cost (bowed inward)
convex_ppf = 10 - np.sqrt(good_a) * 3

# Plotting
plt.figure(figsize=(10, 6))

# Concave PPF
plt.plot(good_a, concave_ppf, label='Concave PPF (Increasing Opportunity Cost)', color='blue')
plt.fill_between(good_a, concave_ppf, 0, color='blue', alpha=0.1)  # shading

# Convex PPF
plt.plot(good_a, convex_ppf, label='Convex PPF (Decreasing Opportunity Cost)', color='green')
plt.fill_between(good_a, convex_ppf, 0, color='green', alpha=0.1)  # shading

plt.xlabel('Good A')
plt.ylabel('Sylvies Side')
plt.title('Concave vs Convex Production Possibility Frontier')
plt.legend()
plt.grid(True)
plt.show()
