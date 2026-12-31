#ifndef PATHPLANNINGALGO_HPP
#define PATHPLANNINGALGO_HPP

#include "breaking_grid_common.hpp"
#include "gridMap.hpp"

struct AdjMatrix {
    std::vector<Points> nodes_vec;
    std::vector<std::vector<float>> weights_mat;
};

struct Path {
    std::vector<Points> nodes;
    std::uint16_t length;
    float cost;
};

template <typename T>
struct TrackPath {
    PointScore<T> node_info;
    Points node_parent;

    bool operator==(const TrackPath& other) const {
        if(node_parent == other.node_parent && node_info == other.node_info){
            return true;
        }
        return false;
    }

    bool operator!=(const TrackPath& other) const {
        if(!(*this == other)){
            return true;
        }
        return false;
    }

    bool operator==(const Points& other) const {
        if(node_info.pose == other){
            return true;
        }
        return false;
    }

    bool operator!=(const Points& other) const {
        if(!(node_info.pose == other)){
            return true;
        }
        return false;
    }
};



class pathPlanningAlgo {

    protected:

        inline static gridMap* occupancy_map = nullptr;
        Path path{};
        inline static AdjMatrix graph_mat{};

        void createAdjMatrix();

    public:

        pathPlanningAlgo(gridMap& grid_map, std::uint8_t new_map);
        virtual void computePath() = 0;
        void printPath() const;

};

#endif