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
    if (node != nullptr)
    {
        clear(node->left);
        clear(node->right);
        delete node;
    }
}

ResearcherNode *RedBlackTree::findResearcher(const std::string &fullName) const
{
    return find(root, fullName);
}

ResearcherNode *RedBlackTree::find(ResearcherNode *node, const std::string &fullName) const
{
    //TODO: search and find researcher by name
    if(node == nullptr)
    {
        return nullptr;
    }
    if(fullName == node->data.fullName)
    {
        return node;
    }
    else if(fullName <  node->data.fullName)
    {
        return find(node->left, fullName);
    }
    else
    {
        return find(node->right, fullName);
    }
}

bool RedBlackTree::insertResearcher(const Researcher &researcher)
{
    //attempt to insert, erturn true if success, false otherwise
    bool inserted = false;
    ResearcherNode *newNode = new ResearcherNode(researcher);
    root = bstInsert(root, newNode, inserted);
    if (inserted)
    {
        insertFixup(newNode);
        return true;
    }
    else
    {
        delete newNode; // clean up if not inserted
    }
    return false;//temporary, you may delete this
}

ResearcherNode *RedBlackTree::bstInsert(ResearcherNode *current, ResearcherNode *node, bool &inserted)
{
    // TODO:
    // 1) Standard BST insert by node->data.fullName.
    // 2) If tree is empty, node becomes root (set inserted = true).
    // 3) If name already exists, inserted = false and return current without inserting.
    // 4) Otherwise insert and set inserted = true.
    // 5) Do not modify colors here (node->color already RED).

    if (current == nullptr)
    {
        inserted = true;
        root = node;
        return node;
    }
    if (node->data.fullName < current->data.fullName)
    {
        if (current->left == nullptr)
        {
            current->left = node;
            node->parent = current;
            inserted = true;
        }
        else
        {
            current->left = bstInsert(current->left, node, inserted);
        }
    }
    else if (node->data.fullName > current->data.fullName)
    {
        if (current->right == nullptr)
        {
            current->right = node;
            node->parent = current;
            inserted = true;
        }
        else
        {
            current->right = bstInsert(current->right, node, inserted);
        }
    }
    else
    {
        // Name already exists
        inserted = false;
    }
    return current;
}

void RedBlackTree::insertFixup(ResearcherNode *node)
{
    // TODO: Standard Red-Black insertion fixup.
    // While parent is RED, handle cases based on uncle's color and position.
    // Ensure root becomes BLACK at the end.
    if(node->parent == nullptr)
    {
        node->color = BLACK;
        return;
    }
    
    while (node->parent != nullptr && node->parent->color == RED)
    {
        ResearcherNode *grandparent = node->parent->parent;
        
        if (node->parent == grandparent->left)
        {
            ResearcherNode *uncle = grandparent->right;
            
            // Case 1: Uncle is RED - Recolor
            if (uncle != nullptr && uncle->color == RED)
            {
                node->parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;
                node = grandparent;
            }
            else
            {
                // Case 2: Uncle is BLACK, node is right child - Left Rotation
                if (node == node->parent->right)
                {
                    node = node->parent;
                    rotateLeft(node);
                }
                
                // Case 3: Uncle is BLACK, node is left child - Right Rotation
                node->parent->color = BLACK;
                grandparent->color = RED;
                rotateRight(grandparent);
            }
        }
        else
        {
            ResearcherNode *uncle = grandparent->left;
            
            // Case 1 (mirror): Uncle is RED - Recolor
            if (uncle != nullptr && uncle->color == RED)
            {
                node->parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;
                node = grandparent;
            }
            else
            {
                // Case 2 (mirror): Uncle is BLACK, node is left child - Right Rotation
                if (node == node->parent->left)
                {
                    node = node->parent;
                    rotateRight(node);
                }
                
                // Case 3 (mirror): Uncle is BLACK, node is right child - Left Rotation
                node->parent->color = BLACK;
                grandparent->color = RED;
                rotateLeft(grandparent);
            }
        }
    }
    
    root->color = BLACK;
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
    ResearcherNode *z = findResearcher(fullName);
    if (!z)
        return false;
    
    ResearcherNode *y = z;
    ResearcherNode *x = nullptr;
    ResearcherNode *xParent = nullptr;
    Color yOriginalColor = y->color;
    
    // Case 1: No left child - replace with right child
    if (z->left == nullptr)
    {
        x = z->right;
        xParent = z->parent;
        transplant(z, z->right);
    }
    // Case 2: No right child - replace with left child
    else if (z->right == nullptr)
    {
        x = z->left;
        xParent = z->parent;
        transplant(z, z->left);
    }
    // Case 3: Two children - find in-order successor
    else
    {
        y = minimum(z->right);
        yOriginalColor = y->color;
        x = y->right;
        
        // Case 3a: Successor is direct child of z
        if (y->parent == z)
        {
            xParent = y;
        }
        // Case 3b: Successor is not direct child of z
        else
        {
            xParent = y->parent;
            transplant(y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }
        
        transplant(z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }
    
    delete z;
    
    // Fix Red-Black properties if black node was removed
    if (yOriginalColor == BLACK && x != nullptr)
        deleteFixup(x, xParent);
    
    return true;
}

void RedBlackTree::transplant(ResearcherNode *u, ResearcherNode *v)
{
    // Replace subtree rooted at u with subtree rooted at v
    if (u->parent == nullptr)
        root = v;
    else if (u == u->parent->left)
        u->parent->left = v;
    else
        u->parent->right = v;
    
    if (v != nullptr)
        v->parent = u->parent;
}

void RedBlackTree::deleteFixup(ResearcherNode *node, ResearcherNode *parent)
{
    // TODO: Standard Red-Black deletion fixup.
    while (node != root && (node == nullptr || node->color == BLACK))
    {
        if (node == parent->left)
        {
            ResearcherNode *uncle = parent->right;
            
            // Case 1: Uncle is RED
            if (uncle->color == RED)
            {
                uncle->color = BLACK;
                parent->color = RED;
                rotateLeft(parent);
                uncle = parent->right;
            }
            
            // Case 2: Uncle's both children are BLACK
            if ((uncle->left == nullptr || uncle->left->color == BLACK) &&
                (uncle->right == nullptr || uncle->right->color == BLACK))
            {
                uncle->color = RED;
                node = parent;
                parent = node->parent;
            }
            else
            {
                // Case 3: Uncle's right child is BLACK
                if (uncle->right == nullptr || uncle->right->color == BLACK)
                {
                    if (uncle->left != nullptr)
                    {
                        uncle->left->color = BLACK;
                    }
                    uncle->color = RED;
                    rotateRight(uncle);
                    uncle = parent->right;
                }
                
                // Case 4: Uncle's right child is RED
                uncle->color = parent->color;
                parent->color = BLACK;
                if (uncle->right != nullptr)
                {
                    uncle->right->color = BLACK;
                }
                rotateLeft(parent);
                node = root;
            }
        }
        else
        {
            ResearcherNode *uncle = parent->left;
            
            // Case 1 (mirror): Uncle is RED
            if (uncle->color == RED)
            {
                uncle->color = BLACK;
                parent->color = RED;
                rotateRight(parent);
                uncle = parent->left;
            }
            
            // Case 2 (mirror): Uncle's both children are BLACK
            if ((uncle->right == nullptr || uncle->right->color == BLACK) &&
                (uncle->left == nullptr || uncle->left->color == BLACK))
            {
                uncle->color = RED;
                node = parent;
                parent = node->parent;
            }
            else
            {
                // Case 3 (mirror): Uncle's left child is BLACK
                if (uncle->left == nullptr || uncle->left->color == BLACK)
                {
                    if (uncle->right != nullptr)
                    {
                        uncle->right->color = BLACK;
                    }
                    uncle->color = RED;
                    rotateLeft(uncle);
                    uncle = parent->left;
                }
                
                // Case 4 (mirror): Uncle's left child is RED
                uncle->color = parent->color;
                parent->color = BLACK;
                if (uncle->left != nullptr)
                {
                    uncle->left->color = BLACK;
                }
                rotateRight(parent);
                node = root;
            }
        }
    }
}



ResearcherNode *RedBlackTree::minimum(ResearcherNode *node) const
{
    // TODO: Return leftmost node in subtree.
    while(node->left != nullptr)
    {
        node = node->left;
    }
    return node;
}

void RedBlackTree::rotateLeft(ResearcherNode *x)
{
    // TODO: Standard left rotation.
    ResearcherNode *y = x->right;
    x->right = y->left;
    if (y->left != nullptr) {
        y->left->parent = x;
    }
    y->parent = x->parent;
    if (x->parent == nullptr) {
        root = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }
    y->left = x;
    x->parent = y;
}

void RedBlackTree::rotateRight(ResearcherNode *y)
{
    // TODO: Standard right rotation.
    ResearcherNode* x = y->left;
    y->left = x->right;
    if (x->right != nullptr) {
        x->right->parent = y;
    }
    x->parent = y->parent;
    if (y->parent == nullptr) {
        root = x;
    } else if (y == y->parent->left) {
        y->parent->left = x;
    } else {
        y->parent->right = x;
    }
    x->right = y;
    y->parent = x;
}

int RedBlackTree::getResearcherCount() const
{
    return getResearcherCount(root);
}

int RedBlackTree::getResearcherCount(ResearcherNode *node) const
{
    // TODO: return size of subtree.
    int count = 0;
    if (node != nullptr)
    {
        count = 1 + getResearcherCount(node->left) + getResearcherCount(node->right);
    }
    return count;
}

int RedBlackTree::getTotalLoad() const
{
    return getTotalLoad(root);
}

int RedBlackTree::getTotalLoad(ResearcherNode *node) const
{
    // TODO: sum of data.numAssigned in subtree.
    int total = 0;
    if (node != nullptr)
    {
        total = node->data.numAssigned + getTotalLoad(node->left) + getTotalLoad(node->right);
    }
    return total;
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
    if (node != nullptr)
    {
        std::cout << node->data.fullName
                  << " " << node->data.capacity
                  << " " << node->data.numAssigned << std::endl;
        traversePreOrderForStats(node->left);
        traversePreOrderForStats(node->right);
    }
}
