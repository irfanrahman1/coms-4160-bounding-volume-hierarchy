#include "find_all_intersecting_pairs_using_AABBTrees.h"
#include "box_box_intersect.h"
// Hint: use a list as a queue
#include <list> 

void find_all_intersecting_pairs_using_AABBTrees(
  const std::shared_ptr<AABBTree> & rootA,
  const std::shared_ptr<AABBTree> & rootB,
  std::vector<std::pair<std::shared_ptr<Object>,std::shared_ptr<Object> > > & 
    leaf_pairs)
{
  ////////////////////////////////////////////////////////////////////////////
  // Add your code here
  std::list< std::pair<std::shared_ptr<Object>, std::shared_ptr<Object> > > queue;

  if(box_box_intersect(rootA->box, rootB->box)) {
      queue.push_back(std::make_pair(rootA, rootB));
  }

  while(!queue.empty()) {
      std::shared_ptr<Object> a = queue.front().first;
      std::shared_ptr<Object> b = queue.front().second;
      queue.pop_front();

      std::shared_ptr<AABBTree> a_tree = std::dynamic_pointer_cast<AABBTree>(a);
      std::shared_ptr<AABBTree> b_tree = std::dynamic_pointer_cast<AABBTree>(b);

      if(!a_tree && !b_tree) {
          leaf_pairs.push_back(std::make_pair(a, b));
      }
      else {
          std::vector<std::shared_ptr<Object> > a_list;
          if(a_tree) {
              if(a_tree->left != nullptr) {
                  a_list.push_back(a_tree->left);
              }
              if(a_tree->right != nullptr) {
                  a_list.push_back(a_tree->right);
              }
          }
          else {
              a_list.push_back(a);
          }

          std::vector<std::shared_ptr<Object> > b_list;
          if(b_tree) {
              if(b_tree->left != nullptr) {
                  b_list.push_back(b_tree->left);
              }
              if(b_tree->right != nullptr) {
                  b_list.push_back(b_tree->right);
              }
          }
          else {
              b_list.push_back(b);
          }

          for(int i = 0; i < (int)a_list.size(); i++) {
              for(int j = 0; j < (int)b_list.size(); j++) {
                  if(box_box_intersect(a_list[i]->box, b_list[j]->box)) {
                      queue.push_back(std::make_pair(a_list[i], b_list[j]));
                  }
              }
          }
      }
  }
  ////////////////////////////////////////////////////////////////////////////
}
