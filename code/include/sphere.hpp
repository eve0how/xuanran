#ifndef SPHERE_H
#define SPHERE_H

#include "object3d.hpp"
#include <vecmath.h>
#include <cmath>

// TODO: Implement functions and add more fields as necessary
// Done
class Sphere : public Object3D {
public:
    Sphere() {
        // unit ball at the center
        this->center = Vector3f(0, 0, 0);
        this->radius = 1.0f;
    }

    Sphere(const Vector3f &center, float radius, Material *material) : Object3D(material) {
        // set the center and the radius
        this->center = center;
        this->radius = radius;
    }

    ~Sphere() override = default;

    bool intersect(const Ray &r, Hit &h, float tmin) override {
        Vector3f R_0 = r.getOrigin(); // 射线原点
        Vector3f R_d = r.getDirection(); // 射线方向
        Vector3f l = center - R_0; // 从射线原点指向球心的向量
        Vector3f V = R_d.normalized(); // 射线方向的单位向量
        float r_2 = radius * radius; // 球的半径的平方
        float l_2 = l.squaredLength(); // 从射线原点指向球心的向量的长度的平方
        float t_p = Vector3f::dot(l, V); // 从射线原点到球心的向量在射线方向上的投影长度

        if (l_2 > r_2 && t_p < 0) return false;

        float d_2 = l_2 - t_p * t_p;

        if (d_2 > r_2) return false;

        float t_string = sqrt(r_2 - d_2);
        float t = l_2 > r_2 ? t_p - t_string : t_p + t_string;
        t = t / R_d.length(); // 将t转换为原始射线参数
        
        if (t > tmin && t < h.getT()) {
            Vector3f normal = R_0 + t * R_d - center;
            normal.normalize();
            h.set(t, material, normal);
            return true; 
        }
        return false;
    }

protected:
    Vector3f center;
    float radius;
};


#endif
