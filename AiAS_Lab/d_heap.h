#ifndef D_HEAP_H
#define D_HEAP_H

#include <vector>

class DHeap {
private:
    int d;
    int size;
    std::vector<int> name;
    std::vector<int> key;
    std::vector<int> index;

    int first_child(int i) const;
    int last_child(int i) const;
    int father(int i) const;
    int minchild(int i);


public: 
    DHeap(int n, int d_param);

    void ascent(int  i);
    void diving(int i);
    void create_a_queue();
    void get_minimum(int& name1, int& key1);

    void setKey(int vertex, int value);
    int getkey(int vertex) const;
    bool isEmpty() const;
    int getSize() const;
    int getIndex(int vertex)const;
};



#endif
