#include "pathPlanningAlgo.hpp"

class bfs : public pathPlanningAlgo {

    public:

        bfs(gridMap& grid_map, std::uint8_t new_map) : pathPlanningAlgo(grid_map, new_map){};
        void computePath() override;
    
};


template <typename T>
PointScore<T> backpropagation(PointScore<T> act_point_score, std::vector<PointScore<T>>* visited){

    PointScore<T> tmp;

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

    return PointScore<T>{};
    
}