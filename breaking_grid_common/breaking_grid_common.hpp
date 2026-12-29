#ifndef PATH_PLANNING_COMMON_HPP
#define PATH_PLANNING_COMMON_HPP

#include <cstdint>
#include <iostream>
#include <random>
#include <limits>

constexpr std::uint8_t C_SAFETY_PARAM = 5;

struct Points {
    std::uint16_t x;
    std::uint16_t y;

    bool operator==(const Points& other) const {
        if(x == other.x && y == other.y){
            return true;
        }
        return false;
    };

    bool operator!=(const Points& other) const {
        if(!(*this == other)){
            return true;
        }
        return false;
    };

};

struct Neighbour {
    Points ref_pose;
    std::uint8_t up_free;
    std::uint8_t right_free;
    std::uint8_t down_free;
    std::uint8_t left_free;
};

template <typename T>
struct PointScore {
    Points pose;
    T score;

    bool operator==(const PointScore& other) const {
        if(pose == other.pose && score == other.score){
            return true;
        }
        return false;
    };

    bool operator!=(const PointScore& other) const {
        if(!(*this == other)){
            return true;
        }
        return false;
    };

    bool operator==(const Points& other) const {
        if(pose == other){
            return true;
        }
        return false;
    };

    bool operator!=(const Points& other) const {
        if(!((*this).pose == other)){
            return true;
        }
        return false;
    };

};

template <typename T>
PointScore<T> backpropagation(PointScore<T> act_point_score, std::vector<PointScore<T>>* visited);


template <typename T, typename U>
std::uint8_t checkPresence(const T to_find, const std::vector<U>* array){
    
    for(int i = 0; i < array->size(); i++){
        if((*array)[i] == to_find){
            return (std::uint8_t)1;
        }
    }
    return (std::uint8_t)0;

}


template <typename T, typename U>
std::uint32_t findArrayIdx(const T to_find, const std::vector<U>* array){
    
    for(int i = 0; i < array->size(); i++){
        if((*array)[i] == to_find){
            return (std::uint32_t)i;
        }
    }
    return (std::uint32_t)0;

}


#endif