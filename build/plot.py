import csv
import os
import platform
import subprocess
import matplotlib.pyplot as plt

sizes = []
time_include = []
time_merge = []

# 1. Читаем данные из CSV
with open("../../../Downloads/EgorZakirovLab3 2/build/results.csv", mode="r", encoding="utf-8") as file:
    reader = csv.DictReader(file)
    for row in reader:
        sizes.append(int(row["Size"]))
        time_include.append(float(row["Method_Include_Time"]))
        time_merge.append(float(row["Method_Merge_Time"]))

# 2. Строим график
plt.figure(figsize=(10, 6))
plt.plot(sizes, time_include, marker="o", linewidth=2, label="Метод Include")
plt.plot(sizes, time_merge, marker="s", linewidth=2, label="Метод Merge")

plt.title("Сравнение скорости работы методов сортировки", fontsize=14)
plt.xlabel("Объём данных (количество элементов)", fontsize=12)
plt.ylabel("Время выполнения (секунды)", fontsize=12)
plt.grid(True, linestyle="--", alpha=0.7)
plt.legend(fontsize=11)
plt.tight_layout()

# 3. Сохраняем график в файл
output_image = "chart.png"
plt.savefig(output_image, dpi=300)

# 4. Открываем сохранённый файл системной программой
system_name = platform.system()
if system_name == "Windows":
    os.startfile(output_image)
elif system_name == "Darwin":  # macOS
    subprocess.run(["open", output_image])
else:  # Linux
    subprocess.run(["xdg-open", output_image])

# Дополнительно можно показать интерактивное окно matplotlib:
# plt.show()
