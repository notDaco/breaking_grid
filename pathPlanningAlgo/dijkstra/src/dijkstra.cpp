#include "dijkstra.hpp"

void dijkstra::computePath() {

    Points start_point = occupancy_map->getInitPose();
    Points final_point = occupancy_map->getFinalPose();

    std::uint32_t tent_idx;
    std::uint32_t def_idx;

    std::vector<TrackPath<float>> nodes_score_def;
    std::vector<TrackPath<float>> nodes_score_tent;

    TrackPath<float> lower_path{};
    lower_path.node_info.pose = start_point;

    nodes_score_tent.push_back(lower_path);

    do {

        std::uint32_t idx_to_erase = findArrayIdx(lower_path, &nodes_score_tent);
        nodes_score_tent.erase(nodes_score_tent.begin() + idx_to_erase);

        nodes_score_def.push_back(lower_path);

        lower_path = {};
        lower_path.node_info.score = std::numeric_limits<float>::infinity();

        for(int i = 0; i < nodes_score_def.size(); i++){

            def_idx = findArrayIdx(nodes_score_def[i].node_info.pose, &graph_mat.nodes_vec);

            for(int j = 0; j < graph_mat.nodes_vec.size(); j++){

                if (def_idx != j && isfinite(graph_mat.weights_mat[def_idx][j]) && !checkPresence(graph_mat.nodes_vec[j], &nodes_score_def)){

                    if(checkPresence(graph_mat.nodes_vec[j], &nodes_score_tent)){

                        tent_idx = findArrayIdx(graph_mat.nodes_vec[j], &nodes_score_tent);

                        if(nodes_score_def[i].node_info.score + graph_mat.weights_mat[def_idx][j] < nodes_score_tent[tent_idx].node_info.score){
                            nodes_score_tent[tent_idx].node_info.score = nodes_score_def[i].node_info.score + graph_mat.weights_mat[def_idx][j];
                            nodes_score_tent[tent_idx].node_parent = graph_mat.nodes_vec[def_idx];
                        }


                        if(nodes_score_tent[tent_idx].node_info.score < lower_path.node_info.score){
                            lower_path = nodes_score_tent[tent_idx];
                        }

                    } else {

                        TrackPath<float> tmp;
                        tmp.node_info.pose = graph_mat.nodes_vec[j];
                        tmp.node_info.score = nodes_score_def[i].node_info.score + graph_mat.weights_mat[def_idx][j];
                        tmp.node_parent = graph_mat.nodes_vec[def_idx];

                        nodes_score_tent.push_back(tmp);

                        if(tmp.node_info.score < lower_path.node_info.score){
                            lower_path = tmp;
                        }

                    }

                }

            }

        }

    } while (!checkPresence(final_point, &nodes_score_def) && nodes_score_tent.size() > 0);


    if (checkPresence(final_point, &nodes_score_def)){

        std::uint32_t act_idx;
        Points act_point = final_point;
        std::uint8_t first_iter = 1;

        do {

            path.nodes.push_back(act_point);
            act_idx = findArrayIdx(act_point, &nodes_score_def);

            if(first_iter){
                path.cost = nodes_score_def[act_idx].node_info.score;
                first_iter = 0;
            }

            act_point = nodes_score_def[act_idx].node_parent;
        
        } while (nodes_score_def[act_idx].node_parent != start_point);

        std::reverse(path.nodes.begin(), path.nodes.end());
        path.length = path.nodes.size();

    } else {

        std::cerr << "\nThere is no path that could lead to final position.\n";
        std::cerr << "Try with an another map\n";

        return;

    }

}