#pragma once
#include"tree.h"

class BST : public Tree
{
    void inorderTraversal(song* p);
    void preorderTraversal(song* p);
    void postorderTraversal(song* p);

public:
    void insert(song* s) override;
    bool deleteNode(string name) override;
    song* search(string name) override;
    void inorder() override;
    void preorder() override;
    void postorder() override;
    bool isEmpty() override;
};

bool BST::isEmpty()
{
    return root == nullptr;
}

void BST::insert(song* s)
{
    s->left = nullptr;
    s->right = nullptr;

    if (root == nullptr)
    {
        root = s;
        return;
    }

    song* current = root;

    while (true)
    {
        if (s->name < current->name)
        {
            if (current->left == nullptr)
            {
                current->left = s;
                return;
            }
            else
            {
                current = current->left;
            }
        }
        else
        {
            if (current->right == nullptr)
            {
                current->right = s;
                return;
            }
            else
            {
                current = current->right;
            }
        }
    }
}

song* BST::search(string name)
{
    song* current = root;

    while (current != nullptr)
    {
        if (name == current->name)
        {
            return current;
        }
        else if (name < current->name)
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
    }

    return nullptr;
}

bool BST::deleteNode(string name)
{
    song* parent = nullptr;
    song* current = root;

    while (current != nullptr && current->name != name)
    {
        parent = current;

        if (name < current->name)
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
    }

    if (current == nullptr)
    {
        return false;
    }

    if (current->left != nullptr && current->right != nullptr)
    {
        song* successorParent = current;
        song* successor = current->right;

        while (successor->left != nullptr)
        {
            successorParent = successor;
            successor = successor->left;
        }

        current->name = successor->name;
        current->length = successor->length;
        current->count = successor->count;

        current = successor;
        parent = successorParent;
        name = successor->name;
    }

    song* child = (current->left != nullptr) ? current->left : current->right;

    if (parent == nullptr)
    {
        root = child;
    }
    else if (parent->left == current)
    {
        parent->left = child;
    }
    else
    {
        parent->right = child;
    }

    delete current;
    return true;
}

void BST::inorderTraversal(song* p)
{
    if (p != nullptr)
    {
        inorderTraversal(p->left);
        cout << p->name << " | Length: " << p->length << " | Count: " << p->count << endl;
        inorderTraversal(p->right);
    }
}

void BST::inorder()
{
    if (isEmpty())
    {
        cout << "BST is empty.\n";
    }
    else
    {
        inorderTraversal(root);
    }
}

void BST::preorderTraversal(song* p)
{
    if (p != nullptr)
    {
        cout << p->name << " | Length: " << p->length << " | Count: " << p->count << endl;
        preorderTraversal(p->left);
        preorderTraversal(p->right);
    }
}

void BST::preorder()
{
    if (isEmpty())
    {
        cout << "BST is empty.\n";
    }
    else
    {
        preorderTraversal(root);
    }
}

void BST::postorderTraversal(song* p)
{
    if (p != nullptr)
    {
        postorderTraversal(p->left);
        postorderTraversal(p->right);
        cout << p->name << " | Length: " << p->length << " | Count: " << p->count << endl;
    }
}

void BST::postorder()
{
    if (isEmpty())
    {
        cout << "BST is empty.\n";
    }
    else
    {
        postorderTraversal(root);
    }
}