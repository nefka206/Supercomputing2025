#!/bin/bash

echo "=== OpenMP Performance Analysis ==="
echo "1. Сбор данных"
echo

g++ -fopenmp -O2 -o collect_data collect_all_data.cpp mini-rt/src/minirt/*.cpp -I./mini-rt/include

if [ $? -eq 0 ]; then
    echo "Программа скомпилирована"
    
    echo "2. Запуск тестов"
    ./collect_data
    
    echo "3. Построение графиков"
    
    if python3 -c "import matplotlib" &>/dev/null; then
        python3 plot_all_graphs.py
    else
        echo "Matplotlib не установлен. Установите: pip install matplotlib"
        echo "Данные сохранены в performance_data.csv"
    fi
    
    echo "Готово!"
else
    echo "Ошибка компиляции"
fi