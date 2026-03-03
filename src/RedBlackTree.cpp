#include "RedBlackTree.h"

RedBlackTree::RedBlackTree()
    : root(nullptr)
{
}

RedBlackTree::~RedBlackTree()
{
    clear();
}

void RedBlackTree::clear()
{
    clear(root);
    root = nullptr;
}

void RedBlackTree::clear(ResearcherNode *node)
{
    //TODO:
    if (node==nullptr){
        return;
    }
    clear(node->right);
    clear(node->left);
    delete node;
}

ResearcherNode *RedBlackTree::findResearcher(const std::string &fullName) const
{
    return find(root, fullName);
}

ResearcherNode *RedBlackTree::find(ResearcherNode *node, const std::string &fullName) const
{

//TODO: search and find researcher by name
    while (node!=nullptr){
        if (fullName < node->data.fullName){
            node=node->left;
        }else if (fullName > node->data.fullName){
            node=node->right;
        }else{
            return node;
        }
    }

    return nullptr;
}

bool RedBlackTree::insertResearcher(const Researcher &researcher)
{
    //attempt to insert, erturn true if success, false otherwise
    //return false;//temporary, you may delete this
    ResearcherNode *newNode= new ResearcherNode(researcher);
    //perform bst insertion
    bool inserted=false;
    root=bstInsert(root,newNode,inserted);
    if (!inserted){
        delete newNode;
        return false;
    }
    //fix redblack tree properties
    insertFixup(newNode);
    //ensure root is black
    root->color=BLACK;
    return true;
}

ResearcherNode *RedBlackTree::bstInsert(ResearcherNode *current, ResearcherNode *node, bool &inserted)
{
    // TODO:
    // 1) Standard BST insert by node->data.fullName.
    // 2) If tree is empty, node becomes root (set inserted = true).
    // 3) If name already exists, inserted = false and return current without inserting.
    // 4) Otherwise insert and set inserted = true.
    // 5) Do not modify colors here (node->color already RED).

    //if tree is empty,node becomes root
    if (current==nullptr){
        inserted=true;
        node->parent=nullptr;
        return node;
    }
    ResearcherNode *parent=nullptr;
    ResearcherNode *temp=current;
    //standart bst insertion
    while (temp!=nullptr){
        parent=temp;
        if (node->data.fullName < temp->data.fullName){
            temp=temp->left;
        }else if (node->data.fullName > temp->data.fullName){
            temp=temp->right;
        }else{
            //duplicate name found
            inserted=false;
            return current;
        }
    }
    //set parent and inserted node
    node->parent=parent;
    if(node->data.fullName < parent->data.fullName){
        parent->left=node;
    }else {
        parent->right=node;
    }
    inserted=true;
    return current;
}

void RedBlackTree::insertFixup(ResearcherNode *node)
{
    // TODO: Standard Red-Black insertion fixup.
    // While parent is RED, handle cases based on uncle's color and position.
    // Ensure root becomes BLACK at the end.

    while(node!=root && node->parent->color==RED){
        if (node->parent == node->parent->parent->left){
            ResearcherNode *uncle=node->parent->parent->right;
            //case1 uncle is red
            if (uncle!=nullptr && uncle->color==RED){
                node->parent->color=BLACK;
                uncle->color=BLACK;
                node->parent->parent->color=RED;
                node=node->parent->parent;
            }
            else{
                //case2 node is right child
                if (node==node->parent->right){
                    node=node->parent;
                    rotateLeft(node);
                }
                //case3 node is left child
                node->parent->color=BLACK;
                node->parent->parent->color=RED;
                rotateRight(node->parent->parent);
            }
        }else{
            ResearcherNode *uncle=node->parent->parent->left;
            //case1 uncle is red
            if(uncle!=nullptr && uncle->color==RED){
                node->parent->color=BLACK;
                uncle->color=BLACK;
                node->parent->parent->color=RED;
                node=node->parent->parent;
            }else{
                //case2 node is left child
                if(node==node->parent->left){
                    node=node->parent;
                    rotateRight(node);
                }
                //case3 node is right child
                node->parent->color=BLACK;
                node->parent->parent->color=RED;
                rotateLeft(node->parent->parent);
            }
        }
    }
}

bool RedBlackTree::removeResearcher(const std::string &fullName)
{
    // TODO:
    // 1) Find node z with data.fullName == fullName.
    // 2) If not found, return false.
    // 3) Perform standard RBT delete:
    //    - Track original color of removed node.
    //    - If a black node is removed, call deleteFixup on the appropriate child.
    // 4) Free node memory.
    // 5) Return true.
    ResearcherNode *z=findResearcher(fullName);
    if (z==nullptr){
        return false;
    }
    ResearcherNode *y=z;
    ResearcherNode *x=nullptr;
    Color originalColor=y->color;
    
    if(z->left==nullptr){
        //replace with right child
        x=z->right;
        if (z->parent ==nullptr){
            root=x;
        }else if(z==z->parent->left){
            z->parent->left=x;
        }else{
            z->parent->right=x;
        }

        if (x!=nullptr){
            x->parent=z->parent;
        }
   }else if (z->right==nullptr){
        //replace with left child
        x=z->left;
        if (z->parent==nullptr){
            root=x;
        }else if (z==z->parent->left){
            z->parent->left=x;
        }else{
            z->parent->right=x;
        }
        
        if (x!=nullptr){
            x->parent=z->parent;
        }
   }else{
        //two children find successor
        y=minimum(z->right);
        originalColor=y->color;
        x=y->right;
        //splice out
        if (y->parent==nullptr){
            root=y->right;
        }else if (y==y->parent->left){
            y->parent->left=y->right;
        }else{
            y->parent->right=y->right;
        }

        if (y->right !=nullptr){
            y->right->parent=y->parent;
        }
        //replace z 
        y->right=z->right;
        if (y->right !=nullptr){
            y->right->parent=y;
        }
        
        if (z->parent==nullptr){
            root=y;
        }else if (z==z->parent->left){
            z->parent->left=y;
        }else{
            z->parent->right=y;
        }

        if(y!=nullptr){
            y->parent=z->parent;
        }
        y->left=z->left;
        if(y->left!=nullptr){
            y->left->parent=y;
        }
        y->color=z->color;
   }
   if (originalColor==BLACK && x!=nullptr){
    //handle the case where x might be nullptr
        ResearcherNode *xParent= (x!=nullptr) ? x->parent : (z->parent!=nullptr) ? z->parent : nullptr;
        deleteFixup(x,xParent);
   }
   delete z;
   return true;
    //return false;
}

void RedBlackTree::deleteFixup(ResearcherNode *node, ResearcherNode *parent)
{
    // TODO: Standard Red-Black deletion fixup.
    while (node != root && (node == nullptr || node->color == BLACK)){
        //handle double black
        if (node == parent->left){
            ResearcherNode *sibling = parent->right;
            //sibling is red
            if (sibling != nullptr && sibling->color == RED){
                sibling->color = BLACK;
                parent->color = RED;
                rotateLeft(parent);
                sibling = parent->right;
            }    
            //sibling has black children 
            if ((sibling->left == nullptr || sibling->left->color == BLACK) && (sibling->right == nullptr || sibling->right->color == BLACK)){
                sibling->color = RED;
                node = parent;
                parent = node->parent;
            }else{
                //inner nephew is red
                if (sibling->right == nullptr || sibling->right->color == BLACK){
                    if (sibling->left != nullptr){
                        sibling->left->color = BLACK;
                    }
                    sibling->color = RED;
                    rotateRight(sibling);
                    sibling = parent->right;
                }
                //outher nephew is red
                sibling->color = parent->color;
                parent->color = BLACK;
                if (sibling->right != nullptr){
                    sibling->right->color = BLACK;
                }  
                rotateLeft(parent);
                node = root;
            }
        }else{
            //same case for right children
            ResearcherNode *sibling = parent->left;
            if (sibling != nullptr && sibling->color == RED){
                //sibling is red
                sibling->color = BLACK;
                parent->color = RED;
                rotateRight(parent);
                sibling = parent->left;
            }
            //sibling has black children
            if ((sibling->right == nullptr || sibling->right->color == BLACK) && (sibling->left == nullptr || sibling->left->color == BLACK)){
                sibling->color = RED;
                node = parent;
                parent = node->parent;
            }else{
                //inner nephew is red
                if (sibling->left == nullptr || sibling->left->color == BLACK){
                    if (sibling->right != nullptr){
                        sibling->right->color = BLACK;
                    }
                    sibling->color = RED;
                    rotateLeft(sibling);
                    sibling = parent->left;
                }
                //nephew is red
                sibling->color = parent->color;
                parent->color = BLACK;
                if (sibling->left != nullptr){
                    sibling->left->color = BLACK;
                }         
                rotateRight(parent);
                node = root;
            }
        }
    }
    //ensure node is black
    if (node != nullptr){
        node->color = BLACK;
    }
}



ResearcherNode *RedBlackTree::minimum(ResearcherNode *node) const
{
    // TODO: Return leftmost node in subtree.
    if(node==nullptr){
        return nullptr;
    }
    while(node->left!=nullptr){
        node=node->left;
    }
    return node;
}

void RedBlackTree::rotateLeft(ResearcherNode *x)
{
    // TODO: Standard left rotation.
    ResearcherNode *y=x->right;
    x->right=y->left;
    if(y->left !=nullptr){
        y->left->parent=x;
    }
    y->parent=x->parent;
    if(x->parent==nullptr){
        root=y;
    }else if (x==x->parent->left){
        x->parent->left=y;
    }else{
        x->parent->right=y;
    }
    y->left=x;
    x->parent=y;
}

void RedBlackTree::rotateRight(ResearcherNode *y)
{
    // TODO: Standard right rotation.
    ResearcherNode *x=y->left;
    y->left=x->right;

    if(x->right !=nullptr){
        x->right->parent=y;
    }
    x->parent=y->parent;

    if (y->parent==nullptr){
        root=x;
    }else if (y==y->parent->right){
        y->parent->right=x;
    }else{
        y->parent->left=x;
    }
    x->right=y;
    y->parent=x;
}

int RedBlackTree::getResearcherCount() const
{
    return getResearcherCount(root);
}

int RedBlackTree::getResearcherCount(ResearcherNode *node) const
{
    // TODO: return size of subtree.
    if(node==nullptr){
        return 0;
    }
    return 1 + getResearcherCount(node->right)+getResearcherCount(node->left);
}

int RedBlackTree::getTotalLoad() const
{
    return getTotalLoad(root);
}

int RedBlackTree::getTotalLoad(ResearcherNode *node) const
{
    // TODO: sum of data.numAssigned in subtree.
    if (node==nullptr){
        return 0;
    }
    return node->data.numAssigned +getTotalLoad(node->right)+getTotalLoad(node->left);
}

void RedBlackTree::traversePreOrderForStats() const
{
    traversePreOrderForStats(root);
}

void RedBlackTree::traversePreOrderForStats(ResearcherNode *node) const
{
    // TODO:
    // Pre-order traversal (node, left, right).
    // Students will decide what exactly to print in PRINT_STATS.
    if (node==nullptr){
        return;
    }
    std::cout << node->data.fullName << " " << node->data.capacity << " " << node->data.numAssigned << "\n";
    traversePreOrderForStats(node->left);
    traversePreOrderForStats(node->right);
}
