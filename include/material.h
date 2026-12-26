#pragma once

#include <rObject.h>
#include <rayTracer.h>

class Material {
public:
    virtual bool scatter(const Ray& ray_in, const HitRecord& record, vec3& attenuation, Ray& ray_out) const 
    { return false; }
};

class Lambertian : public Material {
public:
    Lambertian(const vec3& albedo) : albedo_(albedo) {}

    bool scatter(const Ray& ray_in, const HitRecord& record, vec3& attenuation, Ray& ray_out) const override {
        vec3 scatterDir = record.normal + random_unit_vector();
        if (scatterDir.near_zero()) scatterDir = record.normal;

        ray_out = Ray(record.point, scatterDir);
        attenuation = albedo_;
        return true;
    }

private:
    vec3 albedo_;
};

class Metal : public Material {
public:
    Metal(const vec3& albedo) : albedo_(albedo) {}
    bool scatter(const Ray& ray_in, const HitRecord& record, vec3& attenuation, Ray& ray_out) const override {
        vec3 reflected = reflect(ray_in.direction(), record.normal);
        ray_out = Ray(record.point, reflected);
        attenuation = albedo_;
        return true;
    }
private:
    vec3 albedo_;
};
