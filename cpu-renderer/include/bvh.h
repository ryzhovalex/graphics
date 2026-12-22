#pragma once

#include "aabb.h"
#include "hittable.h"
#include <algorithm>

class BvhNode : public Hittable {
public:
	BvhNode(HittableList list) : BvhNode(list.objects, 0, list.objects.size()) {}
	
	// Build the bounding box of the span of source objects.
	BvhNode(
		vector<shared_ptr<Hittable>>& objects, usize start, usize end
	) {
		// for optimization, we instead of taking random_int(0, 1) axis can split by the
		// longest
		bbox = AABB::empty;
		for (usize objectIndex=start; objectIndex < end; objectIndex++) {
			bbox = AABB(bbox, objects[objectIndex]->BoundingBox());
		}
		int axis = bbox.LongestAxis();
		
		auto comparator = (axis == 0) ? box_x_compare
		                : (axis == 1) ? box_y_compare
		                              : box_z_compare;
		usize object_span = end - start;

		if (object_span == 1) {
			left = right = objects[start];
		} else if (object_span == 2) {
			left = objects[start];
			right = objects[start+1];
		} else {
			std::sort(std::begin(objects) + start, std::begin(objects) + end, comparator);

			auto mid = start + object_span/2;
			left  = make_shared<BvhNode>(objects, start, mid);
			right = make_shared<BvhNode>(objects, mid, end);
		}
	}

	bool hit(const Ray& r, Interval rt, Hit_Record& rec) const override {
		if (!bbox.hit(r, rt)) return false;
		
		bool hit_left = left->hit(r, rt, rec);
		bool hit_right = right->hit(r, Interval(rt.min, hit_left ? rec.t : rt.max), rec);

		return hit_left || hit_right;
	}

	AABB BoundingBox() const override { return bbox; }
	
private:
	shared_ptr<Hittable> left;
	shared_ptr<Hittable> right;
	AABB bbox;

	static bool box_compare(
		const shared_ptr<Hittable> a, const shared_ptr<Hittable> b, int axis_index
	) {
		auto a_axis_interval = a->BoundingBox().axis_interval(axis_index);
		auto b_axis_interval = b->BoundingBox().axis_interval(axis_index);
		return a_axis_interval.min < b_axis_interval.min;
	}

	static bool box_x_compare(
		const shared_ptr<Hittable> a, const shared_ptr<Hittable> b
	) {
		return box_compare(a, b, 0);		
	}
	
	static bool box_y_compare(
		const shared_ptr<Hittable> a, const shared_ptr<Hittable> b
	) {
		return box_compare(a, b, 1);		
	}
	
	static bool box_z_compare(
		const shared_ptr<Hittable> a, const shared_ptr<Hittable> b
	) {
		return box_compare(a, b, 2);		
	}
};

