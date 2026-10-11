#include "ray_intersect_triangle.h"
#include <Eigen/Dense>

bool ray_intersect_triangle(
  const Ray & ray,
  const Eigen::RowVector3d & A,
  const Eigen::RowVector3d & B,
  const Eigen::RowVector3d & C,
  const double min_t,
  const double max_t,
  double & t)
{
  ////////////////////////////////////////////////////////////////////////////
  // Replace with your code here:
  Eigen::Vector3d a = A.transpose();
  Eigen::Vector3d b = B.transpose();
  Eigen::Vector3d c = C.transpose();

  Eigen::Vector3d AB = b - a;
  Eigen::Vector3d AC = c - a;

  Eigen::Matrix3d M;
  M.col(0) = AB;
  M.col(1) = AC;
  M.col(2) = -ray.direction;

  if(M.determinant() == 0) {
      return false;
  }

  Eigen::Vector3d right_side = ray.origin - a;

  Eigen::Vector3d answer = M.inverse() * right_side;
  double beta = answer(0);
  double gamma = answer(1);
  double answer_t = answer(2);

  if(beta < 0) {
      return false;
  }
  if(gamma < 0) {
      return false;
  }
  if(beta + gamma > 1) {
      return false;
  }

  if(answer_t < min_t) {
      return false;
  }
  if(answer_t > max_t) {
      return false;
  }

  t = answer_t;
  return true;
  ////////////////////////////////////////////////////////////////////////////
}

