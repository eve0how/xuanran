#ifndef MATERIAL_H
#define MATERIAL_H

#include <cassert>
#include <vecmath.h>

#include "ray.hpp"
#include "hit.hpp"
#include <iostream>

// TODO: Implement Shade function that computes Phong introduced in class.
class Material {
public:

    explicit Material(const Vector3f &d_color, const Vector3f &s_color = Vector3f::ZERO, float s = 0) :
            diffuseColor(d_color), specularColor(s_color), shininess(s) {

    }

    virtual ~Material() = default;

    virtual Vector3f getDiffuseColor() const {
        return diffuseColor;
    }

    inline float clamp(float x) const {
        return x > 0 ? x : 0;
    }

    Vector3f Shade(const Ray &ray, const Hit &hit,
                   const Vector3f &dirToLight, const Vector3f &lightColor) {
        Vector3f shaded = Vector3f::ZERO;
        
        Vector3f N = hit.getNormal().normalized(); // 法线单位向量
        Vector3f L = dirToLight.normalized(); // 从交点指向光源的单位向量
        Vector3f V = -ray.getDirection().normalized(); // 从交点指向相机的单位向量

        Material* m = hit.getMaterial(); // 获取交点处的材质信息
        float d = Vector3f::dot(N, L); // 漫反射分量的强度，等于法线与光线方向的点积
        Vector3f R = 2 * d * N - L; // 反射光线的方向，按照Phong模型计算
        float s = 0.0f; // 镜面反射分量的强度，初始值为0
        if (d > 0.0f){
            s = pow(clamp(Vector3f::dot(R, V)), m->shininess); // 镜面反射分量的强度，等于反射光线与视线方向的点积的shininess次幂，使用clamp函数确保点积非负
        }
        shaded = m->diffuseColor * clamp(d) * lightColor + m->specularColor * s * lightColor; // 最终颜色等于漫反射分量和镜面反射分量的叠加，分别乘以对应的颜色和光源颜色
        return shaded; // 返回计算得到的颜色值
    }

protected:
    Vector3f diffuseColor;
    Vector3f specularColor;
    float shininess;
};


#endif // MATERIAL_H
