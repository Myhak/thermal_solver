# visualize_temperature.py
import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import numpy as np

# === Шаг 1: Загрузка данных ===
print("📂 Загружаем данные...")
df = pd.read_csv("temperature_field.csv")
print(f"✅ Данные загружены. Всего точек: {len(df)}")

# === Шаг 2: Определяем размеры сетки ===
nx = df['i'].nunique()
ny = df['j'].nunique()
nz = df['k'].nunique()
print(f"📏 Размер сетки: {nx} x {ny} x {nz}")

# === Шаг 3: Визуализация среза по Z (например, средний слой) ===
z_slice = nz // 2  # Берём центральный срез по Z
print(f"✂️  Строим срез при k = {z_slice}")

slice_df = df[df['k'] == z_slice].pivot(index='i', columns='j', values='Temperature')

plt.figure(figsize=(10, 8))
sns.heatmap(
    slice_df,
    annot=False,
    cmap="coolwarm",        # Синий → красный: холод → жар
    cbar_kws={'label': 'Температура (°C)'},
    square=True
)
plt.title(f"Распределение температуры (срез по Z = {z_slice})")
plt.xlabel("Индекс Y")
plt.ylabel("Индекс X")
plt.tight_layout()
plt.savefig("temperature_slice_z.png", dpi=150)
plt.show()

# === Шаг 4: График профиля температуры вдоль оси X (в центре Y и Z) ===
center_j = ny // 2
center_k = nz // 2

profile_df = df[(df['j'] == center_j) & (df['k'] == center_k)].sort_values('i')

plt.figure(figsize=(10, 6))
plt.plot(profile_df['i'], profile_df['Temperature'], 'o-', linewidth=2, markersize=6)
plt.title(f"Профиль температуры вдоль оси X (Y={center_j}, Z={center_k})")
plt.xlabel("Индекс X")
plt.ylabel("Температура (°C)")
plt.grid(True, linestyle='--', alpha=0.7)
plt.tight_layout()
plt.savefig("temperature_profile_x.png", dpi=150)
plt.show()

# === Шаг 5: (Опционально) 3D-поверхность среза ===
from mpl_toolkits.mplot3d import Axes3D

fig = plt.figure(figsize=(12, 8))
ax = fig.add_subplot(111, projection='3d')

X = slice_df.columns.values  # j
Y = slice_df.index.values    # i
X, Y = np.meshgrid(X, Y)
Z = slice_df.values          # Temperature

surf = ax.plot_surface(X, Y, Z, cmap="coolwarm", edgecolor='none')
ax.set_title(f"3D поверхность температуры (Z={z_slice})")
ax.set_xlabel("Y")
ax.set_ylabel("X")
ax.set_zlabel("Температура")
fig.colorbar(surf, shrink=0.5, aspect=5, label='Температура (°C)')
plt.tight_layout()
plt.savefig("temperature_3d_surface.png", dpi=150)
plt.show()

print("✅ Все графики сохранены: temperature_slice_z.png, temperature_profile_x.png, temperature_3d_surface.png")