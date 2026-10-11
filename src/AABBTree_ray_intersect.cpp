#include "AABBTree.h"

// See AABBTree.h for API
bool AABBTree::ray_intersect(
  const Ray& ray,
  const double min_t,
  const double max_t,
  double & t,
  std::shared_ptr<Object> & descendant) const 
{
  ////////////////////////////////////////////////////////////////////////////
  // Replace with your code here:
  if(!ray_intersect_box(ray, box, min_t, max_t)) {
      return false;
  }

  bool left_hit = false;
  double left_t = 0;
  std::shared_ptr<Object> left_descendant = nullptr;
  if(left != nullptr) {
      left_hit = left->ray_intersect(ray, min_t, max_t, left_t, left_descendant);
      if(left_hit && left_descendant == nullptr) {
          left_descendant = left;
      }
  }

  bool right_hit = false;
  double right_t = 0;
  std::shared_ptr<Object> right_descendant = nullptr;
  if(right != nullptr) {
      right_hit = right->ray_intersect(ray, min_t, max_t, right_t, right_descendant);
      if(right_hit && right_descendant == nullptr) {
          right_descendant = right;
      }
  }

  if(left_hit && right_hit) {
      if(left_t <= right_t) {
          t = left_t;
          descendant = left_descendant;
      }
      else {
          t = right_t;
          descendant = right_descendant;
      }
      return true;
  }
  if(left_hit) {
      t = left_t;
      descendant = left_descendant;
      return true;
  }
  if(right_hit) {
      t = right_t;
      descendant = right_descendant;
      return true;
  }
  return false;
  ////////////////////////////////////////////////////////////////////////////
}

