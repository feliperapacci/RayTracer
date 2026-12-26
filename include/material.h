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
    Metal(const vec3& albedo, float fuzz) : albedo_(albedo), fuzz_(fuzz < 1 ? fuzz : 1) {}
    bool scatter(const Ray& ray_in, const HitRecord& record, vec3& attenuation, Ray& ray_out) const override {
        vec3 reflected = reflect(ray_in.direction(), record.normal);
        reflected = normalize(reflected) + (fuzz_ * random_unit_vector());
        ray_out = Ray(record.point, reflected);
        attenuation = albedo_;
        return true;
    }
private:
    vec3 albedo_;
    float fuzz_;
};

class Dielectric : public Material {
public: 
    Dielectric(float refraction_index) : refraction_index_(refraction_index) {}
    bool scatter(const Ray& ray_in, const HitRecord& record, vec3& attenuation, Ray& ray_out) const override {
        attenuation = vec3(1.0f);
        vec3 normal;
        float ri;
        if (dot(record.normal, -ray_in.direction()) > 0.0f) {
            normal = record.normal;
            ri = 1.0f / refraction_index_;
        }
        else {
            normal = -record.normal;
            ri = refraction_index_;
        }
        
        vec3 dir = normalize(ray_in.direction());
        vec3 refracted = refract(dir, normal, ri);

        ray_out = Ray(record.point, refracted);
        return true;
    }

private:
    double refraction_index_;
};
