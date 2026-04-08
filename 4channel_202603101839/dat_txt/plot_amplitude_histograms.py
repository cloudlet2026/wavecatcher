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
def read_amplitudes(filename):
    """读取幅度数据文件"""
    data = []
    with open(filename, 'r') as f:
        for line in f:
            line = line.strip()
            if line:
                data.append(float(line))
    return np.array(data)

def plot_amplitude_histograms():
    # 读取4个通道的数据
    ch0_data = read_amplitudes('ch0_amplitudes.txt')
    ch1_data = read_amplitudes('ch1_amplitudes.txt')
    ch2_data = read_amplitudes('ch2_amplitudes.txt')
    ch3_data = read_amplitudes('ch3_amplitudes.txt')
    
    print(f"CH0: {len(ch0_data)} entries")
    print(f"CH1: {len(ch1_data)} entries")
    print(f"CH2: {len(ch2_data)} entries")
    print(f"CH3: {len(ch3_data)} entries")
    
    # 定义颜色、标题和数据
    colors = ['red', 'blue', 'green', 'magenta']
    titles = ['CH0', 'CH1', 
              'CH2', 'CH3']
    data_list = [ch0_data, ch1_data, ch2_data, ch3_data]
    filenames = ['ch0_histogram.png', 'ch1_histogram.png', 
                 'ch2_histogram.png', 'ch3_histogram.png']
    
    # 分别为每个通道创建独立的图
    for i, (data, color, title, filename) in enumerate(zip(data_list, colors, titles, filenames)):
        # 创建新窗口
        fig, ax = plt.subplots(figsize=(6, 4))
        
        # 绘制直方图（无填充，只有边框）
        ax.hist(data, bins=100, range=(30, 100), 
                histtype='step', color=color, linewidth=2, 
                edgecolor=color, facecolor='none')
        
        # 设置标题和标签
        ax.set_title(title,  fontweight='bold')
        ax.set_xlabel('幅度')
        ax.set_ylabel('计数')
        ax.grid(True, alpha=0.3, linestyle='--')
        
        # 添加统计信息
        mean_val = np.mean(data)
        std_val = np.std(data)
        ax.text(0.95, 0.95, f'Entries: {len(data)}\nMean: {mean_val:.2f}\nStd: {std_val:.2f}',
                transform=ax.transAxes, fontsize=10, verticalalignment='top',
                horizontalalignment='right', bbox=dict(boxstyle='round', 
                facecolor='wheat', alpha=0.5))
        
        plt.tight_layout()
        plt.savefig(filename, dpi=150, bbox_inches='tight')
        print(f"Saved: {filename}")
        plt.close(fig)  # 关闭当前图，避免内存占用
    
    # 创建第二个图：4通道计数对比
    fig2, ax2 = plt.subplots(figsize=(6, 4))
    
    channels = ['CH0', 'CH1', 'CH2', 'CH3']
    counts = [len(ch0_data), len(ch1_data), len(ch2_data), len(ch3_data)]
    colors_bar = ['red', 'blue', 'green', 'magenta']
    
    bars = ax2.bar(channels, counts, color=colors_bar, alpha=0.7, edgecolor='black', linewidth=1.5)
    
    # 在柱子上显示数值
    for bar, count in zip(bars, counts):
        height = bar.get_height()
        ax2.text(bar.get_x() + bar.get_width()/2., height + 10,
                f'{count}', ha='center', va='bottom', fontsize=11, fontweight='bold')
    
    ax2.set_title('4通道事件计数',  fontweight='bold')
    ax2.set_xlabel('通道')
    ax2.set_ylabel('计数')
    ax2.grid(True, alpha=0.3, axis='y', linestyle='--')
    
    plt.tight_layout()
    plt.savefig('4channel_channel_count.png', dpi=150, bbox_inches='tight')
    print("\n所有直方图生成成功")
    
    # 创建第三个图：4通道幅度叠加
    fig3, ax3 = plt.subplots(figsize=(6, 4))
    
    for data, color, label in zip(data_list, colors, channels):
        ax3.hist(data, bins=100, range=(30, 100), histtype='step', 
                color=color, linewidth=2, label=label, alpha=0.8)
    
    ax3.set_title('4通道幅度叠加直方图',  fontweight='bold')
    ax3.set_xlabel('幅度')
    ax3.set_ylabel('计数')
    ax3.legend(loc='upper right', fontsize=10)
    ax3.grid(True, alpha=0.3, linestyle='--')
    
    plt.tight_layout()
    plt.savefig('4channel_amplitude_overlay.png', dpi=150, bbox_inches='tight')
    print("\n所有直方图生成成功")
    
    print("\n所有直方图生成成功")
    plt.show()

if __name__ == "__main__":
    plot_amplitude_histograms()
