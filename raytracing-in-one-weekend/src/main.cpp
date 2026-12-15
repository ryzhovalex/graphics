// Camera sits at the origin (0,0,0)
// For each pixel a Ray starts at the origin (0,0,0), and shoots toward negative Z of (0,0,-1)
// Along the Ray, t is the distance traveled
// The position at distance t is r.at(t) = origin + t * direction
//
// When the Ray intersects the sphere, hit_sphere returns the smallest positive t,
// i.e. the first point where the Ray touches the front surface of the sphere.
// So r.at(t) is the exact 3D point on the surface of the sphere where the Ray hit.

#include <iostream>
#include "base.h"
#include "vector.h"
#include "color.h"
#include "ray.h"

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

Color ray_color(const Ray& r) {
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
	
	// Image
	
	auto aspect_ratio = 16.0 / 9.0;
	int image_width = 256;
	int image_height = int(image_width / aspect_ratio);
	image_height = (image_height < 1) ? 1 : image_height;

	
	// Viewport, Camera

	// choose arbitrary height, scale width to get the desired aspect ratio 
	auto viewport_height = 2.0;
	auto viewport_width = viewport_height * (double(image_width)/image_height);
	// If you're wondering why we don't just use aspect_ratio when computing viewport_width, it's because the value set toaspect_ratio is the ideal ratio, it may not be the actual ratio between image_width and image_height. If image_height wasallowed to be real valued—rather than just an integer—then it would be fine to use aspect_ratio. But the actual ratiobetween image_width and image_height can vary based on two parts of the code. First, image_height is rounded down tothe nearest integer, which can increase the ratio. Second, we don't allow image_height to be less than one, which canalso change the actual aspect ratio.

	auto focal_length = 1.0;
	auto camera_center = Point3(0, 0, 0);

	// calculate vectors across horizontal and down vertical viewport edges
	auto viewport_u = Vector3(viewport_width, 0, 0);
	auto viewport_v = Vector3(0, -viewport_height, 0);

	// calculate horizontal and vertical delta vectors from pixel to pixel 
	auto pixel_delta_u = viewport_u / image_width;
	auto pixel_delta_v = viewport_v / image_height;

	// calculate location of upper left pixel
	auto viewport_upper_left = 
		camera_center - Vector3(0, 0, focal_length) - viewport_u/2 - viewport_v/2;
	auto pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

	
	// Render

	std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";

	for (int j = 0; j < image_height; j++) {
		std::clog << "\rScanlines remaining: " << (image_height - j) << ' ' << std::flush;
		for (int i = 0; i < image_width; i++) {
			auto pixel_center = pixel00_loc + (i * pixel_delta_u) + (j * pixel_delta_v);
			auto ray_direction = pixel_center - camera_center;
			Ray r(camera_center, ray_direction);

			Color pixel_color = ray_color(r);
			write_color(std::cout, pixel_color);
		}
	}

	std::clog << "\rDone.\n";
	
	
	return 0;
}


