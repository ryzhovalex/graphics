// Camera sits at the origin (0,0,0)
// For each pixel a Ray starts at the origin (0,0,0), and shoots toward negative Z of (0,0,-1)
// Along the Ray, t is the distance traveled
// The position at distance t is r.at(t) = origin + t * direction
//
// When the Ray intersects the sphere, hit_sphere returns the smallest positive t,
// i.e. the first point where the Ray touches the front surface of the sphere.
// So r.at(t) is the exact 3D point on the surface of the sphere where the Ray hit.

#include <iostream>
#include "graphics.h"
#include "hittable.h"
#include "camera.h"

// We are testing to see if a Ray intersects with the sphere by solving the quadratic equation
// and seeing if a solution exists.
//
// But the problem is that the current solution doesn't distinguish between objects in front
// of the camera and objects behind the camera.
bool hit_sphere_v1(const Point3& center, double radius, const Ray& r) {
	// Quadratic equation: d*d * t^2 - 2*d*(c-q) * t + (c-q)*(c-q) - r^2 = 0
	// oc = c - q
	Vector3 oc = center - r.origin();
	// then: d*d * t^2 - 2*d*oc * t + oc^2 - r^2 = 0
	
	// a = d*d
	auto a = dot(r.direction(), r.direction());
	// b = -2d * (c - q)
	auto b = -2.0 * dot(r.direction(), oc);
	// c = (c - q) * (c - q) - r^2
	auto c = dot(oc, oc) - radius*radius;
	auto discriminant = b*b - 4*a*c;
	// d = 0, one surface hit
	// d < 0, no hit
	// d > 0, 2 in/out hits
	return (discriminant >= 0);
}

// Second version introduces calculated hit point `t` which we need to calculate normals, and thus
// shading.
double hit_sphere_v2(const Point3& center, double radius, const Ray& r) {
	Vector3 oc = center - r.origin();
	auto a = dot(r.direction(), r.direction());
	auto b = -2.0 * dot(r.direction(), oc);
	auto c = dot(oc, oc) - radius*radius;
	auto discriminant = b*b - 4*a*c;

	if (discriminant < 0) {
		return -1.0;
	} else {
		// by the algebra formula of quadratic function, this is our `t`
		//
		// and we get only the one solution which refers to the closest point on the sphere,
		// which involves subtraction `-b - ...` variant of the formula since it gives smaller
		// `t` and thus one that is *closer*
		return (-b - std::sqrt(discriminant)) / (2.0*a);
	}
}

// The simplified version by algebra tricks.
double hit_sphere(const Point3& center, double radius, const Ray& r) {
	Vector3 oc = center - r.origin();
	// length_squared() does the dot product of a vector with itself behind the scenes
	// so it is a valid replacement for dot(r.direction(), r.direction())
	auto a = r.direction().length_squared();
	auto h = dot(r.direction(), oc);
	auto c = oc.length_squared() - radius*radius;

	// Consider b = -2h, then `h = dot(r.direction(), oc)` or `h = d * (C - Q)`
	// then: D = b*b - 4*a*c 
	//         → (-2h)*(-2h) - 4*a*c
	//         → 4*h^2 - 4*a*c 
	//         → 4(h^2 - a*c)
	//         → 2*sqrt(h^2 - a*c)
	auto discriminant = h*h - a*c;

	if (discriminant < 0) {
		return -1.0;
	} else {
		return (h - std::sqrt(discriminant)) / a;
	}
}

Color ray_color_v1(const Ray& r) {
	auto t = hit_sphere(Point3(0,0,-1), 0.5, r); 
	if (t > 0.0) {
		// N — surface normal. Unit-vector, points straight outward from the surface of the sphere.
		//
		// Vector3(0,0,-1) is the center of the sphere by our choice
		//
		// Subtracting HitPoint - SphereCenter creates a vector that starts at the sphere center
		// and points straight outward to the hit point on the surface. This is the definition of
		// *outward surface normal*:
		// - If Ray hits front of the sphere, facing the camera, this vector points toward the
		//   camera +Z
		// - If Ray hits the top, it points up +Y
		// - If Ray hits the right side, it points right +X
		//
		// And we do unit_vector since we're interested only in the direction.
		Vector3 N = unit_vector(r.at(t) - Vector3(0,0,-1));

		// Since N.z = +1 at the center, blue = 0.5 * (1+1) = 1.0 → the front center of the sphere
		// appears bright blue.
		// Then: +X red-ish, +Y green-ish, and points curving away blend smoothly which reveals 3D shape.
		// And "-ish" because our N vector is normalized and cannot reach extremes like pure red
		// of (1,0,0).
		// And we add +1 to move normalized values into positive territory and shrink them by half
		// to ensure they are in valid 0..1 range of rgb value.
		return 0.5 * Color(N.x()+1, N.y()+1, N.z()+1);

		// **The normal always points outward from the sphere's center toward the hit point
		//   on the surface.**
		//
		// Why do we even need normal? For now it allows us to do *fake 3D shading*, by telling
		// us which way each part of the surface faces, essentially at the each point of Ray
		// hit.
	}

	Vector3 unit_direction = unit_vector(r.direction());
	auto a = 0.5*(unit_direction.y() + 1.0);
	// classic lerp
	return (1.0-a)*Color(1.0, 1.0, 1.0) + a*Color(0.5, 0.7, 1.0);
}

int main() {
	// World
	Hittable_List world;
	world.add(make_shared<Sphere>(Point3(0,0,-1), 0.5));
	world.add(make_shared<Sphere>(Point3(0,-100.5,-1), 100));
	
	Camera cam;
	cam.aspect_ratio = 16.0 / 9.0;
	cam.image_width = 400;
	cam.render(world);
	
	return 0;
}





