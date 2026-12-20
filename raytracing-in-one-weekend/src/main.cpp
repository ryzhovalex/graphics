#include <iostream>
#include "graphics.h"
#include "hittable.h"
#include "camera.h"
#include "material.h"

int main() {
	Hittable_List world;

	auto material_ground = make_shared<Lambertian>(Color(0.8, 0.8, 0.0));	
	auto material_center = make_shared<Lambertian>(Color(0.1, 0.2, 0.5));	
	auto material_left   = make_shared<Dielectric>(1.50);	
	auto material_bubble = make_shared<Dielectric>(1.00 / 1.50);	
	auto material_right  = make_shared<Metal>(Color(0.8, 0.6, 0.2), 1.0);	
	
	world.add(make_shared<Sphere>(Point3( 0.0, -100.5, -1.0), 100, material_ground));
	world.add(make_shared<Sphere>(Point3( 0.0,    0.0, -1.2), 0.5, material_center));
	world.add(make_shared<Sphere>(Point3(-1.0,    0.0, -1.0), 0.5, material_left));
	world.add(make_shared<Sphere>(Point3(-1.0,    0.0, -1.0), 0.4, material_bubble));
	world.add(make_shared<Sphere>(Point3( 1.0,    0.0, -1.0), 0.5, material_right));

	// auto R = std::cos(pi/4);
	// auto material_left  = make_shared<Lambertian>(Color(0,0,1));
	// auto material_right = make_shared<Lambertian>(Color(1,0,0));
	// world.add(make_shared<Sphere>(Point3(-R, 0, -1), R, material_left));
	// world.add(make_shared<Sphere>(Point3(R, 0, -1), R, material_right));
	
	Camera camera;
	camera.aspect_ratio = 16.0 / 9.0;
	camera.image_width = 400;
	camera.samples_per_pixel = 100;
	camera.max_depth = 50;
	
	camera.vfov     = 20;
	camera.lookfrom = Point3(-2, 2, 1);
	camera.lookat   = Point3(0, 0, -1);
	camera.vup      = Vector3(0, 1, 0);
	
	camera.defocus_angle = 10.0;
	camera.focus_dist    = 3.4;
	
	camera.render(world);
	
	return 0;
}









