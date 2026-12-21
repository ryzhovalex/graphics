#pragma once

#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <iostream>
#include <random>
#include "base.h"


using std::make_shared;
using std::shared_ptr;

const double infinity = std::numeric_limits<double>::infinity();
const double pi = 3.1415926535897932385;

inline double degrees_to_radians(double degrees) {
	return degrees * pi / 180.0;
}


// Random

// Random real in [0,1)
inline double random_double() {
	static std::uniform_real_distribution<double> distribution(0.0, 1.0);
	static std::mt19937 generator;
	return distribution(generator);
}

// Random real in [min,max)
inline double random_double(double min, double max) {
	return min + (max-min)*random_double();
}


// Interval

class Interval {
	public:
	double min, max;
	
	Interval() : min(+infinity), max(-infinity) {}  // default interval is empty
	Interval(double min, double max) : min(min), max(max) {}

	double size() const {
		return max - min;
	}

	bool contains(double x) const {
		return min <= x && x <= max;
	}

	bool surrounds(double x) const {
		return min < x && x < max;
	}

	double clamp(double x) const {
		if (x < min) return min;
		if (x > max) return max;
		return x;
	}

	static const Interval empty, universe;
};

const Interval Interval::empty    = Interval(+infinity, -infinity);
const Interval Interval::universe = Interval(-infinity, +infinity);


// Vector

class Vector3 {
  public:
    double e[3];

    Vector3() : e{0,0,0} {}
    Vector3(double e0, double e1, double e2) : e{e0, e1, e2} {}

    double x() const { return e[0]; }
    double y() const { return e[1]; }
    double z() const { return e[2]; }

    Vector3 operator-() const { return Vector3(-e[0], -e[1], -e[2]); }
    double operator[](int i) const { return e[i]; }
    double& operator[](int i) { return e[i]; }

    Vector3& operator+=(const Vector3& v) {
        e[0] += v.e[0];
        e[1] += v.e[1];
        e[2] += v.e[2];
        return *this;
    }

    Vector3& operator*=(double t) {
        e[0] *= t;
        e[1] *= t;
        e[2] *= t;
        return *this;
    }

    Vector3& operator/=(double t) {
        return *this *= 1/t;
    }

    double length() const {
        return std::sqrt(length_squared());
    }

    double length_squared() const {
        return e[0]*e[0] + e[1]*e[1] + e[2]*e[2];
    }

    // return true if vector is close to zero in all dimensions
    bool near_zero() const {
    	auto s = 1e-8;
    	return (std::fabs(e[0]) < s) && (std::fabs(e[1]) < s) && (std::fabs(e[2]) < s);
    }

    static Vector3 random() {
    	return Vector3(random_double(), random_double(), random_double());
    }

    static Vector3 random(double min, double max) {
    	return Vector3(random_double(min, max), random_double(min, max), random_double(min, max));
    }
};

using Point3 = Vector3;


// Vector Utility Functions

inline Vector3 operator+(const Vector3& u, const Vector3& v) {
    return Vector3(u.e[0] + v.e[0], u.e[1] + v.e[1], u.e[2] + v.e[2]);
}

inline Vector3 operator-(const Vector3& u, const Vector3& v) {
    return Vector3(u.e[0] - v.e[0], u.e[1] - v.e[1], u.e[2] - v.e[2]);
}

inline Vector3 operator*(const Vector3& u, const Vector3& v) {
    return Vector3(u.e[0] * v.e[0], u.e[1] * v.e[1], u.e[2] * v.e[2]);
}

inline Vector3 operator*(double t, const Vector3& v) {
    return Vector3(t*v.e[0], t*v.e[1], t*v.e[2]);
}

inline Vector3 operator*(const Vector3& v, double t) {
    return t * v;
}

inline Vector3 operator/(const Vector3& v, double t) {
    return (1/t) * v;
}

inline double dot(const Vector3& u, const Vector3& v) {
    return u.e[0] * v.e[0]
         + u.e[1] * v.e[1]
         + u.e[2] * v.e[2];
}

inline Vector3 cross(const Vector3& u, const Vector3& v) {
    return Vector3(u.e[1] * v.e[2] - u.e[2] * v.e[1],
                u.e[2] * v.e[0] - u.e[0] * v.e[2],
                u.e[0] * v.e[1] - u.e[1] * v.e[0]);
}

inline Vector3 unit_vector(const Vector3& v) {
    return v / v.length();
}

inline Vector3 random_in_unit_disk() {
	while (true) {
		auto p = Vector3(random_double(-1, 1), random_double(-1, 1), 0);
		if (p.length_squared() < 1) {
			return p;
		}
	}
}

inline Vector3 random_unit_vector() {
	while (true) {
		auto p = Vector3::random(-1,1);
		auto lensq = p.length_squared();
		// `1e-160 < lensq` avoids 'bogus vector' [+-inf, +-inf, +-inf] that is received by
		// normalizing a point very close to (0,0,0), which after squaring can *underflow* to
		// 0.0.
		// By picking value 1e-160 we can safely support 64-bit floats.
		if (1e-160 < lensq && lensq <= 1) {
			return p / sqrt(lensq);
		}
	}
}

inline Vector3 random_on_hemisphere(const Vector3& normal) {
	Vector3 on_unit_sphere = random_unit_vector();
	if (dot(on_unit_sphere, normal) > 0.0) {  // in the same hemisphere as the normal
		return on_unit_sphere;
	} else {
		return -on_unit_sphere;
	}
}

inline Vector3 reflect(const Vector3& v, const Vector3& n) {
	return v - 2*dot(v,n)*n;
}

inline Vector3 refract(const Vector3& v, const Vector3& n, f64 etai_over_etat) {
	auto cos_theta = std::fmin(dot(-v, n), 1.0);		
	Vector3 r_perp = etai_over_etat * (v + cos_theta*n);
	Vector3 r_parallel = -std::sqrt(std::fabs(1.0 - r_perp.length_squared())) * n;
	return r_perp + r_parallel;
}


// Color

using Color = Vector3;

inline f64 gamma_encoding(f64 linear_component) {
	if (linear_component > 0) {
		return std::sqrt(linear_component);
	}	
	return 0;
}

void write_color(std::ostream& out, const Color& pixel_color) {
	// Retrieve values
	auto r = pixel_color.x();
	auto g = pixel_color.y();
	auto b = pixel_color.z();

	// Apply gamma encoding
	r = gamma_encoding(r);
	g = gamma_encoding(g);
	b = gamma_encoding(b);

	// Convert to [0.000,255.999] space
	static const Interval intensity(0.000, 0.999);
	int rbyte = int(256 * intensity.clamp(r));
	int gbyte = int(256 * intensity.clamp(g));
	int bbyte = int(256 * intensity.clamp(b));
	
	// Write out the pixel color components.
	out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
}


// Ray
static u64 rays  = 0;
static u64 rays2 = 1;

inline void count_ray() {
	if (++rays == 0) ++rays2;
}

inline void print_ray_count() {
	log("Total rays: {} x {}", nice_u64(rays2), nice_u64(rays));	
}

class Ray {
public:
	f64 time;
	
	// I haven't noticed much of a performance cost counting rays. We will have to adapt it
	// for multithreading later though.
	Ray() {count_ray();}
	Ray(
		const Point3& origin, const Vector3& direction, f64 time
	): orig(origin), dir(direction), time(time) {count_ray();}
	Ray(
		const Point3& origin, const Vector3& direction
	): orig(origin), dir(direction) {count_ray();}

	const Point3& origin() const { return orig; }
	const Vector3& direction() const { return dir; }

	Point3 at(f64 t) const {
		return orig + t*dir;
	}

private:
	Point3 orig;
	Vector3 dir;
};






