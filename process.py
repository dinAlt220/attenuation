import numpy as np
import matplotlib.pyplot as plt
import os

time = (0.00812285 * 2000) / 60 / 60 / 24

# dir = "/home/alion/simulation/data_M/attenuation/"


# data = np.zeros((400, 90, 360))

# N = 0

# for filename in os.listdir(dir):
# 	if "data_angles" in filename:

# 		N += 1
# 		print(N)

# 		# if N == 10:
# 		# 	break

# 		with open(dir + filename, "r") as file:
# 			lines = file.readlines()
# 			for line in lines:
# 				ln = line.split()

# 				z = float(ln[2])
# 				theta = float(ln[0])
# 				phi = float(ln[1])

# 				if theta < 90:
# 					data[int(z)][int(theta)][int(phi)] += 1

# np.save("data.npy", data)


data = np.load("data.npy")

print(np.sum(data[0]))

plt.imshow(data[0])
plt.show()


I = []

for i in range(data.shape[0]):
	I.append(np.sum(data[i]))

I = np.array(I)

I = np.roll(I,-1)

plt.plot(I[::-1] / time / (np.pi * 100**2) / 24 / 60, lw = 3, label=r'$\theta$ = 0-90')

# plt.xlabel("Depth [m]")
# plt.ylabel("Muons / [day * len_m]")
# plt.grid(True, which='major', color='black', linewidth=0.8, linestyle='-')
# plt.grid(True, which='minor', color='gray', linewidth=0.4, linestyle='--')
# plt.yscale("log")
# plt.show()





I = []

for i in range(data.shape[0]):
	add = []
	for k in range(3):
		add.append(np.sum(data[i][30*k:30 + 30*k]))
	add = np.array(add)

	I.append(add)

I = np.array(I)


plt.plot(np.roll(I[:,0],-1)[::-1] / time / (np.pi * 100**2) / 24 / 60, label=r'$\theta$ = 0-30')

plt.plot(np.roll(I[:,1],-1)[::-1] / time / (np.pi * 100**2) / 24 / 60, label=r'$\theta$ = 30-60')

plt.plot(np.roll(I[:,2],-1)[::-1] / time / (np.pi * 100**2) / 24 / 60, label=r'$\theta$ = 60-90')


plt.legend(fontsize=15)
plt.xlabel("Depth [m]", fontsize = 15)
plt.ylabel("Muons / [min * m2]", fontsize = 15)
plt.grid(True, which='major', color='black', linewidth=0.8, linestyle='-')
plt.grid(True, which='minor', color='gray', linewidth=0.4, linestyle='--')
plt.yscale("log")
plt.tight_layout()

plt.tick_params(axis='both', which='major', labelsize=15)

plt.show()