#include "point_box_squared_distance.h"

double point_box_squared_distance(
  const Eigen::RowVector3d & query,
  const BoundingBox & box)
{
  ////////////////////////////////////////////////////////////////////////////
  // Replace with your code here
  double total = 0;

  for(int i = 0; i < 3; i++) {
      double q = query(i);
      double box_min = box.min_corner(i);
      double box_max = box.max_corner(i);

      double gap = 0;
      if(q < box_min) {
          gap = box_min - q;
      }
      else if(q > box_max) {
          gap = q - box_max;
      }

      total = total + gap * gap;
  }

  return total;
  ////////////////////////////////////////////////////////////////////////////
}
