#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <stack>
#include <utility>
#include <cmath>
#include <climits>
#include <cstring>
#include <numeric>
#include <complex>
#include <cassert>
#include <functional>
#include <bitset>
#include <immintrin.h> // AVX2
//头尾标记法，使用偏移量
class MemoryPool{
private:
    void* memory;
    int size;
    bool isUsed(void* block){
        return ((int*)block)[0] & 0xC0000000;
    }
    int mem_size(void* block){
        return ((int*)block)[0] & 0x3FFFFFFF;
    }
    void setUsed(void* block){
        ((int*)block)[0] |= 0xC0000000;
        ((int*)(block+mem_size(block)+4))[0] |= 0xC0000000;
    }
    void setUnused(void* block){
        ((int*)block)[0] &= 0x3FFFFFFF;
        ((int*)(block+mem_size(block)+4))[0] &= 0x3FFFFFFF;
    }
    void split(void* block, int size){
        int right_size=mem_size(block)-size-8;
        ((int*)(block))[0]=size;
        ((int*)(block+size+4))[0]=-size;
        ((int*)(block+size+8))[0]=right_size;
        ((int*)(block+size+8+right_size))[0]=-right_size;
    }
    void merge(void* block,bool pushUpFlag=false,bool pushDownFlag=false){
        void* up=block-8-mem_size(block-4);
        void* down=block+mem_size(block)+8;
        if(pushUpFlag&&!isUsed(up)){
            int new_size=mem_size(up)+mem_size(block)+8;
            ((int*)up)[0]=new_size;
            ((int*)(up+new_size+4))[0]=-new_size;
            merge(up,true);
        }
        if(pushDownFlag&&!isUsed(down)){
            int new_size=mem_size(down)+mem_size(down-4)+8;
            block=down-mem_size(down-4)-8;
            ((int*)block)[0]=new_size;
            ((int*)(block+new_size+4))[0]=-new_size;
            merge(block,false,true);
        }
    }
public:
    MemoryPool(int size): size(size){
        memory = malloc(size);
        if (memory==nullptr){
            throw std::bad_alloc();
        }
        memset(memory, 0, size);
        ((int*)memory)[0]=size-8;
        ((int*)(memory+size-4))[0]=0;
    }
    ~MemoryPool(){
        free(memory);
    }
    void* allocate(int size){
        if(size > this->size||size<=0){
            throw std::bad_alloc();
        }
        if(size<8)size=8;
        void* block=memory;
        while(true){
            if(block>memory+this->size){
                throw std::bad_alloc();
            }
            if(isUsed(block)){
                block=block+mem_size(block)+8;
                continue;
            }
            if(mem_size(block)>size){
                block=block+mem_size(block)+8;
                continue;
            }
            else if(mem_size(block)==size){
                setUsed(block);
                return block+4;
            }
            else{
                if(mem_size(block)>size+16)
                    split(block, size);
                setUsed(block);
                return block+4;
            }
        }
    }
    void free(void* fMemory){
        if(fMemory==nullptr||fMemory< memory||fMemory>memory+this->size){
            return;
        }
        setUnused(fMemory-4);
        merge(fMemory-4,true,true);
    }
};

int main(){
    MemoryPool pool(1024*1024);
    void* p1 = pool.allocate(10);
    void* p2 = pool.allocate(20);
    void* p3 = pool.allocate(30);
    pool.free(p2);
    void* p4 = pool.allocate(25);
    pool.free(p1);
    void* p5 = pool.allocate(15);
    pool.free(p3);
    //Test
    
}