#pragma once

#include "graphics.h"
#include "aabb.h"
#include "base.h"

class Material;

class HitRecord {
	public:
	Point3 p;
	Vector3 normal;
	double t;
	bool front_face;
	SharedPointer<Material> material;	
	f64 u;
	f64 v;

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
	virtual bool hit(const Ray& r, Interval ray_t, HitRecord& rec) const = 0;
	virtual AABB BoundingBox() const = 0;
};

class HittableList : public Hittable {
public:
	Vector<SharedPointer<Hittable>> objects;

	HittableList() {}
	HittableList(SharedPointer<Hittable> object) { add(object); }

	void clear() { objects.clear(); }

	void add(SharedPointer<Hittable> object) {
		objects.push_back(object);
		bbox = AABB(bbox, object->BoundingBox());
	}

	// Go through object and determine which of them is *closest* hit by given ray in the
	// given range tmin..tmax, if anything.
	bool hit(const Ray& r, Interval ray_t, HitRecord& rec) const override {
		HitRecord temp_rec;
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

	AABB BoundingBox() const override {
		return bbox;
	}
private:
	AABB bbox;
};

class Sphere : public Hittable {
public:
	// Stationary sphere
	Sphere(
		const Point3& static_center, 
		f64 radius, 
		SharedPointer<Material> material
	) : center(static_center, Vector3(0,0,0)), radius(std::fmax(0,radius)), material(material) {
		auto rvec = Vector3(radius, radius, radius);
		bbox = AABB(static_center - rvec, static_center + rvec);
	}

	// Moving sphere
	Sphere(
		const Point3& center1, 
		const Point3& center2, 
		f64 radius, 
		SharedPointer<Material> material
	) : center(center1, center2 - center1), radius(std::fmax(0,radius)), material(material) {
		// compute box around time=0 and time=1 boxes
		auto rvec = Vector3(radius, radius, radius);
		AABB box1(center.at(0) - rvec, center.at(0) + rvec);
		AABB box2(center.at(1) - rvec, center.at(1) + rvec);
		bbox = AABB(box1, box2);
	}

	AABB BoundingBox() const override {
		return bbox;
	}


	bool hit(const Ray& r, Interval ray_t, HitRecord& rec) const override {
		// same sphere appears at different positions for different rays → motion blur
		Point3 current_center = center.at(r.time);
		Vector3 oc = current_center - r.origin();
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
		Vector3 outward_normal = (rec.p - current_center) / radius;
		rec.set_face_normal(r, outward_normal);
		rec.material = material;

		return true;
	}

private:
	Ray center;
	f64 radius;
	SharedPointer<Material> material;
	AABB bbox;
};





