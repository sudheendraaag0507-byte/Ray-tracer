#pragma once

#include <main_rytrc.h>
#include <hittable.h>
#include <aabb.h>
#include <algorithm>

class bvh : public hittable {
	public:
		
		bvh(hit_list& list) : bvh(list.objects, 0, list.objects.size()) {}

		bvh(std::vector<shared_ptr<hittable>>& objects , size_t start , size_t end) {
			int rnd_int = random_int(0, 2) ;
			auto comparator = (rnd_int) == 0 ? x_cmp : (rnd_int == 1) ? y_cmp : z_cmp ;
			
			size_t span = end - start ;
			if (span == 1) {
				left = right = objects[start];
			}
			else if (span == 2) {
				left = objects[start];
				right = objects[start + 1];
			}
			else {
				sort(objects.begin() + start, objects.begin() + end , comparator);

				auto mid = start + span/2 ;
				left = make_shared<bvh>(objects,start,mid);
				right = make_shared<bvh>(objects,mid,end);

			}

			bbox = aabb(left->bounding_box() , right->bounding_box());
		}

		static bool box_cmp(shared_ptr<hittable>& a, shared_ptr<hittable>& b, int index) {
			auto a_interval = a->bounding_box().axis(index);
			auto b_interval = b->bounding_box().axis(index);

			return a_interval.min < b_interval.min ;
		}

		static bool x_cmp(shared_ptr<hittable>& a, shared_ptr<hittable>& b) {
			return box_cmp(a,b,0);
		}
		static bool y_cmp(shared_ptr<hittable>& a, shared_ptr<hittable>& b) {
			return box_cmp(a, b, 1);
		}
		static bool z_cmp(shared_ptr<hittable>& a, shared_ptr<hittable>& b) {
			return box_cmp(a, b, 2);
		}

		bool hit(const ray& i_ray, hit_rec& rec , double min ,double max) const override {

			auto ray_t = interval(min, max);

			if (!bbox.hit(i_ray, ray_t))
				return false;

			bool hit_left = left->hit(i_ray, rec, ray_t.min, ray_t.max);
			bool hit_right = right->hit(i_ray, rec, ray_t.min, hit_left ? rec.t : ray_t.max);

			return hit_left || hit_right ;

		}

		aabb bounding_box() const override { return bbox; }

	private:
		shared_ptr<hittable> left;
		shared_ptr<hittable> right;
		aabb bbox;
};
