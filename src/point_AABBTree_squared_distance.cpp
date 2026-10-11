#include "point_AABBTree_squared_distance.h"
#include <queue> // std::priority_queue

bool point_AABBTree_squared_distance(
    const Eigen::RowVector3d & query,
    const std::shared_ptr<AABBTree> & root,
    const double min_sqrd,
    const double max_sqrd,
    double & sqrd,
    std::shared_ptr<Object> & descendant)
{
  ////////////////////////////////////////////////////////////////////////////
  // Replace with your code here
  sqrd = max_sqrd;
  descendant = nullptr;
  bool found = false;

  std::priority_queue< std::pair<double, std::shared_ptr<Object> > > queue;

  double root_distance = point_box_squared_distance(query, root->box);
  queue.push(std::make_pair(-root_distance, root));

  while(!queue.empty()) {
      double box_distance = -queue.top().first;
      std::shared_ptr<Object> current = queue.top().second;
      queue.pop();

      if(box_distance >= sqrd) {
          break;
      }

      std::shared_ptr<AABBTree> tree = std::dynamic_pointer_cast<AABBTree>(current);

      if(tree) {
          if(tree->left != nullptr) {
              double left_distance = point_box_squared_distance(query, tree->left->box);
              queue.push(std::make_pair(-left_distance, tree->left));
          }
          if(tree->right != nullptr) {
              double right_distance = point_box_squared_distance(query, tree->right->box);
              queue.push(std::make_pair(-right_distance, tree->right));
          }
      }
      else {
          double leaf_distance;
          std::shared_ptr<Object> unused;
          bool hit = current->point_squared_distance(query, min_sqrd, sqrd, leaf_distance, unused);
          if(hit) {
              sqrd = leaf_distance;
              descendant = current;
              found = true;
          }
      }
  }

  return found;
  ////////////////////////////////////////////////////////////////////////////
}
