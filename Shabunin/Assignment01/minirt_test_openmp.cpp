
/*#include "mini-rt/src/minirt/minirt.h"
#include <omp.h>
#include <cmath>
#include <iostream>
#include <vector>

using namespace minirt;

void initScene(Scene &scene) {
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

int main(int argc, char **argv) {
    int width = 800;
    int height = 800;
    int samples = 3;
    int threads = 4;
    
    if (argc > 1) width = std::stoi(argv[1]);
    if (argc > 2) height = std::stoi(argv[2]);
    if (argc > 3) samples = std::stoi(argv[3]);
    if (argc > 4) threads = std::stoi(argv[4]);
    
    omp_set_num_threads(threads);
    
    Scene scene;
    initScene(scene);

    const double backgroundSizeX = 4;
    const double backgroundSizeY = 4;
    const double backgroundDistance = 15;
    const double viewPlaneDistance = 5;
    const double viewPlaneSizeX = backgroundSizeX * viewPlaneDistance / backgroundDistance;
    const double viewPlaneSizeY = backgroundSizeY * viewPlaneDistance / backgroundDistance;

    ViewPlane viewPlane {width, height, viewPlaneSizeX, viewPlaneSizeY, viewPlaneDistance};
    
    std::cout << "=== OpenMP Schedule Testing ===" << std::endl;
    std::cout << "Image: " << width << "x" << height << std::endl;
    std::cout << "Samples: " << samples << std::endl;
    std::cout << "Threads: " << threads << std::endl;
    std::cout << "===============================" << std::endl;
    
    const char* schedule_names[] = {
        "static", "static, chunk=16", "dynamic, chunk=8", 
        "guided, chunk=4", "static, collapse(2)", "dynamic, collapse(2)"
    };
    
    for (int i = 0; i < 6; i++) {
        Image image(width, height);
        double start = omp_get_wtime();
        
        switch(i) {
            case 0: // static
                #pragma omp parallel for schedule(static)
                for(int x = 0; x < width; x++)
                for(int y = 0; y < height; y++) {
                    image.set(x, y, viewPlane.computePixel(scene, x, y, samples));
                }
                break;
                
            case 1: // static, chunk=16
                #pragma omp parallel for schedule(static, 16)
                for(int x = 0; x < width; x++)
                for(int y = 0; y < height; y++) {
                    image.set(x, y, viewPlane.computePixel(scene, x, y, samples));
                }
                break;
                
            case 2: // dynamic, chunk=8
                #pragma omp parallel for schedule(dynamic, 8)
                for(int x = 0; x < width; x++)
                for(int y = 0; y < height; y++) {
                    image.set(x, y, viewPlane.computePixel(scene, x, y, samples));
                }
                break;
                
            case 3: // guided, chunk=4
                #pragma omp parallel for schedule(guided, 4)
                for(int x = 0; x < width; x++)
                for(int y = 0; y < height; y++) {
                    image.set(x, y, viewPlane.computePixel(scene, x, y, samples));
                }
                break;
                
            case 4: // static с collapse
                #pragma omp parallel for schedule(static) collapse(2)
                for(int x = 0; x < width; x++)
                for(int y = 0; y < height; y++) {
                    image.set(x, y, viewPlane.computePixel(scene, x, y, samples));
                }
                break;
                
            case 5: // dynamic с collapse
                #pragma omp parallel for schedule(dynamic) collapse(2)
                for(int x = 0; x < width; x++)
                for(int y = 0; y < height; y++) {
                    image.set(x, y, viewPlane.computePixel(scene, x, y, samples));
                }
                break;
        }
        
        double end = omp_get_wtime();
        double time = end - start;
        
        std::cout << schedule_names[i] << ": " << time << " seconds" << std::endl;
    }
    
    Image final_image(width, height);
    #pragma omp parallel for schedule(static)
    for(int x = 0; x < width; x++)
    for(int y = 0; y < height; y++) {
        final_image.set(x, y, viewPlane.computePixel(scene, x, y, samples));
    }
    
    final_image.saveJPEG("omp_test_result.jpg");
    std::cout << "\nImage saved as omp_test_result.jpg" << std::endl;
    
    return 0;
}*/

#include "mini-rt/src/minirt/minirt.h"
#include <omp.h>
#include <cmath>
#include <iostream>

using namespace minirt;

void initScene(Scene &scene) {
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

int main(int argc, char **argv) {
    int width = 800;
    int height = 800;
    int samples = 3;
    
    if (argc > 1) width = std::stoi(argv[1]);
    if (argc > 2) height = std::stoi(argv[2]);
    if (argc > 3) samples = std::stoi(argv[3]);
    
    Scene scene;
    initScene(scene);

    const double backgroundSizeX = 4;
    const double backgroundSizeY = 4;
    const double backgroundDistance = 15;
    const double viewPlaneDistance = 5;
    const double viewPlaneSizeX = backgroundSizeX * viewPlaneDistance / backgroundDistance;
    const double viewPlaneSizeY = backgroundSizeY * viewPlaneDistance / backgroundDistance;

    ViewPlane viewPlane {width, height, viewPlaneSizeX, viewPlaneSizeY, viewPlaneDistance};
    
    std::cout << "=== OpenMP Performance Study ===" << std::endl;
    std::cout << "Image: " << width << "x" << height << std::endl;
    std::cout << "Samples: " << samples << std::endl;
    std::cout << "Testing schedule: static, chunk=16 (best from Step 2)" << std::endl;
    std::cout << "=====================================================" << std::endl;
    int thread_counts[] = {1, 2, 4, 8}; 
    double times[4] = {0};
    
    for (int i = 0; i < 4; i++) {
        int threads = thread_counts[i];
        omp_set_num_threads(threads);
        
        Image image(width, height);
        double start = omp_get_wtime();
        
        #pragma omp parallel for schedule(static, 16)
        for(int x = 0; x < width; x++) {
            for(int y = 0; y < height; y++) {
                const auto color = viewPlane.computePixel(scene, x, y, samples);
                image.set(x, y, color);
            }
        }
        
        double end = omp_get_wtime();
        times[i] = end - start;
        
        std::cout << "Threads: " << threads << " | Time: " << times[i] << " seconds" << std::endl;
    }
    
    std::cout << "\n=== Speedup and Efficiency ===" << std::endl;
    std::cout << "Threads | Time (s) | Speedup | Efficiency" << std::endl;
    std::cout << "--------|----------|---------|-----------" << std::endl;
    
    double base_time = times[0];  
    
    for (int i = 0; i < 4; i++) {
        double time = times[i];
        double speedup = base_time / time;
        double efficiency = speedup / thread_counts[i];
        
        std::cout << thread_counts[i] << "      | "
                  << time << " | " 
                  << speedup << "   | " 
                  << efficiency << std::endl;
    }
    
    Image final_image(width, height);
    #pragma omp parallel for schedule(static, 16)
    for(int x = 0; x < width; x++) {
        for(int y = 0; y < height; y++) {
            const auto color = viewPlane.computePixel(scene, x, y, samples);
            final_image.set(x, y, color);
        }
    }
    
    final_image.saveJPEG("performance_study.jpg");
    std::cout << "\nImage saved as performance_study.jpg" << std::endl;
    
    return 0;
}