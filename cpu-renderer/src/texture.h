#pragma once

class Texture {
public:
	virtual ~Texture() = default;
	virtual Color Value(f64 u, f64 v, const Point3& p) const = 0;
};

class SolidColor : public Texture {
public:
	SolidColor(const Color& albedo) : albedo(albedo) {}

	SolidColor(f64 red, f64 green, f64 blue) : SolidColor(Color(red,green,blue)) {}

	Color Value(f64 u, f64 v, const Point3& p) const override {
		return albedo;
	}
private:
	Color albedo;
};

class CheckerTexture : public Texture {
public:
	CheckerTexture(f64 scale, Shared<Texture> even, Shared<Texture> odd)
		: InvScale(1.0 / scale), even(even), odd(odd) {}
	
	CheckerTexture(f64 scale, const Color& c1, const Color& c2)
		: CheckerTexture(
			scale, MakeShared<SolidColor>(c1), MakeShared<SolidColor>(c2)
		) {}
	
	Color Value(f64 u, f64 v, const Point3& p) const override {
		auto x = int(std::floor(InvScale * p.x()));
		auto y = int(std::floor(InvScale * p.y()));
		auto z = int(std::floor(InvScale * p.z()));
		bool isEven = (x + y + z) % 2 == 0;
		return isEven ? even->Value(u, v, p) : odd->Value(u, v, p);
	}
private:
	f64 InvScale;
	Shared<Texture> even;
	Shared<Texture> odd;
};


