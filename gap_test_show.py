import numpy as np
import matplotlib.pyplot as plt
data = np.loadtxt('out.csv', delimiter=',')
n, Oi = data[:,0], data[:,1]
print(data[25:35,:])
plt.plot(n, Oi, 'r-')
plt.xlabel('$L$', fontsize=14); plt.xticks(fontsize=14)
plt.ylabel('$O_i$', fontsize=14); plt.yticks(fontsize=14)
plt.show()
plt.plot(n[n < 100], Oi[n < 100], 'r-')
plt.xlabel('$L$', fontsize=14); plt.xticks(fontsize=14)
plt.ylabel('$O_i$', fontsize=14); plt.yticks(fontsize=14)
plt.show()
