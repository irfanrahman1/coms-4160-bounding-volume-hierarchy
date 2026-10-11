#include "triangle_triangle_intersection.h"
#include "ray_intersect_triangle.h"
#include <Eigen/Dense>
#include <cmath>

bool triangle_triangle_intersection(
  const Eigen::RowVector3d & A0,
  const Eigen::RowVector3d & A1,
  const Eigen::RowVector3d & A2,
  const Eigen::RowVector3d & B0,
  const Eigen::RowVector3d & B1,
  const Eigen::RowVector3d & B2)
{
  ////////////////////////////////////////////////////////////////////////////
  // Replace with your code here:
  Eigen::RowVector3d a_corners[3] = {A0, A1, A2};
  Eigen::RowVector3d b_corners[3] = {B0, B1, B2};

  Eigen::RowVector3d nA = (A1 - A0).cross(A2 - A0);
  Eigen::RowVector3d nB = (B1 - B0).cross(B2 - B0);

  bool same_plane = true;
  for(int i = 0; i < 3; i++) {
      double height = nA.dot(b_corners[i] - A0);
      if(std::fabs(height) > 1e-10 * nA.norm()) {
          same_plane = false;
      }
  }

  if(!same_plane) {
      for(int i = 0; i < 3; i++) {
          Eigen::RowVector3d start = a_corners[i];
          Eigen::RowVector3d end = a_corners[(i + 1) % 3];
          Ray edge(start.transpose(), (end - start).transpose());
          double t;
          if(ray_intersect_triangle(edge, B0, B1, B2, 0, 1, t)) {
              return true;
          }
      }

      for(int i = 0; i < 3; i++) {
          Eigen::RowVector3d start = b_corners[i];
          Eigen::RowVector3d end = b_corners[(i + 1) % 3];
          Ray edge(start.transpose(), (end - start).transpose());
          double t;
          if(ray_intersect_triangle(edge, A0, A1, A2, 0, 1, t)) {
              return true;
          }
      }

      return false;
  }

  for(int i = 0; i < 3; i++) {
      Eigen::RowVector3d p1 = a_corners[i];
      Eigen::RowVector3d p2 = a_corners[(i + 1) % 3];

      for(int j = 0; j < 3; j++) {
          Eigen::RowVector3d q1 = b_corners[j];
          Eigen::RowVector3d q2 = b_corners[(j + 1) % 3];

          double side_q1 = (p2 - p1).cross(q1 - p1).dot(nA);
          double side_q2 = (p2 - p1).cross(q2 - p1).dot(nA);
          double side_p1 = (q2 - q1).cross(p1 - q1).dot(nA);
          double side_p2 = (q2 - q1).cross(p2 - q1).dot(nA);

          bool same_line = (side_q1 == 0 && side_q2 == 0);
          if(!same_line) {
              if(side_q1 * side_q2 <= 0 && side_p1 * side_p2 <= 0) {
                  return true;
              }
          }
      }
  }

  for(int k = 0; k < 3; k++) {
      Eigen::RowVector3d P = b_corners[k];
      double side0 = (A1 - A0).cross(P - A0).dot(nA);
      double side1 = (A2 - A1).cross(P - A1).dot(nA);
      double side2 = (A0 - A2).cross(P - A2).dot(nA);
      if(side0 >= 0 && side1 >= 0 && side2 >= 0) {
          return true;
      }
  }

  for(int k = 0; k < 3; k++) {
      Eigen::RowVector3d P = a_corners[k];
      double side0 = (B1 - B0).cross(P - B0).dot(nB);
      double side1 = (B2 - B1).cross(P - B1).dot(nB);
      double side2 = (B0 - B2).cross(P - B2).dot(nB);
      if(side0 >= 0 && side1 >= 0 && side2 >= 0) {
          return true;
      }
  }

  return false;
  ////////////////////////////////////////////////////////////////////////////
}
