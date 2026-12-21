#pragma once

class Interval {
public:
	f64 min, max;
	
	Interval() : min(+infinity), max(-infinity) {}  // default interval is empty
	
	Interval(f64 min, f64 max) : min(min), max(max) {}

	// Create interval tightly enclosing the two input intervals.
	Interval(const Interval& a, const Interval& b) {
		min = a.min <= b.min ? a.min : b.min;	
		max = a.max >= b.max ? a.max : b.max;	
	}

	f64 size() const {
		return max - min;
	}

	bool contains(f64 x) const {
		return min <= x && x <= max;
	}

	bool surrounds(f64 x) const {
		return min < x && x < max;
	}

	f64 clamp(f64 x) const {
		if (x < min) return min;
		if (x > max) return max;
		return x;
	}

	// Pad interval by a given amount.
	Interval expand(f64 delta) const {
		auto padding = delta/2;
		return Interval(min - padding, max + padding);
	}

	static const Interval empty, universe;
};

const Interval Interval::empty    = Interval(+infinity, -infinity);
const Interval Interval::universe = Interval(-infinity, +infinity);
