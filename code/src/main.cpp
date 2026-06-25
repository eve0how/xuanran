#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <iostream>

#include "scene_parser.hpp"
#include "image.hpp"
#include "camera.hpp"
#include "group.hpp"
#include "light.hpp"

#include <string>

using namespace std;

int main(int argc, char *argv[]) {
    for (int argNum = 1; argNum < argc; ++argNum) {
        std::cout << "Argument " << argNum << " is: " << argv[argNum] << std::endl;
    }

    if (argc != 3) {
        cout << "Usage: ./bin/PA1 <input scene file> <output bmp file>" << endl;
        return 1;
    }
    string inputFile = argv[1];
    string outputFile = argv[2];  // only bmp is allowed.

    // TODO: Main RayCasting Logic
    // First, parse the scene using SceneParser.
    // Then loop over each pixel in the image, shooting a ray
    // through that pixel and finding its intersection with
    // the scene.  Write the color at the intersection to that
    // pixel in your output image.
    // Done
    SceneParser scene(inputFile.c_str()); // 解析场景文件
    Camera* camera = scene.getCamera(); // 获取相机参数
    Image dImg(camera->getWidth(), camera->getHeight()); // 创建图像对象，大小与相机分辨率一致
    for(int x = 0; x < camera->getWidth(); x++){
        for(int y = 0; y < camera->getHeight(); y++){ // 遍历每个像素
            Vector3f finalColor = Vector3f::ZERO; // 初始化最终颜色为黑色
            Ray canRay = scene.getCamera()->generateRay(Vector2f(x, y)); // 生成从相机出发，穿过像素(x, y)的射线
            Group* baseGroup = scene.getGroup(); // 获取场景中的对象组
            Hit hit;
            bool isIntersect = baseGroup -> intersect(canRay, hit, 1e-3);
            if(isIntersect){ // 如果射线与场景中的对象相交
                for(int li = 0; li < scene.getNumLights(); li++){
                    Light* light = scene.getLight(li);
                    Vector3f L, lightColor;
                    light->getIllumination(canRay.pointAtParameter(hit.getT()), L, lightColor);
                    finalColor += hit.getMaterial()->Shade(canRay, hit, L, lightColor);
                }
                dImg.SetPixel(x, y, finalColor);
            } else {
                dImg.SetPixel(x, y, scene.getBackgroundColor());
            }
            
        }
    }
    dImg.SaveBMP(outputFile.c_str()); // 将渲染结果保存为BMP文件
    cout << "Hello! Computer Graphics!" << endl;
    return 0;
}

