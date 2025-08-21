#pragma once
#include<iostream>
#include <string>
using namespace std;

struct song 
{
    string name;
    float length;
    int count;
    song* next;
    song* prev;
    song* left;
    song* right;
};

struct Node
{
    song* data;
    Node* next;
    Node* prev;
};