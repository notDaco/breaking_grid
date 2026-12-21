#include "gridMap.hpp"

Neighbour neighIdentification(Points act_pose, std::vector<std::vector<std::uint8_t>>* map) {

    Neighbour handle{};
    handle.ref_pose = act_pose;

    std::uint16_t size_y = map->size();
    std::uint16_t size_x = (*map)[0].size();

    if (act_pose.x < 0 || act_pose.x >= size_x || act_pose.y < 0 || act_pose.y >= size_y){
        std::cerr << "Invalid enter position for neighbour identification: out of bound\n";
        // DA GESTIRE UN'USCITA DA QUI
    }

    if (act_pose.x == (size_x - 1)){

        handle.right_free = (std::uint8_t)0;
    
    } else {
        
        if ((*map)[act_pose.y][act_pose.x + 1] == 1){
            handle.right_free = (std::uint8_t)1;
        } else {
            handle.right_free = (std::uint8_t)0;
        }

    }
    
    if (act_pose.x == 0){

        handle.left_free = (std::uint8_t)0;
    
    } else {
        
        if ((*map)[act_pose.y][act_pose.x - 1] == 1){
            handle.left_free = (std::uint8_t)1;
        } else {
            handle.left_free = (std::uint8_t)0;
        }

    }

    if (act_pose.y == (size_y - 1)){

        handle.up_free = (std::uint8_t)0;
    
    } else {
        
        if ((*map)[act_pose.y + 1][act_pose.x] == 1){
            handle.up_free = (std::uint8_t)1;
        } else {
            handle.up_free = (std::uint8_t)0;
        }

    }

    if (act_pose.y == 0){

        handle.down_free = (std::uint8_t)0;
    
    } else {
        
        if ((*map)[act_pose.y - 1][act_pose.x] == 1){
            handle.down_free = (std::uint8_t)1;
        } else {
            handle.down_free = (std::uint8_t)0;
        }

    }

    return handle;
    
}