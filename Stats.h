// File: Stats.h   Purpose: Templates (Gaddis 16.2-16.4) with an STL vector (16.5)
//Templates stay in the .h file so the compiler can build each type it needs
#ifndef STATS_H
#define STATS_H

#include <vector>
#include <algorithm>
using namespace std;

//Project 1 selection sort, now works for any type that has <
template <class T>
void selSort(T arr[],int n){
    for(int start=0;start<n-1;start++){
        int minIdx=start;
        for(int i=start+1;i<n;i++)
            if(arr[i]<arr[minIdx]) minIdx=i;
        T temp=arr[start];
        arr[start]=arr[minIdx];
        arr[minIdx]=temp;
    }
}

template <class T>
class Stats{
    private:
        vector<T> data;
    public:
        void add(T v){data.push_back(v);}
        int size() const{return static_cast<int>(data.size());}
        T low() const;
        T high() const;
        float mean() const;
        float median() const;
};

template <class T>
T Stats<T>::low() const{
    if(data.empty()) return T();
    return *min_element(data.begin(),data.end());   //STL algorithm
}

template <class T>
T Stats<T>::high() const{
    if(data.empty()) return T();
    return *max_element(data.begin(),data.end());
}

template <class T>
float Stats<T>::mean() const{
    if(data.empty()) return 0;
    T sum=T();
    for(int i=0;i<size();i++) sum+=data[i];
    return static_cast<float>(sum)/size();
}

//Median from a sorted copy, the original order is kept
template <class T>
float Stats<T>::median() const{
    int n=size();
    if(n==0) return 0;
    T *tmp=new T[n];
    for(int i=0;i<n;i++) tmp[i]=data[i];
    selSort(tmp,n);
    float med;
    if(n%2==1) med=static_cast<float>(tmp[n/2]);
    else med=(tmp[n/2-1]+tmp[n/2])/2.0f;
    delete []tmp;
    return med;
}

#endif /* STATS_H */