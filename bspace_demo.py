import numpy as np
import matplotlib.pyplot as plt

def run_test(x):
    xsorted = np.sort(x)
    print("x:        ", x)
    print("xsorted:  ", xsorted)
    delta = xsorted[1:] - xsorted[:-1]
    delta_sorted = np.sort(delta)
    print("d:        ", delta)
    print("d_sorted: ", delta_sorted)
    inds, inds_delta = range(len(x)), range(len(delta))

    fig, ax = plt.subplots(2, 2, figsize=(6, 6))
    ax[0, 0].bar(inds, x)
    ax[0, 0].set_title('$x_i$')
    ax[0, 1].bar(inds, xsorted)
    ax[0, 1].set_title('$x_i^\\mathrm{sorted}$')

    ax[1, 0].bar(inds_delta, delta, color='red')
    ax[1, 0].set_title('$\\delta_i=x_{i+1}^\\mathrm{sorted}-x_{i}^\\mathrm{sorted}$')
    ax[1, 1].set_title('$\\delta_i^\\mathrm{sorted}$')
    ax[1, 1].bar(inds_delta, delta_sorted, color='red')
    fig.tight_layout()

    plt.show()

m = 10
x, state = np.zeros(m, dtype=np.int32), 234
x_good = np.random.randint(0, 255, m)
for i in range(m):
    state = (state + 137) % 256
    x[i] = state

run_test(x)
run_test(x_good)
