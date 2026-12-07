#pragma once
#include <main_rytrc.h>

class aabb {
	public:
	 interval x , y , z;

	 aabb() {}

	 aabb(const interval& int0 , const interval& int1 , const interval& int2) : x(int0) , y(int1) , z(int2) {}

	 aabb(const point3& point0,const point3& point1) {
		x = point0[0] >= point1[0] ? interval(point1.x(), point0.x()) : interval(point0.x(), point1.x());
		y = point0[1] >= point1[1] ? interval(point1.y(), point0.y()) : interval(point0.y(), point1.y());
		z = point0[2] >= point1[2] ? interval(point1.z(), point0.z()) : interval(point0.z(), point1.z());
	 }

	 aabb(const aabb& b1, const aabb& b2){
		x = interval(std::min(b1.x.min,b2.x.min), std::max(b1.x.max, b2.x.max));
		y = interval(std::min(b1.y.min, b2.y.min), std::max(b1.y.max, b2.y.max));
		z = interval(std::min(b1.z.min, b2.z.min), std::max(b1.z.max, b2.z.max));
	 }

	 const interval& axis(int axis) const {
		 return axis == 0 ? x : axis == 1 ? y : z ;
	 }

	 bool hit(const ray& i_ray,interval& t_range)const {
		vec3 origin = i_ray.point();
		vec3 direction = i_ray.direction();
		
		double t0 , t1 ;
		for (int i = 0; i < 3; i++) {

			interval range = axis(i) ;

			t0 = (range.min - origin[i]) / direction[i] ;
			t1 = (range.max - origin[i]) / direction[i] ;

			if (t0 >= t1) {
				t_range.min < t1 ? t_range.min = t1 : t_range.min = t_range.min ;
				t_range.max > t0 ? t_range.max = t0 : t_range.max = t_range.max ;
				if( t_range.max <= t_range.min ) return false;
			}
			else {
				t_range.min < t0 ? t_range.min = t0 : t_range.min = t_range.min ;
				t_range.max > t1 ? t_range.max = t1 : t_range.max = t_range.max ;
				if (t_range.max <= t_range.min) return false;
			}
		}
		return true;
	 }


};
