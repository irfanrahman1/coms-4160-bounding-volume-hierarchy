#include "AABBTree.h"
#include "insert_box_into_box.h"

AABBTree::AABBTree(
  const std::vector<std::shared_ptr<Object> > & objects,
  int a_depth): 
  depth(std::move(a_depth)), 
  num_leaves(objects.size())
{
  ////////////////////////////////////////////////////////////////////////////
  // Add your code here
  for(int k = 0; k < (int)objects.size(); k++) {
      insert_box_into_box(objects[k]->box, box);
  }

  if(objects.size() == 0) {
      left = nullptr;
      right = nullptr;
  }
  else if(objects.size() == 1) {
      left = objects[0];
      right = nullptr;
  }
  else if(objects.size() == 2) {
      left = objects[0];
      right = objects[1];
  }
  else {
      int axis = 0;
      double longest = box.max_corner(0) - box.min_corner(0);
      for(int i = 1; i < 3; i++) {
          double length = box.max_corner(i) - box.min_corner(i);
          if(length > longest) {
              longest = length;
              axis = i;
          }
      }

      double middle = (box.min_corner(axis) + box.max_corner(axis)) / 2.0;

      std::vector<std::shared_ptr<Object> > left_objects;
      std::vector<std::shared_ptr<Object> > right_objects;
      for(int k = 0; k < (int)objects.size(); k++) {
          double center = objects[k]->box.center()(axis);
          if(center < middle) {
              left_objects.push_back(objects[k]);
          }
          else {
              right_objects.push_back(objects[k]);
          }
      }

      if(left_objects.size() == 0 || right_objects.size() == 0) {
          left_objects.clear();
          right_objects.clear();
          int half = objects.size() / 2;
          for(int k = 0; k < (int)objects.size(); k++) {
              if(k < half) {
                  left_objects.push_back(objects[k]);
              }
              else {
                  right_objects.push_back(objects[k]);
              }
          }
      }

      left = std::make_shared<AABBTree>(left_objects, depth + 1);
      right = std::make_shared<AABBTree>(right_objects, depth + 1);
  }
  ////////////////////////////////////////////////////////////////////////////
}
