#pragma once

#include <rayTracer.h>
#include <rObject.h>
#include <texture.h>

class Material {
public:
    virtual bool scatter(const Ray& ray_in, const HitRecord& record, vec3& attenuation, Ray& ray_out) const 
    { return false; }
};

class Lambertian : public Material {
public:
    Lambertian(const vec3& albedo) : tex_(std::make_shared<SolidColor>(albedo)) {}
    Lambertian(std::shared_ptr<Texture> tex) : tex_(tex) {}

    bool scatter(const Ray& ray_in, const HitRecord& record, vec3& attenuation, Ray& ray_out) const override {
        vec3 scatterDir = record.normal + random_unit_vector();
        if (scatterDir.near_zero()) scatterDir = record.normal;

        ray_out = Ray(record.point, scatterDir, ray_in.time());
        attenuation = tex_->value(record.u, record.v, record.point);

        return true;
    }

private:
    std::shared_ptr<Texture> tex_;
};

class Metal : public Material {
public:
    Metal(const vec3& albedo, float fuzz) : albedo_(albedo), fuzz_(fuzz < 1 ? fuzz : 1) {}
    bool scatter(const Ray& ray_in, const HitRecord& record, vec3& attenuation, Ray& ray_out) const override {
        vec3 reflected = reflect(ray_in.direction(), record.normal);
        reflected = normalize(reflected) + (fuzz_ * random_unit_vector());
        ray_out = Ray(record.point, reflected, ray_in.time());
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
        vec3 inDir = normalize(ray_in.direction());

        float cos_theta = std::fminf(dot(-inDir, normal), 1.0f);
        float sin_theta = std::sqrtf(1 - cos_theta * cos_theta);

        bool cannotRefract = ri * sin_theta > 1.0f;
        vec3 outDir;
        if (cannotRefract || reflectance(cos_theta, ri) > random_float()) {
            // Cannot refract, then reflect
            outDir = reflect(inDir, normal);
        }
        else {
            outDir = refract(inDir, normal, ri);
        }

        ray_out = Ray(record.point, outDir, ray_in.time());
        return true;
    }

private:
    double refraction_index_;

    static float reflectance(float cosine, float ri) {
        // Schlick's reflection approximation
        float r0 = (1.0f - ri) / (1.0f + ri);
        r0 = r0 * r0;
        return r0 + (1-r0)*std::pow((1.0f - cosine), 5);
    }
};
