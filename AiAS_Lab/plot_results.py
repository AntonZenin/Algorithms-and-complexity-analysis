import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import seaborn as sns


plt.style.use('seaborn-v0_8')
sns.set_palette("husl")

def plot_experiment_3_1():
    """Graph for experiment 3.1"""
    df = pd.read_csv('experiment_3_1.csv')
    
    
    sparse = df[df['graph_type'] == 'sparse']
    dense = df[df['graph_type'] == 'dense']
    
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(15, 6))
    
    
    ax1.plot(sparse['n'], sparse['time_heap'], 'o-', label='d-heap', linewidth=2)
    ax1.plot(sparse['n'], sparse['time_mark'], 's-', label='Labels', linewidth=2)
    ax1.set_xlabel('Number of vertices (n)')
    ax1.set_ylabel('Time (seconds)')
    ax1.set_title('Time dependence on n (m ~ n2/10)')
    ax1.legend()
    ax1.grid(True, alpha=0.3)
    
    
    ax2.plot(dense['n'], dense['time_heap'], 'o-', label='d-heap', linewidth=2)
    ax2.plot(dense['n'], dense['time_mark'], 's-', label='Labels', linewidth=2)
    ax2.set_xlabel('Number of vertices (n)')
    ax2.set_ylabel('Time (seconds)')
    ax2.set_title('Time dependence on n (m ~ n^2)')
    ax2.legend()
    ax2.grid(True, alpha=0.3)
    
    plt.tight_layout()
    plt.savefig('experiment_3_1.png', dpi=300, bbox_inches='tight')
    plt.show()
    
    
    plt.figure(figsize=(10, 6))
    acceleration_sparse = sparse['time_mark'] / sparse['time_heap']
    acceleration_dense = dense['time_mark'] / dense['time_heap']
    
    plt.plot(sparse['n'], acceleration_sparse, 'o-', label='m ~ n^2/10', linewidth=2)
    plt.plot(dense['n'], acceleration_dense, 's-', label='m ~ n^2', linewidth=2)
    plt.axhline(y=1, color='red', linestyle='--', alpha=0.7, label='Equal speed')
    plt.xlabel('Number of vertices (n)')
    plt.ylabel('Time relation (Labels / d-heap)')
    plt.title('Speeding up the 3-heap algorithm relative to labels')
    plt.legend()
    plt.grid(True, alpha=0.3)
    plt.savefig('acceleration_3_1.png', dpi=300, bbox_inches='tight')
    plt.show()

def plot_experiment_3_2():
    """Graph for experiment 3_2"""
    df = pd.read_csv('experiment_3_2.csv')
    
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(15, 6))
    
   
    m_100n = df[df['graph_type'] == '100n']
    m_1000n = df[df['graph_type'] == '1000n']
    
   
    ax1.plot(m_100n['n'], m_100n['time_heap'], 'o-', label='d-heap', linewidth=2)
    ax1.plot(m_100n['n'], m_100n['time_mark'], 's-', label='Labels', linewidth=2)
    ax1.set_xlabel('Number of vertices (n)')
    ax1.set_ylabel('Time (seconds)')
    ax1.set_title('Time dependence on n (m ~ 100n)')
    ax1.legend()
    ax1.grid(True, alpha=0.3)
    
    
    ax2.plot(m_1000n['n'], m_1000n['time_heap'], 'o-', label='d-heap', linewidth=2)
    ax2.plot(m_1000n['n'], m_1000n['time_mark'], 's-', label='Labels', linewidth=2)
    ax2.set_xlabel('Number of vertices (n)')
    ax2.set_ylabel('Time (seconds)')
    ax2.set_title('Time dependence on n (m ~ 1000n)')
    ax2.legend()
    ax2.grid(True, alpha=0.3)
    
    plt.tight_layout()
    plt.savefig('experiment_3_2.png', dpi=300, bbox_inches='tight')
    plt.show()

def plot_experiment_3_3():
    """Graph for experiment 3_3"""
    df = pd.read_csv('experiment_3_3.csv')
    
    plt.figure(figsize=(10, 6))
    plt.plot(df['m'], df['time_heap'], 'o-', label='d-heap', linewidth=2)
    plt.plot(df['m'], df['time_mark'], 's-', label='Labels', linewidth=2)
    plt.xlabel('Number of edges (m)')
    plt.ylabel('Time (seconds)')
    plt.title('Time dependence on m (n = 10000)')
    plt.legend()
    plt.grid(True, alpha=0.3)
    plt.savefig('experiment_3_3.png', dpi=300, bbox_inches='tight')
    plt.show()

def plot_experiment_3_4():
    """Graph for experiment 3_4"""
    df_a = pd.read_csv('experiment_3_4_a.csv')
    df_b = pd.read_csv('experiment_3_4_b.csv')
    
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(15, 6))
    
    
    ax1.plot(df_a['r'], df_a['time_heap'], 'o-', label='d-heap', linewidth=2)
    ax1.plot(df_a['r'], df_a['time_mark'], 's-', label='Labels', linewidth=2)
    ax1.set_xlabel('Max weight of the edge (r)')
    ax1.set_ylabel('Time (seconds)')
    ax1.set_title('Time dependence on r (m ~ n^2)')
    ax1.legend()
    ax1.grid(True, alpha=0.3)
    
    
    ax2.plot(df_b['r'], df_b['time_heap'], 'o-', label='d-heap', linewidth=2)
    ax2.plot(df_b['r'], df_b['time_mark'], 's-', label='Labels', linewidth=2)
    ax2.set_xlabel('Max weight of the edge (r)')
    ax2.set_ylabel('Time (seconds)')
    ax2.set_title('Time dependence on r (m ~ 1000n)')
    ax2.legend()
    ax2.grid(True, alpha=0.3)
    
    plt.tight_layout()
    plt.savefig('experiment_3_4.png', dpi=300, bbox_inches='tight')
    plt.show()

def main():
    """Main function"""
    print("Creating graphs for experiments...")
    
    try:
        plot_experiment_3_1()
        print(" Graph 3.1 completed")
    except Exception as e:
        print(f" Error 3.1: {e}")
    
    try:
        plot_experiment_3_2()
        print(" Graph 3.2 completed")
    except Exception as e:
        print(f" Error 3.2: {e}")
    
    try:
        plot_experiment_3_3()
        print(" Graph 3.3 completed")
    except Exception as e:
        print(f" Error 3.3: {e}")
    
    try:
        plot_experiment_3_4()
        print(" Graph 3.4 completed")
    except Exception as e:
        print(f" Error 3.4: {e}")
    
    print("All graphs saved in PNG files!")

if __name__ == "__main__":
    main()