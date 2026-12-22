#include "graphics.h"
#include "hittable.h"
#include "camera.h"
#include "material.h"
#include "base.h"
#include "bvh.h"
#include "Texture.h"

void BouncingSpheres() {
    HittableList world;

    auto Checker = MakeShared<CheckerTexture>(
    	0.32, Color(.2, .3, .1), Color(.9, .9, .9)
    );
    world.add(MakeShared<Sphere>(
		Point3(0,-1000,0), 
		1000, 
		MakeShared<Lambertian>(Checker)
    ));

    auto ground_material = MakeShared<Lambertian>(Color(0.5, 0.5, 0.5));
    world.add(MakeShared<Sphere>(Point3(0, -1000, 0), 1000, ground_material));

    for (int a = -11; a < 11; a++) {
        for (int b = -11; b < 11; b++) {
            auto choose_mat = random_double();
            Point3 center(a + 0.9 * random_double(), 0.2, b + 0.9 * random_double());

            if ((center - Point3(4, 0.2, 0)).length() > 0.9) {
                Shared<Material> sphere_material;

                if (choose_mat < 0.8) {
                    // Diffuse
                    auto albedo = Color::random() * Color::random();
                    sphere_material = MakeShared<Lambertian>(albedo);
                    auto center2 = center + Vector3(0, random_double(0,.5), 0);
                    world.add(MakeShared<Sphere>(center, center2, 0.2, sphere_material));
                } else if (choose_mat < 0.95) {
                    // Metal
                    auto albedo = Color::random(0.5, 1);
                    auto fuzz = random_double(0, 0.5);
                    sphere_material = MakeShared<Metal>(albedo, fuzz);
                    world.add(MakeShared<Sphere>(center, 0.2, sphere_material));
                } else {
                    // Glass
                    sphere_material = MakeShared<Dielectric>(1.5);
                    world.add(MakeShared<Sphere>(center, 0.2, sphere_material));
                }
            }
        }
    }

    auto material1 = MakeShared<Dielectric>(1.5);
    world.add(MakeShared<Sphere>(Point3(0, 1, 0), 1.0, material1));

    auto material2 = MakeShared<Lambertian>(Color(0.4, 0.2, 0.1));
    world.add(MakeShared<Sphere>(Point3(-4, 1, 0), 1.0, material2));

    auto material3 = MakeShared<Metal>(Color(0.7, 0.6, 0.5), 0.0);
    world.add(MakeShared<Sphere>(Point3(4, 1, 0), 1.0, material3));

    world = HittableList(MakeShared<BvhNode>(world));
    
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

void CheckeredSpheres() {
	HittableList world;

	auto Checker = MakeShared<CheckerTexture>(
		.32,
		Color(.2,.3,.1),
		Color(.9,.9,.9)
	);

	world.add(MakeShared<Sphere>(Point3(0,-10,0), 10, MakeShared<Lambertian>(Checker)));
	world.add(MakeShared<Sphere>(Point3(0,10,0), 10, MakeShared<Lambertian>(Checker)));
	
	Camera cam;
	cam.aspect_ratio = 16.0 / 9.0;
	cam.image_width = 400;
	cam.samples_per_pixel = 100;
	cam.max_depth = 50;
	cam.vfov = 20;
	cam.lookfrom = Point3(13,2,3);
	cam.lookat = Point3(0,0,0);
	cam.vup = Vector3(0,1,0);
	cam.defocus_angle = 0;
	cam.render(world);
} 

int main() {

	Function<void()> TargetFunction;	

	switch (1) {
		case 0:
			TargetFunction = BouncingSpheres; 
			break;
		case 1:
			TargetFunction = CheckeredSpheres; 
			break;
	}

	auto t0 = std::chrono::steady_clock::now();
	TargetFunction();
	auto t1 = std::chrono::steady_clock::now();
	PrintRayCount();
	std::chrono::duration<f64> elapsed = t1 - t0;
	Log("Render time: {:.3f}s", elapsed.count());
	
	return 0;
}


