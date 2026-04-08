import matplotlib.pyplot as plt
import numpy as np
plt.rcParams['font.sans-serif'] = ['TimesSimSun']
plt.rcParams['axes.unicode_minus'] = False
plt.rcParams['font.size'] = 12
plt.rcParams['axes.titlesize'] = 14
plt.rcParams['axes.labelsize'] = 14
plt.rcParams['xtick.labelsize'] = 12
plt.rcParams['ytick.labelsize'] = 12
plt.rcParams['legend.fontsize'] = 12
data_file = r'one_to_one_pairs.txt'

data = np.loadtxt(data_file, dtype=int)

heatmap = np.zeros((4, 4))

for x, y in data:
    heatmap[y - 4, x] += 1

plt.figure(figsize=(6, 5))
plt.imshow(heatmap, cmap='hot', interpolation='nearest', origin='upper')
plt.colorbar(label='计数')
plt.xlabel('X (0-3)')
plt.ylabel('Y (4-7)')
plt.title('符合分布热力图')
plt.xticks(range(4), ['0', '1', '2', '3'])
plt.yticks(range(4), ['4', '5', '6', '7'])

for i in range(4):
    for j in range(4):
        plt.text(j, i, int(heatmap[i, j]), ha='center', va='center', 
                color='white' if heatmap[i, j] > heatmap.max() / 2 else 'black')

plt.tight_layout()
plt.savefig(r'heatmap.png', dpi=300)
plt.show()
