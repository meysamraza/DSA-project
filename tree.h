#pragma once
#include"song.h"
class Tree
{
protected:
    song* root;

public:
    Tree();
    virtual void insert(song* s) = 0;
    virtual bool deleteNode(string name) = 0;
    virtual song* search(string name) = 0;
    virtual void inorder() = 0;
    virtual void preorder() = 0;
    virtual void postorder() = 0;
    virtual bool isEmpty() = 0;
    virtual ~Tree();
};

Tree::Tree()
{
    root = nullptr;
}

Tree::~Tree() {}