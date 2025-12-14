import pandas as pd
import matplotlib.pyplot as plt
import sys

def plot_qkd():
    try:
        df = pd.read_csv('qkd_results.csv')
    except FileNotFoundError:
        print("Error: qkd_results.csv not found. Run the simulation first.")
        return

    plt.figure(figsize=(10, 6))

    plt.plot(df['eve_rate'], df['qber'], marker='o', linestyle='-', color='b', label='Simulated QBER')

    plt.plot(df['eve_rate'], df['eve_rate']/2 + 0.01, linestyle='--', color='r', alpha=0.5, label='Theoretical QBER (y=x/2 + 0.01)')
    
    plt.title('QKD Security: Quantum Bit Error Rate (QBER) vs Eavesdropping')
    plt.xlabel('Eavesdropping Intensity (Eve Presence Probability)')
    plt.ylabel('QBER (Error Rate in Sifted Keys)')
    plt.grid(True)
    plt.legend()

    plt.axhline(y=0.11, color='g', linestyle=':', label='Security Threshold (~11%)')
    plt.legend()
    
    output_file = 'qkd_viz.png'
    plt.savefig(output_file)
    print(f"Visualization saved to {output_file}")

if __name__ == "__main__":
    plot_qkd()