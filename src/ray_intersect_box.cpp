#include "ray_intersect_box.h"
#include <iostream>

bool ray_intersect_box(
  const Ray & ray,
  const BoundingBox& box,
  const double min_t,
  const double max_t)
{
  ////////////////////////////////////////////////////////////////////////////
  // Replace with your code here:
  double t_enter = min_t;
  double t_exit = max_t;

  for(int i = 0; i < 3; i++) {
      double o = ray.origin(i);
      double d = ray.direction(i);
      double box_min = box.min_corner(i);
      double box_max = box.max_corner(i);

      if(box_min > box_max) {
          return false;
      }

      if(d == 0) {
          if(o < box_min) {
              return false;
          }
          if(o > box_max) {
              return false;
          }
      }
      else {
          double t1 = (box_min - o) / d;
          double t2 = (box_max - o) / d;

          if(t1 > t2) {
              double temp = t1;
              t1 = t2;
              t2 = temp;
          }

          if(t1 > t_enter) {
              t_enter = t1;
          }
          if(t2 < t_exit) {
              t_exit = t2;
          }
      }
  }

  if(t_enter > t_exit) {
      return false;
  }
  return true;
  ////////////////////////////////////////////////////////////////////////////
}
