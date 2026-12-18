import csv
import os
import argparse
import math
import matplotlib.pyplot as plt


def read_file(source_file):
    results=[]
    with open(source_file, 'r', newline='') as file:
        reader=csv.DictReader(file)
        for row in reader:
            results.append(row)
    return results


def create_graph(results, path_save, value_name, file_name, title, y_label, theory):
    cases=['random', 'sorted', 'reversed']
    case_titles=['Случайные массивы', 'Отсортированный массив', 'Обратно отсортированный массив']
    algorithms=['Bubble Sort', 'Shaker Sort', 'Natural Two-Way Merge Sort']
    fig, ax=plt.subplots(1, 3, figsize=(15, 6))

    for i in range(3):
        for algorithm in algorithms:
            sizes=[]
            values=[]
            for row in results:
                if row['case']==cases[i] and row['algorithm']==algorithm:
                    sizes.append(int(row['size']))
                    values.append(float(row[value_name]))
            if len(sizes)>0:
                ax[i].plot(sizes, values, marker='o', label=algorithm)
                if theory:
                    theoretical=[]
                    for size in sizes:
                        if cases[i]=='sorted':
                            theoretical.append(size)
                        elif algorithm=='Natural Two-Way Merge Sort':
                            theoretical.append(size*math.log2(size))
                        else:
                            theoretical.append(size*size)
                    factor=values[0]/theoretical[0]
                    for j in range(len(theoretical)):
                        theoretical[j]=theoretical[j]*factor
                    ax[i].plot(sizes, theoretical, '--', label=algorithm+' theory')
        ax[i].set_title(case_titles[i])
        ax[i].set_xlabel('Размер массива')
        ax[i].set_ylabel(y_label)
        ax[i].grid(True)
        ax[i].legend(fontsize=7)

    fig.suptitle(title)
    plt.tight_layout()
    path_save_file=os.path.join(path_save, file_name)
    plt.savefig(path_save_file)
    plt.close(fig)
    print(f'График сохранён: {path_save_file}')


def main():
    parser=argparse.ArgumentParser(
        description='Построение графиков сортировок'
    )
    parser.add_argument('path_results', help='Путь к файлу results.csv')
    parser.add_argument('path_save', help='Путь для сохранения графиков')
    args=parser.parse_args()
    abs_path_results=os.path.abspath(args.path_results)
    abs_path_save=os.path.abspath(args.path_save)
    if not os.path.isfile(abs_path_results):
        raise FileNotFoundError('Файл results.csv не найден')
    os.makedirs(abs_path_save, exist_ok=True)
    results=read_file(abs_path_results)
    create_graph(results, abs_path_save, 'cn_c', 'comparison_counts.png',
                 'Количество сравнений', 'Количество сравнений', True)
    create_graph(results, abs_path_save, 'cy_c', 'copy_counts.png',
                 'Количество копирований', 'Количество копирований', False)


if __name__=='__main__':
    main()
