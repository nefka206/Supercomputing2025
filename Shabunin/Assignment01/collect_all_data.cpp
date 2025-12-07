#include "mini-rt/src/minirt/minirt.h"
#include <omp.h>
#include <cmath>
#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>

using namespace minirt;

void initScene(Scene &scene) {
    // ... (та же функция initScene что и раньше)
    Color red {1, 0.2, 0.2};
    Color blue {0.2, 0.2, 1};
    Color green {0.2, 1, 0.2};
    Color white {0.8, 0.8, 0.8};
    Color yellow {1, 1, 0.2};

    Material metallicRed {red, white, 50};
    Material mirrorBlack {Color {0.0}, Color {0.9}, 1000};
    Material matteWhite {Color {0.7}, Color {0.3}, 1};
    Material metallicYellow {yellow, white, 250};
    Material greenishGreen {green, 0.5, 0.5};

    Material transparentGreen {green, 0.8, 0.2};
    transparentGreen.makeTransparent(1.0, 1.03);
    Material transparentBlue {blue, 0.4, 0.6};
    transparentBlue.makeTransparent(0.9, 0.7);

    scene.addSphere(Sphere {{0, -2, 7}, 1, transparentBlue});
    scene.addSphere(Sphere {{-3, 2, 11}, 2, metallicRed});
    scene.addSphere(Sphere {{0, 2, 8}, 1, mirrorBlack});
    scene.addSphere(Sphere {{1.5, -0.5, 7}, 1, transparentGreen});
    scene.addSphere(Sphere {{-2, -1, 6}, 0.7, metallicYellow});
    scene.addSphere(Sphere {{2.2, 0.5, 9}, 1.2, matteWhite});
    scene.addSphere(Sphere {{4, -1, 10}, 0.7, metallicRed});

    scene.addLight(PointLight {{-15, 0, -15}, white});
    scene.addLight(PointLight {{1, 1, 0}, blue});
    scene.addLight(PointLight {{0, -10, 6}, red});

    scene.setBackground({0.05, 0.05, 0.08});
    scene.setAmbient({0.1, 0.1, 0.1});
    scene.setRecursionLimit(20);

    scene.setCamera(Camera {{0, 0, -20}, {0, 0, 0}});
}

int main() {
    const int width = 800;
    const int height = 800;
    const int samples = 3;
    
    Scene scene;
    initScene(scene);

    const double backgroundSizeX = 4;
    const double backgroundSizeY = 4;
    const double backgroundDistance = 15;
    const double viewPlaneDistance = 5;
    const double viewPlaneSizeX = backgroundSizeX * viewPlaneDistance / backgroundDistance;
    const double viewPlaneSizeY = backgroundSizeY * viewPlaneDistance / backgroundDistance;

    ViewPlane viewPlane {width, height, viewPlaneSizeX, viewPlaneSizeY, viewPlaneDistance};
    
    // Открываем файл для записи данных
    std::ofstream data_file("performance_data.csv");
    data_file << "threads,schedule,time\n";
    
    // Стратегии для тестирования
    std::vector<std::string> schedules = {"static", "static_chunk", "dynamic", "guided", "static_collapse", "dynamic_collapse"};
    std::vector<int> thread_counts = {1, 2, 4, 8};
    
    std::cout << "=== Сбор данных для графиков ===" << std::endl;
    std::cout << "Сохраняю данные в performance_data.csv" << std::endl;
    
    for (int threads : thread_counts) {
        omp_set_num_threads(threads);
        std::cout << "\n--- Потоков: " << threads << " ---" << std::endl;
        
        for (int sched_idx = 0; sched_idx < schedules.size(); sched_idx++) {
            Image image(width, height);
            double start = omp_get_wtime();
            
            switch(sched_idx) {
                case 0: // static
                    #pragma omp parallel for schedule(static)
                    for(int x = 0; x < width; x++)
                    for(int y = 0; y < height; y++) {
                        image.set(x, y, viewPlane.computePixel(scene, x, y, samples));
                    }
                    break;
                    
                case 1: // static_chunk
                    #pragma omp parallel for schedule(static, 16)
                    for(int x = 0; x < width; x++)
                    for(int y = 0; y < height; y++) {
                        image.set(x, y, viewPlane.computePixel(scene, x, y, samples));
                    }
                    break;
                    
                case 2: // dynamic
                    #pragma omp parallel for schedule(dynamic, 8)
                    for(int x = 0; x < width; x++)
                    for(int y = 0; y < height; y++) {
                        image.set(x, y, viewPlane.computePixel(scene, x, y, samples));
                    }
                    break;
                    
                case 3: // guided
                    #pragma omp parallel for schedule(guided, 4)
                    for(int x = 0; x < width; x++)
                    for(int y = 0; y < height; y++) {
                        image.set(x, y, viewPlane.computePixel(scene, x, y, samples));
                    }
                    break;
                    
                case 4: // static_collapse
                    #pragma omp parallel for schedule(static) collapse(2)
                    for(int x = 0; x < width; x++)
                    for(int y = 0; y < height; y++) {
                        image.set(x, y, viewPlane.computePixel(scene, x, y, samples));
                    }
                    break;
                    
                case 5: // dynamic_collapse
                    #pragma omp parallel for schedule(dynamic) collapse(2)
                    for(int x = 0; x < width; x++)
                    for(int y = 0; y < height; y++) {
                        image.set(x, y, viewPlane.computePixel(scene, x, y, samples));
                    }
                    break;
            }
            
            double end = omp_get_wtime();
            double time = end - start;
            
            // Записываем в файл
            data_file << threads << "," << schedules[sched_idx] << "," << std::fixed << std::setprecision(6) << time << "\n";
            
            std::cout << schedules[sched_idx] << ": " << time << " секунд" << std::endl;
        }
    }
    
    data_file.close();
    
    // Сохраняем изображение
    Image final_image(width, height);
    #pragma omp parallel for schedule(static, 16)
    for(int x = 0; x < width; x++) {
        for(int y = 0; y < height; y++) {
            final_image.set(x, y, viewPlane.computePixel(scene, x, y, samples));
        }
    }
    
    final_image.saveJPEG("final_result.jpg");
    std::cout << "\n✅ Данные сохранены в performance_data.csv" << std::endl;
    std::cout << "✅ Изображение сохранено как final_result.jpg" << std::endl;
    
    return 0;
}