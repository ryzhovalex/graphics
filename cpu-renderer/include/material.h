/*
For our program, material needs to do two things:
1. Produce a scattered ray, or absorb
2. If scattered, say how much the ray should be attenuated
*/

#pragma once

#include "hittable.h"
#include "Texture.h"

class Material {
	public:
	virtual ~Material() = default;

	virtual bool scatter(
		const Ray& r, const HitRecord& rec, Color& attenuation, Ray& scattered
	) const {
		return false;	
	}
};

class Lambertian : public Material {
public:
	Lambertian(const Color& albedo) : Tex(MakeSharedPointer<SolidColor>(albedo)) {}
	Lambertian(SharedPointer<Texture> Tex) : Tex(Tex) {}

	bool scatter(
		const Ray& r, const HitRecord& rec, Color& attenuation, Ray& scattered
	) const override {
		auto scatter_direction = rec.normal + random_unit_vector();
		if (scatter_direction.near_zero()) {
			scatter_direction = rec.normal;
		}
		scattered = Ray(rec.p, scatter_direction, r.time);
		attenuation = Tex->Value(rec.u, rec.v, rec.p);
		return true;
	}

private:
	SharedPointer<Texture> Tex;
};

class Metal : public Material {
	public:
	Metal(const Color& albedo, f64 fuzz) : albedo(albedo), fuzz(fuzz < 1 ? fuzz : 1) {}

	bool scatter(
		const Ray& r, const HitRecord& rec, Color& attenuation, Ray& scattered
	) const override {
		Vector3 reflected = reflect(r.direction(), rec.normal);
		reflected = unit_vector(reflected) + (fuzz * random_unit_vector());
		scattered = Ray(rec.p, reflected, r.time);
		attenuation = albedo;
		// ensure after fuzzing we still on the right side of the surface
		return dot(scattered.direction(), rec.normal) > 0;
	}

	private:
	Color albedo;
	f64 fuzz;
};

class Dielectric : public Material {
	public:
	Dielectric(f64 refraction_index) : refraction_index(refraction_index) {}

	bool scatter(
		const Ray& r, const HitRecord& rec, Color& attenuation, Ray& scattered
	) const override {
		// attenuation is always 1 — the glass surface absorbs nothing
		attenuation = Color(1.0, 1.0, 1.0);
		f64 ri = rec.front_face ? (1.0/refraction_index) : refraction_index;

		Vector3 unit_direction = unit_vector(r.direction());
		f64 cos_theta = std::fmin(dot(-unit_direction, rec.normal), 1.0);
		f64 sin_theta = std::sqrt(1.0 - cos_theta*cos_theta);

		bool cannot_refract = ri * sin_theta > 1.0;
		Vector3 direction;	

		if (cannot_refract || reflectance(cos_theta, ri) > random_double()) {
			direction = reflect(unit_direction, rec.normal);
		} else {
			direction = refract(unit_direction, rec.normal, ri);
		}

		scattered = Ray(rec.p, direction, r.time);
		return true;
	}

	private:
	f64 refraction_index;

	static f64 reflectance(f64 cosine, f64 refraction_index) {
		// Schlick's approximation for reflectance	
		auto r0 = (1 - refraction_index) / (1 + refraction_index);
		r0 = r0*r0;
		return r0 + (1-r0) * std::pow((1 - cosine), 5);
	}
};




