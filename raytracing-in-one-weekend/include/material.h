/*
For our program, material needs to do two things:
1. Produce a scattered ray, or absorb
2. If scattered, say how much the ray should be attenuated
*/

#pragma once

#include "hittable.h"

class Material {
	public:
	virtual ~Material() = default;

	virtual bool scatter(
		const Ray& r, const Hit_Record& rec, Color& attenuation, Ray& scattered
	) const {
		return false;	
	}
};

class Lambertian : public Material {
	public:
	Lambertian(const Color& albedo) : albedo(albedo) {}

	bool scatter(
		const Ray& r, const Hit_Record& rec, Color& attenuation, Ray& scattered
	) const override {
		auto scatter_direction = rec.normal + random_unit_vector();
		if (scatter_direction.near_zero()) {
			scatter_direction = rec.normal;
		}
		scattered = Ray(rec.p, scatter_direction);
		attenuation = albedo;
		return true;
	}

	private:
	Color albedo;
};

class Metal : public Material {
	public:
	Metal(const Color& albedo, f64 fuzz) : albedo(albedo), fuzz(fuzz < 1 ? fuzz : 1) {}

	bool scatter(
		const Ray& r, const Hit_Record& rec, Color& attenuation, Ray& scattered
	) const override {
		Vector3 reflected = reflect(r.direction(), rec.normal);
		reflected = unit_vector(reflected) + (fuzz * random_unit_vector());
		scattered = Ray(rec.p, reflected);
		attenuation = albedo;
		// ensure after fuzzing we still on the right side of the surface
		return dot(scattered.direction(), rec.normal) > 0;
	}

	private:
	Color albedo;
	f64 fuzz;
};
