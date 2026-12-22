#include "graphics.h"
#include "hittable.h"
#include "camera.h"
#include "material.h"
#include "base.h"
#include "bvh.h"
#include "Texture.h"

void dev() {
    HittableList world;

    auto Checker = MakeSharedPointer<CheckerTexture>(
    	0.32, Color(.2, .3, .1), Color(.9, .9, .9)
    );
    world.add(MakeSharedPointer<Sphere>(
		Point3(0,-1000,0), 
		1000, 
		MakeSharedPointer<Lambertian>(Checker)
    ));

    auto ground_material = MakeSharedPointer<Lambertian>(Color(0.5, 0.5, 0.5));
    world.add(MakeSharedPointer<Sphere>(Point3(0, -1000, 0), 1000, ground_material));

    for (int a = -11; a < 11; a++) {
        for (int b = -11; b < 11; b++) {
            auto choose_mat = random_double();
            Point3 center(a + 0.9 * random_double(), 0.2, b + 0.9 * random_double());

            if ((center - Point3(4, 0.2, 0)).length() > 0.9) {
                SharedPointer<Material> sphere_material;

                if (choose_mat < 0.8) {
                    // Diffuse
                    auto albedo = Color::random() * Color::random();
                    sphere_material = MakeSharedPointer<Lambertian>(albedo);
                    auto center2 = center + Vector3(0, random_double(0,.5), 0);
                    world.add(MakeSharedPointer<Sphere>(center, center2, 0.2, sphere_material));
                } else if (choose_mat < 0.95) {
                    // Metal
                    auto albedo = Color::random(0.5, 1);
                    auto fuzz = random_double(0, 0.5);
                    sphere_material = MakeSharedPointer<Metal>(albedo, fuzz);
                    world.add(MakeSharedPointer<Sphere>(center, 0.2, sphere_material));
                } else {
                    // Glass
                    sphere_material = MakeSharedPointer<Dielectric>(1.5);
                    world.add(MakeSharedPointer<Sphere>(center, 0.2, sphere_material));
                }
            }
        }
    }

    auto material1 = MakeSharedPointer<Dielectric>(1.5);
    world.add(MakeSharedPointer<Sphere>(Point3(0, 1, 0), 1.0, material1));

    auto material2 = MakeSharedPointer<Lambertian>(Color(0.4, 0.2, 0.1));
    world.add(MakeSharedPointer<Sphere>(Point3(-4, 1, 0), 1.0, material2));

    auto material3 = MakeSharedPointer<Metal>(Color(0.7, 0.6, 0.5), 0.0);
    world.add(MakeSharedPointer<Sphere>(Point3(4, 1, 0), 1.0, material3));

    world = HittableList(MakeSharedPointer<BvhNode>(world));
    
    Camera cam;
    cam.aspect_ratio     = 16.0 / 9.0;
    cam.image_width      = 400;
    cam.samples_per_pixel = 100;
    cam.max_depth        = 50;
    cam.vfov             = 20;
    cam.lookfrom         = Point3(13, 2, 3);
    cam.lookat           = Point3(0, 0, 0);
    cam.vup              = Vector3(0, 1, 0);
    cam.defocus_angle    = 0.6;
    cam.focus_dist       = 10.0;

    cam.render(world);
}

int main() {

	auto t0 = std::chrono::steady_clock::now();
	dev();
	auto t1 = std::chrono::steady_clock::now();
	print_ray_count();
	std::chrono::duration<f64> elapsed = t1 - t0;
	Log("Render time: {:.3f}s", elapsed.count());
	
	return 0;
}

