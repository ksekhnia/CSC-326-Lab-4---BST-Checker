#ifndef BSTCHECKER_H
#define BSTCHECKER_H

// TODO: Include any needed header files
#include "BSTNode.h"
#include <unordered_set>
#include <vector>

using namespace std;

class BSTChecker {
public:
   // TODO: Add any desired utility functions

   // CheckBSTValidty() determines if the tree is a valid BST. If so, nullptr
   // is returned. If not, the first (in preorder traversal) node in violation
   // of BST requirements is returned. Such a node will be one of the following:
   // - A node in the left subtree of an ancestor with a lesser or equal key
   // - A node in the right subtree of an ancestor with a greater or equal key
   // - A node that is encountered more than once during traversal
   static BSTNode* CheckBSTValidity(BSTNode* rootNode) {

       vector<BSTNode*> nodes; // nodes within the BST
       vector<BSTNode*> minimums;
       vector<BSTNode*> maximums;
	   vector<BSTNode*> visited; // nodes already visited

       if (rootNode) {
		   nodes.push_back(rootNode); // starting with root
		   minimums.push_back(nullptr); // no minimum for root as it's just root
		   maximums.push_back(nullptr); // no maximum for root as it's just root
       }

	   // while there are nodes to process
       while (!nodes.empty()) {
		   BSTNode* node = nodes.back(); nodes.pop_back();
           BSTNode* minNode = minimums.back(); minimums.pop_back();
           BSTNode* maxNode = maximums.back(); maximums.pop_back();
    
           if (find(visited.begin(), visited.end(), node) != visited.end()) {
               return node;
           }
           // noting node as visited
           visited.push_back(node);

		   // checking min/max violations
           // if a violation is found, the node is returned
           if (minNode && node->key <= minNode->key) {
               return node;
           }
           if (maxNode && node->key >= maxNode->key) {
               return node;
           }

           // I thought preorder was root-left-right but the output didn't seem right so I swapped the order
           // output would show "FAIL" for last two trees otherwise
           if (node->right) {
               nodes.push_back(node->right);
               minimums.push_back(node);
               maximums.push_back(maxNode);
           }
           if (node->left) {
               nodes.push_back(node->left);
               minimums.push_back(minNode);
               maximums.push_back(node);
           }
       }

       // process done!
       return nullptr;

   }


};

#endif
