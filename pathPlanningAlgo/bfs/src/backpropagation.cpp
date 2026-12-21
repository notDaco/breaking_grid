#include "breaking_grid_common.hpp"

PointScore backpropagation(PointScore act_point_score, std::vector<PointScore>* visited){

    PointScore tmp;

    tmp.score = act_point_score.score - 1;
    
    tmp.pose.x = act_point_score.pose.x - 1;
    tmp.pose.y = act_point_score.pose.y;
    
    if(checkPresence(tmp, visited)){
        return tmp;
    } 

    tmp.pose.x = act_point_score.pose.x + 1;
    tmp.pose.y = act_point_score.pose.y;

    if(checkPresence(tmp, visited)){
        return tmp;
    } 

    tmp.pose.x = act_point_score.pose.x;
    tmp.pose.y = act_point_score.pose.y - 1;

    if(checkPresence(tmp, visited)){
        return tmp;
    }

    tmp.pose.x = act_point_score.pose.x;
    tmp.pose.y = act_point_score.pose.y + 1;

    if(checkPresence(tmp, visited)){
        return tmp;
    }

    return PointScore{};
    
    /*
    
        PointScore tmp;
        
        for(int i = 0; i < 4; i++){
        
            tmp.pose.x = act_point_score.pose.x + (i - 1)
        
        
        }
    
    */

}