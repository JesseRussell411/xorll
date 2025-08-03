#include<functional>
#include<iostream>
#include<vector>

using namespace std;

template<typename T> class xorll_node;
template<typename T> class xorll;

template<typename T>
class xorll_node {
    friend class xorll<T>;
private:
    T value;
    size_t k;
public:
    xorll_node(size_t k, T value){
        this->k = k;
        this->value = value;
    }

    T getValue() {
        return this->value;
    }

    size_t getK() {
        return this->value;
    }
    
    size_t getPrev(size_t next) {
        return this->k ^ next;
    }
    size_t getNext(size_t prev) {
        return this->k ^ prev;
    }
};

template<typename T>
class xorll {
private:
    xorll_node<T> *head = 0;
    xorll_node<T> *tail = 0;
    size_t size = 0;
    size_t refcount = 1;
public:
    xorll() {
    }
    xorll(const xorll<T> &self):xorll(){
        refcount = self.refcount + 1;
        cout << "copy refcount: " << refcount << '\n';
    }
    ~xorll() {
        if (--refcount == 0) {
            cout << "kill refcount: 0 -- freeing memory\n";
            freeMemory();
        }
        cout << "kill refcount: " << refcount << '\n';
    }


    void push(T value) {
        if (tail) {
            xorll_node<T> *next = new xorll_node<T>((size_t)tail, value);
            tail->k ^= (size_t)next;
            tail = next;
        } else {
            auto node = new xorll_node<T>(0, value);
            head = node;
            tail = node;
        }
        size++;
    }

    void pop() {
        if (tail) {
            auto prev = tail->k;
            if (prev) prev->k ^= (size_t)tail;
            delete tail;
            tail = prev;
        }
        size--;
    }
    

    void forEachNode(function<void(xorll_node<T>*, size_t)> action) {
        xorll_node<T> *current = head;
        xorll_node<T> *prev = 0;
        size_t i = 0;
        while (current) {
            size_t k = current->k; // in case action deletes current, like in freeMemory
            action(current, i++);

            xorll_node<T> *next = (xorll_node<T>*)(k ^ (size_t)prev);
            prev = current;
            current = next;
        }
    }

    void forEach(function<void(T, size_t)> action) {
        this->forEachNode([action](auto node, auto i){action(node->value, i);});
    }

    void forEach(function<void(T)> action) {
        this->forEach([action](auto value, auto _i){action(value);});
    }

    void peekHead(function<void(T)> action) {
        if (head) {
            action(head->value);
        }
    }
    void peekTail(function<void(T)> action) {
        if (tail) {
            action(tail->value);
        }
    }


private:
    void freeMemory() {
        forEachNode([](auto node, auto _i) {
                delete node;
            }
        );
    }
};


xorll<int> getxorll(){
    xorll<int> k;
    k.push(1);
    return k;
}


int main() {
    auto k = getxorll();
    vector<xorll<int>> vk;
    vk.push_back(k);
    k.push(2);
    k.push(3);
    k.forEach([](auto value){cout << value << '\n';});

    xorll<xorll<int>> kk;
    kk.push(k);



    for (int i = 4; i <= 10; i++) {
        kk.peekHead([=](auto head) {head.push(i);});
    }

    int total = 0;
    vk[0].forEach([&](auto value) {total += value; });
    cout << "total: " << total << '\n';


    

    
    return 0;
}

