import numpy as np
import random
m = 10
x, state = np.zeros(m, dtype=np.int32), 19
for i in range(m):
    state = (state + 137) % 256
    state = random.randint(0, 255)
    x[i] = state
xsorted = np.sort(x)
print("x:        ", x)
print("xsorted:  ", xsorted)
delta = xsorted[1:] - xsorted[:-1]
delta_sorted = np.sort(delta)
print("d:        ", delta)
print("d_sorted: ", delta_sorted)

