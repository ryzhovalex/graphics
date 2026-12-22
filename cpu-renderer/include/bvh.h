#pragma once

#include "aabb.h"
#include "hittable.h"
#include "base.h"

class BvhNode : public Hittable {
public:
	BvhNode(HittableList list) : BvhNode(list.objects, 0, list.objects.size()) {}
	
	// Build the bounding box of the span of source objects.
	BvhNode(
		Vector<SharedPointer<Hittable>>& objects, usize start, usize end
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
			left  = MakeSharedPointer<BvhNode>(objects, start, mid);
			right = MakeSharedPointer<BvhNode>(objects, mid, end);
		}
	}

	bool hit(const Ray& r, Interval rt, HitRecord& rec) const override {
		if (!bbox.hit(r, rt)) return false;
		
		bool hit_left = left->hit(r, rt, rec);
		bool hit_right = right->hit(r, Interval(rt.min, hit_left ? rec.t : rt.max), rec);

		return hit_left || hit_right;
	}

	AABB BoundingBox() const override { return bbox; }
	
private:
	SharedPointer<Hittable> left;
	SharedPointer<Hittable> right;
	AABB bbox;

	static bool box_compare(
		const SharedPointer<Hittable> a, const SharedPointer<Hittable> b, int axis_index
	) {
		auto a_AxisInterval = a->BoundingBox().AxisInterval(axis_index);
		auto b_AxisInterval = b->BoundingBox().AxisInterval(axis_index);
		return a_AxisInterval.min < b_AxisInterval.min;
	}

	static bool box_x_compare(
		const SharedPointer<Hittable> a, const SharedPointer<Hittable> b
	) {
		return box_compare(a, b, 0);		
	}
	
	static bool box_y_compare(
		const SharedPointer<Hittable> a, const SharedPointer<Hittable> b
	) {
		return box_compare(a, b, 1);		
	}
	
	static bool box_z_compare(
		const SharedPointer<Hittable> a, const SharedPointer<Hittable> b
	) {
		return box_compare(a, b, 2);		
	}
};

