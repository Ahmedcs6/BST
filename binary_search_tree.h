#pragma once
#include <iostream>
#include <algorithm>
#include <queue>
#include <stack>
template<typename T>
class Node
{
    public:
    T data;
    Node<T>* left;
    Node<T>* right;
    Node(T data) : data(data), left(nullptr), right(nullptr) {}
};
template<typename T>
class BST
{
    private:
    Node<T> *_root;
    int _size;
    Node<T>* removeSuccessor(Node<T>* node)
    {
        Node<T>* successorParent = node;
        Node<T>* successor = node->right;
        while(successor->left)
        {
            successorParent = successor;
            successor = successor->left;
        }
        if(successorParent == node)
        {
            if(successor->right)successorParent->right = successor->right;
            else successorParent->right = nullptr;
        }
        else
        {
            if(successor->right)successorParent->left = successor->right;
            else successorParent->left = nullptr;
        }
        return successor;
    }
    public:
    BST() : _root(nullptr), _size(0){}
    BST(Node<T>* root) : _root(root), _size(0){}
    void add(T item)
    {
        if (!_root)
        {
            _root = new Node<T>(item);
            _size = 1;
            return;
        }
        Node<T>* current = _root;
        Node<T>* parent = nullptr;
        while (current)
        {
            parent = current;
            if (item <= current->data)
                current = current->left;
            else
                current = current->right;
        }
        if (item <= parent->data)
            parent->left = new Node<T>(item);
        else
            parent->right = new Node<T>(item);
        _size++;
    }
    T getMin()
    {
        if(this->empty())
        {
            std::cout << "tree is empty" << std::endl;
            return T();
        }
        Node<T>* ptr = _root;
        while(ptr->left)
        {
            ptr = ptr->left;
        }
        return ptr->data;
    }
    T getMax()
    {
        if(this->empty())
        {
            std::cout << "tree is empty" << std::endl;
            return T();
        }
        Node<T>* ptr = _root;
        while(ptr->right)
        {
            ptr = ptr->right;
        }
        return ptr->data;
    }
    bool empty()
    {
        return !_root;
    }
    void printLevelOrder()
    {
        if(!_root)return;
        std::queue<Node<T>*> q;
        q.push(_root);
        while(!q.empty())
        {
            Node<T>* current = q.front();
            q.pop();
            std::cout << current->data << ' ';
            if(current->left)q.push(current->left);
            if(current->right)q.push(current->right);
        }
        std::cout << std::endl;
    }
    void printInOrder()
    {
        if(!_root)return;
        std::stack<Node<T>*> s;
        Node<T>* current = _root;
        while(current || !s.empty())
        {
            while(current)
            {
                s.push(current);
                current = current->left;
            }
            current = s.top();
            s.pop();
            std::cout << current->data << ' ';
            current = current->right;
        }
        std::cout << std::endl;
    }
    void printPreOrder()
    {
        if(!_root)return;
        std::stack<Node<T>*> s;
        Node<T>* current = _root;
        while(current || !s.empty())
        {
            while(current)
            {
                std::cout << current->data << ' ';
                s.push(current);
                current = current->left;
            }
            Node<T>* top = s.top();
            s.pop();
            current = top->right;
        }
        std::cout << std::endl;
    }
    void printPostOrder()
    {
        if(!_root)return;
        std::stack<Node<T>*> s;
        Node<T>* current = _root;
        Node<T>* prev = nullptr;
        while(current || !s.empty())
        {
            while(current)
            {
                s.push(current);
                current = current->left;
            }
            Node<T>* top = s.top();
            if(!top->right || top->right == prev)
            {
                std::cout << top->data << ' ';
                s.pop();
                prev = top;
            }
            else
            {
                current = top->right;
            }
        }
        std::cout << std::endl;
    }
    void clear()
    {
        if(!_root)return;
        std::stack<Node<T>*> stk;
        stk.push(_root);
        while(!stk.empty())
        {
            Node<T>* temp = stk.top();
            if(temp->right || temp->left)
            {
                if(temp->right)
                {
                    stk.push(temp->right);
                    temp->right = nullptr;
                }
                if(temp->left)
                {
                    stk.push(temp->left);
                    temp->left = nullptr;
                }
            }
            else
            {
                delete temp;
                stk.pop();
            }
        }
        _root = nullptr;
        _size = 0;
    }
    static int getHeight(Node<T>* root)
    {
        if(!root)return 0;
        return std::max(getHeight(root->left), getHeight(root->right)) + 1;
    }
    void remove(T element)
    {
        if(empty())
        {
            std::cout << "Tree is empty!" << std::endl;
            return;
        }
        Node<T>* current = _root;
        Node<T>* parent = nullptr;
        while(current && current->data != element)
        {
            parent = current;
            if(current->data < element)current = current->right;
            else current = current->left;
        }
        if(!current)
        {
            std::cout << "Element Not Found !" << std::endl;
            return;
        }

        else if(_root->data == element)
        {
            if(current->right && current->left)
            {
                Node<T>* successor = removeSuccessor(current);
                current->data = successor->data;
                delete successor;
            }
            else
            {
                this->_root = current->right ? current->right : current->left;
                delete current;
            }
        }
        else if(!current->right && !current->left)
        {
            if(parent->right == current)parent->right = nullptr;
            else parent->left = nullptr;
            delete current;
        }
        else if(current->right && !current->left)
        {
            if(parent->right == current)parent->right = current->right;
            else parent->left = current->right;
            delete current;
        }
        else if(!current->right && current->left)
        {
            if(parent->right == current)parent->right = current->left;
            else parent->left = current->left;
            delete current;
        }
        else if(current->right && current->left)
        {
            Node<T>* successor = removeSuccessor(current);
            current->data = successor->data;
            delete successor;
        }
        _size--;
    }
    int getHeight()
    {
        return getHeight(_root);
    }
    ~BST()
    {
        this->clear();
    }
};
