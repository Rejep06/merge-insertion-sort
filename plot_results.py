import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

# Настройка стиля
plt.style.use("seaborn-v0_8")
plt.rcParams["figure.figsize"] = (12, 8)
plt.rcParams["font.size"] = 12


def plot_individual_results():
    # Чтение данных
    random_df = pd.read_csv("random_results.csv")
    reverse_df = pd.read_csv("reverse_results.csv")
    almost_df = pd.read_csv("almost_results.csv")

    datasets = [
        (random_df, "Случайный массив", "random"),
        (reverse_df, "Обратно отсортированный", "reverse"),
        (almost_df, "Почти отсортированный", "almost"),
    ]

    # Цвета для разных threshold
    colors = ["blue", "green", "orange", "purple", "brown"]
    thresholds = [5, 10, 20, 30, 50]

    for df, title, filename in datasets:
        # График 1: Время выполнения
        plt.figure(figsize=(14, 8))

        # Merge Sort
        plt.plot(
            df["Size"],
            df["MergeSort"],
            "r-",
            linewidth=3,
            label="Merge Sort",
            alpha=0.9,
        )

        # Hybrid Sorts
        for i, threshold in enumerate(thresholds):
            plt.plot(
                df["Size"],
                df[f"Hybrid{threshold}"],
                color=colors[i],
                linewidth=2,
                label=f"Hybrid (threshold={threshold})",
                alpha=0.8,
            )

        plt.xlabel("Размер массива")
        plt.ylabel("Время выполнения (микросекунды)")
        plt.title(f"Время выполнения: {title}")
        plt.legend()
        plt.grid(True, alpha=0.3)
        plt.tight_layout()
        plt.savefig(f"time_{filename}.png", dpi=300, bbox_inches="tight")
        plt.show()

        # График 2: Сравнение threshold для малых размеров (до 10000)
        plt.figure(figsize=(14, 8))

        small_df = df[df["Size"] <= 10000]

        for i, threshold in enumerate(thresholds):
            plt.plot(
                small_df["Size"],
                small_df[f"Hybrid{threshold}"],
                color=colors[i],
                linewidth=2,
                label=f"Hybrid (threshold={threshold})",
                alpha=0.8,
            )

        plt.plot(
            small_df["Size"],
            small_df["MergeSort"],
            "r-",
            linewidth=3,
            label="Merge Sort",
            alpha=0.9,
        )

        plt.xlabel("Размер массива")
        plt.ylabel("Время выполнения (микросекунды)")
        plt.title(f"Сравнение для малых массивов: {title}")
        plt.legend()
        plt.grid(True, alpha=0.3)
        plt.tight_layout()
        plt.savefig(f"small_{filename}.png", dpi=300, bbox_inches="tight")
        plt.show()


def plot_threshold_comparison():
    """Сравнение разных threshold для каждого типа данных"""
    random_df = pd.read_csv("random_results.csv")
    reverse_df = pd.read_csv("reverse_results.csv")
    almost_df = pd.read_csv("almost_results.csv")

    thresholds = [5, 10, 20, 30, 50]
    colors = ["blue", "green", "orange", "purple", "brown"]

    # Выберем несколько ключевых размеров для анализа
    key_sizes = [1000, 5000, 10000, 50000, 100000]

    fig, axes = plt.subplots(2, 3, figsize=(18, 12))

    for idx, (size, df_list) in enumerate(
        [
            (1000, [random_df, reverse_df, almost_df]),
            (50000, [random_df, reverse_df, almost_df]),
        ]
    ):
        titles = ["Случайный", "Обратный", "Почти отсорт."]

        for i, (df, title) in enumerate(zip(df_list, titles)):
            if size in df["Size"].values:
                row = df[df["Size"] == size].iloc[0]

                # Время выполнения для разных threshold
                times = [row[f"Hybrid{th}"] for th in thresholds]

                axes[idx, i].bar(thresholds, times, color=colors, alpha=0.7)
                axes[idx, i].axhline(
                    y=row["MergeSort"],
                    color="red",
                    linestyle="--",
                    linewidth=2,
                    label=f'Merge Sort: {row["MergeSort"]:.0f} мкс',
                )

                axes[idx, i].set_xlabel("Threshold")
                axes[idx, i].set_ylabel("Время (микросекунды)")
                axes[idx, i].set_title(f"{title}, размер={size}")
                axes[idx, i].legend()
                axes[idx, i].grid(True, alpha=0.3)

    plt.tight_layout()
    plt.savefig("threshold_comparison.png", dpi=300, bbox_inches="tight")
    plt.show()


if __name__ == "__main__":
    plot_individual_results()
    plot_threshold_comparison()
