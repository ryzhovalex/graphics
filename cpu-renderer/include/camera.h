#pragma once

#include "hittable.h"
#include "material.h"

// 1. Construct and dispatch rays into the world.
// 2. Use the results of these rays to construct the rendered image.
class Camera {
public:
	f64 aspect_ratio   = 1.0;
	int image_width       = 100;
	int samples_per_pixel = 10;
	int max_depth         = 10;  // Maximum number of ray bounces into scene 
	
	f64 vfov = 90;
	Point3  lookfrom = Point3(0,0,0);
	Point3  lookat   = Point3(0,0,-1);
	Vector3 vup      = Vector3(0,1,0);

	f64 defocus_angle =  0;
	f64 focus_dist    = 10;
	
	void render(const Hittable& world) {
		initialize();
		
		std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";
	
		for (int j = 0; j < image_height; j++) {
			for (int i = 0; i < image_width; i++) {
				Color pixel_color(0,0,0);
				for (int sample = 0; sample < samples_per_pixel; sample++) {
					Ray r = get_ray(i, j);	
					pixel_color += ray_color(r, max_depth, world);
				}
				
				auto pixel_center = pixel00_loc + (i * pixel_delta_u) + (j * pixel_delta_v);
				// Points from camera to the pixel center on our viewport.
				auto ray_direction = pixel_center - center;
				Ray r(center, ray_direction);
	
				write_color(std::cout, pixel_samples_scale * pixel_color);
			}
		}
	}

private:
	int image_height;
	Point3 center;
	Point3 pixel00_loc;
	Vector3 pixel_delta_u;
	Vector3 pixel_delta_v;
	f64 pixel_samples_scale;  // Color scale factor for a sum of pixel samples.
	Vector3 u, v, w;
	Vector3 defocus_disk_u;
	Vector3 defocus_disk_v;
	
	void initialize() {
		
		image_height = int(image_width / aspect_ratio);
		image_height = (image_height < 1) ? 1 : image_height;

		pixel_samples_scale = 1.0 / samples_per_pixel;

		center = lookfrom;
		
		// Determine viewport dimensions.
		
		// vertical fov setup
		auto theta = degrees_to_radians(vfov);
		auto h = std::tan(theta/2);
		
		// choose arbitrary height, scale width to get the desired aspect ratio 
		auto viewport_height = 2 * h * focus_dist;
		auto viewport_width = viewport_height * (f64(image_width)/image_height);
		// If you're wondering why we don't just use aspect_ratio when computing viewport_width, it's because the value set toaspect_ratio is the ideal ratio, it may not be the actual ratio between image_width and image_height. If image_height wasallowed to be real valued—rather than just an integer—then it would be fine to use aspect_ratio. But the actual ratiobetween image_width and image_height can vary based on two parts of the code. First, image_height is rounded down tothe nearest integer, which can increase the ratio. Second, we don't allow image_height to be less than one, which canalso change the actual aspect ratio.

		w = unit_vector(lookfrom - lookat);
		u = unit_vector(cross(vup, w));
		v = cross(w, u);
		
		// calculate vectors across horizontal and down vertical viewport edges
		auto viewport_u = viewport_width * u;
		auto viewport_v = viewport_height * -v;
		
		// Calculate horizontal and vertical delta vectors from pixel to pixel.
		//
		// u → how far to move in 3D to go one pixel right.
		// v → how far to move in 3D to go one pixel down.
		//
		// So these are literally the *step sizes* across the 3D viewport corresponding to moving
		// one pixel in the 2D image.
		pixel_delta_u = viewport_u / image_width;
		pixel_delta_v = viewport_v / image_height;

		// calculate location of upper left pixel
		auto viewport_upper_left = center - (focus_dist * w) - viewport_u/2 - viewport_v/2;
		pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

		auto defocus_radius = focus_dist * std::tan(degrees_to_radians(defocus_angle / 2));
		defocus_disk_u = u * defocus_radius;
		defocus_disk_v = v * defocus_radius;
	}

	// Construct a camera ray originating from the defocus disk and directed at randomly sampled
	// point around the pixel location i, j.
	Ray get_ray(int i, int j) const {
		auto offset = sample_square();
		auto pixel_sample = pixel00_loc
		                  + ((i + offset.x()) * pixel_delta_u) 
		                  + ((j + offset.y()) * pixel_delta_v); 
		auto ray_origin = (defocus_angle <= 0) ? center : defocus_disk_sample();
		auto ray_direction = pixel_sample - ray_origin;
		auto ray_time = random_double();
		return Ray(ray_origin, ray_direction, ray_time);
	}

	// Return vector to random point in the [-.5,-.5]-[+.5,+.5] unit square.
	Vector3 sample_square() const {
		return Vector3(random_double() - 0.5, random_double() - 0.5, 0);	
	}

	Point3 defocus_disk_sample() const {
		auto p = random_in_unit_disk();
		return center + (p[0] * defocus_disk_u) + (p[1] * defocus_disk_v);
	}

	Color ray_color(const Ray& r, int depth, const Hittable& world) const {

		/*
		1. The ray hits an object at point rec.p
		2. It picks a new random direction on the outward hemisphere of `rec.normal`
		3. It creates a new ray starting at the hit point `rec.p` going in that random dir
		4. It calls `ray_color` recursively for this bouncing ray

		The final returned color is one, that **attenuated** by the path of bounces that led to it,
		because of unwrapping recursion.

		So, we are tracing the path of light **backward** from the camera:
		- the camera ray goes into scene
		- it bounces around randomly
		- in the base case, eventually, a bounce path reaches the light source / sky
		- the color of the pixel is the light, that traveled back along that entire path, reduced
		  by absorption at each bounce
		*/

		if (depth <= 0) {
			return Color(0,0,0);
		}
		
		Hit_Record rec;
		// address shadow acne by having 0.001
		if (world.hit(r, Interval(0.001, infinity), rec)) {
			Ray scattered;
			Color attenuation;

			if (rec.material->scatter(r, rec, attenuation, scattered)) {
				return attenuation * ray_color(scattered, depth-1, world);
			}
			return Color(0,0,0);
			
			// Vector3 direction = rec.normal + random_unit_vector();
			// recursively keep bouncing until a ray escapes to the sky
			// every bounce a color is multiplied by 0.5 to simulate energy loss
			// return 0.5 * ray_color(Ray(rec.p, direction), depth-1, world);
		}
		
		Vector3 unit_direction = unit_vector(r.direction());
		auto a = 0.5*(unit_direction.y() + 1.0);
		return (1.0-a)*Color(1.0, 1.0, 1.0) + a*Color(0.5, 0.7, 1.0);
	}
};








