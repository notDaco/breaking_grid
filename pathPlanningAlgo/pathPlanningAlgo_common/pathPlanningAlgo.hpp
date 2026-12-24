#include "breaking_grid_common.hpp"
#include "gridMap.hpp"

struct AdjMatrix {
    std::vector<Points> nodes_vec;
    std::vector<std::vector<float>> weights_mat;
};


class pathPlanningAlgo {

    protected:

        inline static gridMap* occupancy_map = nullptr;
        std::vector<Points> path{};
        AdjMatrix graph_mat{};

        void createAdjMatrix();

    public:

        pathPlanningAlgo(gridMap& grid_map);
        virtual void computePath() = 0;
        void printPath() const;

};