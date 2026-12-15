#pragma once

#include "vector.h"
#include <iostream>

using Color = Vector3;

void write_color(std::ostream& out, const Color& pixel_color) {
	auto r = pixel_color.x();
	auto g = pixel_color.y();
	auto b = pixel_color.z();
	
	// Translate the [0,1] component values to the byte range [0,255].
	int rbyte = int(255.999 * r);
	int gbyte = int(255.999 * g);
	int bbyte = int(255.999 * b);
	
	// Write out the pixel Color components.
	out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
}


