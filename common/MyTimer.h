//
// Created by yding on 2022/2/8.
//
#include <chrono>
#include <cstdio>
#include <string>

#ifndef TIGER_MYTIMER_H
#define TIGER_MYTIMER_H



struct MyTimer{

    std::chrono::high_resolution_clock::time_point start, end;
    std::chrono::duration<float> duration;
    std::string runContent;

    MyTimer(){
        start = std::chrono::high_resolution_clock::now();
    }

    MyTimer(std::string content){
        runContent = content;
        start = std::chrono::high_resolution_clock::now();
    }

    ~MyTimer(){
        end = std::chrono::high_resolution_clock::now();
        duration = end - start;
        printf("[%s] Time used: %f s\n", runContent.c_str(), duration.count());
    }
};

#endif //TIGER_MYTIMER_H
