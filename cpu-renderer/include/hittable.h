#pragma once

#include <memory>
#include <vector>
#include "graphics.h"

class Material;

class Hit_Record {
	public:
	Point3 p;
	Vector3 normal;
	double t;
	bool front_face;
	shared_ptr<Material> material;	

	// Ensure that rec.normal always points against the ray.
	//
	// outward_normal is assumed to have unit length.
	void set_face_normal(const Ray& r, const Vector3& outward_normal) {

		// outward_normal = `(record.p - center) / radius` always point out
		// to the intersection point, even if the ray is hit inside of the object.
		//
		// But we need to consider other possibilites, which is important for objects that have
		// an inside and an outside, like glass balls.
		//
		// So, we need to figure out from which side ray hits to support our further color
		// decision. We can achieve that by dot product between the ray and our 
		// basic outward_normal.
		
		front_face = dot(r.direction(), outward_normal) < 0;	
		normal = front_face ? outward_normal : -outward_normal;
	}
};

class Hittable {
	public:
	virtual ~Hittable() = default;
	// tmin and tmax defines where hit counts so tmin < t < tmax
	virtual bool hit(const Ray& r, Interval ray_t, Hit_Record& rec) const = 0;
};

class Hittable_List : public Hittable {
	public:
	// std::vector is a generic array-like collection of an arbitrary type.
	std::vector<shared_ptr<Hittable>> objects;

	Hittable_List() {}
	Hittable_List(shared_ptr<Hittable> object) { add(object); }

	void clear() { objects.clear(); }

	void add(shared_ptr<Hittable> object) {
		objects.push_back(object);
	}

	// Go through object and determine which of them is *closest* hit by given ray in the
	// given range tmin..tmax, if anything.
	bool hit(const Ray& r, Interval ray_t, Hit_Record& rec) const override {
		Hit_Record temp_rec;
		bool hit_anything = false;
		auto closest_so_far = ray_t.max;
		for (const auto& object : objects) {
			if (object->hit(r, Interval(ray_t.min, closest_so_far), temp_rec)) {
				hit_anything = true;
				closest_so_far = temp_rec.t;
				rec = temp_rec;
			}
		}
		return hit_anything;
	}
};

class Sphere : public Hittable {
	public:
	Sphere(
		const Point3& center, double radius, shared_ptr<Material> material
	) : center(center), radius(std::fmax(0,radius)), material(material) {}

	bool hit(const Ray& r, Interval ray_t, Hit_Record& rec) const override {
		Vector3 oc = center - r.origin();
		auto a = r.direction().length_squared();
		auto h = dot(r.direction(), oc);
		auto c = oc.length_squared() - radius*radius;
	
		auto discriminant = h*h - a*c;
	
		if (discriminant < 0) {
			return false;
		}

		auto sqrtd = std::sqrt(discriminant);
		
		// Find the nearest root that lies in the acceptable range.
		auto root = (h - sqrtd) / a;
		if (!ray_t.surrounds(root)) {
			root = (h + sqrtd) / a;
			if (!ray_t.surrounds(root)) {
				return false;		
			}
		}

		rec.t = root;
		rec.p = r.at(rec.t);
		
		// rec.p - center gives the outward vector
		//
		// length of such vector equals to radius, 
		// so dividing by radius effectively makes it unit length
		Vector3 outward_normal = (rec.p - center) / radius;
		rec.set_face_normal(r, outward_normal);
		rec.material = material;

		return true;
	}

	private:
	Point3 center;
	double radius;
	shared_ptr<Material> material;
};

