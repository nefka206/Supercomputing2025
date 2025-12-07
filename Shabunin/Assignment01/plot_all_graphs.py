import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import sys
import os

if not os.path.exists('performance_data.csv'):
    print("Файл performance_data.csv не найден!")
    sys.exit(1)

df = pd.read_csv('performance_data.csv')

results = df.groupby(['threads', 'schedule'])['time'].mean().unstack()

print("=== АНАЛИЗ ДАННЫХ ===")
print("\nСреднее время выполнения (секунды):")
print(results.round(3))

os.makedirs('graphs', exist_ok=True)

colors = plt.cm.Set3(np.linspace(0, 1, len(results.columns)))

plt.figure(figsize=(12, 8))
for i, schedule in enumerate(results.columns):
    plt.plot(results.index, results[schedule], 'o-', linewidth=2, 
             markersize=8, label=schedule, color=colors[i])

plt.xlabel('Количество потоков', fontsize=12)
plt.ylabel('Время выполнения (секунды)', fontsize=12)
plt.title('Сравнение времени выполнения разных schedule стратегий', fontsize=14, fontweight='bold')
plt.legend(fontsize=10)
plt.grid(True, alpha=0.3)
plt.xticks(results.index)
plt.tight_layout()
plt.savefig('graphs/01_time_comparison.png', dpi=300)

plt.figure(figsize=(12, 8))
plt.plot(results.index, results.index, 'k--', linewidth=2, label='Идеальное ускорение')

for i, schedule in enumerate(results.columns):
    speedup = results[schedule].iloc[0] / results[schedule]
    plt.plot(results.index, speedup, 'o-', linewidth=2, 
             markersize=8, label=f'{schedule}', color=colors[i])

plt.xlabel('Количество потоков', fontsize=12)
plt.ylabel('Ускорение (Speedup)', fontsize=12)
plt.title('Ускорение разных schedule стратегий', fontsize=14, fontweight='bold')
plt.legend(fontsize=10)
plt.grid(True, alpha=0.3)
plt.xticks(results.index)
plt.tight_layout()
plt.savefig('graphs/02_speedup_comparison.png', dpi=300)

plt.figure(figsize=(12, 8))
plt.axhline(y=1.0, color='k', linestyle='--', linewidth=2, label='Идеальная эффективность')

for i, schedule in enumerate(results.columns):
    speedup = results[schedule].iloc[0] / results[schedule]
    efficiency = speedup / results.index
    plt.plot(results.index, efficiency, 'o-', linewidth=2, 
             markersize=8, label=f'{schedule}', color=colors[i])

plt.xlabel('Количество потоков', fontsize=12)
plt.ylabel('Эффективность (Efficiency)', fontsize=12)
plt.title('Эффективность разных schedule стратегий', fontsize=14, fontweight='bold')
plt.legend(fontsize=10)
plt.grid(True, alpha=0.3)
plt.xticks(results.index)
plt.tight_layout()
plt.savefig('graphs/03_efficiency_comparison.png', dpi=300)

for threads in results.index:
    best_strategy = results.loc[threads].idxmin()
    best_time = results.loc[threads].min()
    speedup = results.loc[1, best_strategy] / best_time
    efficiency = speedup / threads
    
    print(f"\nДля {threads} потоков:")
    print(f"  Лучшая стратегия: {best_strategy}")
    print(f"  Время: {best_time:.3f} сек")
    print(f"  Ускорение: {speedup:.2f}x")
    print(f"  Эффективность: {efficiency:.2%}")

plt.show()