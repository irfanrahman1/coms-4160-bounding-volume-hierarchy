#include "ray_intersect_triangle_mesh_brute_force.h"
#include "ray_intersect_triangle.h"

bool ray_intersect_triangle_mesh_brute_force(
  const Ray & ray,
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & F,
  const double min_t,
  const double max_t,
  double & hit_t,
  int & hit_f)
{
  ////////////////////////////////////////////////////////////////////////////
  // Replace with your code here:
  bool hit_something = false;

  for(int f = 0; f < F.rows(); f++) {
      Eigen::RowVector3d A = V.row(F(f, 0));
      Eigen::RowVector3d B = V.row(F(f, 1));
      Eigen::RowVector3d C = V.row(F(f, 2));

      double t;
      bool did_hit = ray_intersect_triangle(ray, A, B, C, min_t, max_t, t);

      if(did_hit) {
          if(!hit_something || t < hit_t) {
              hit_something = true;
              hit_t = t;
              hit_f = f;
          }
      }
  }

  return hit_something;
  ////////////////////////////////////////////////////////////////////////////
}
