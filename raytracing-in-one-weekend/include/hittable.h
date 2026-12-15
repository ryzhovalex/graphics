#pragma once

#include "Ray.h"

class Hit_Record {
	public:
	Point3 p;
	Vector3 normal;
	double t;
}

class Hittable {
	public:
	virtual ~hittable() = default;
	virtual bool hit(const Ray& r, double ray_tmin, double ray_tmax, Hit_Record& rec) const = 0;
}
