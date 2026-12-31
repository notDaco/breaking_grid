#include "bfs.hpp"

void bfs::computePath() {

    std::vector<Points> to_do;
    std::vector<Points> to_do_next;
    std::vector<PointScore<std::uint16_t>> visited;
    std::vector<Points> visited_pose;

    Points start_pose = occupancy_map->getInitPose();
    Points final_pose = occupancy_map->getFinalPose();
    PointScore<std::uint16_t> final_point_score;
    std::vector<std::vector<std::uint8_t>> map = occupancy_map->getMap();

    std::uint8_t found_path = 0;
    std::uint16_t act_score = 0;

    to_do.push_back(start_pose);

    while (to_do.size() > 0 && !found_path){

        for(int i = 0; i < to_do.size(); i++){

            PointScore<std::uint16_t> visit_tmp;
            visit_tmp.pose = to_do[i];
            visit_tmp.score = act_score; 
            visited.push_back(visit_tmp);
            visited_pose.push_back(to_do[i]);

            if(to_do[i].x == final_pose.x && to_do[i].y == final_pose.y){
                final_point_score.pose = final_pose;
                final_point_score.score = act_score;
                found_path = (std::uint8_t)1;
                break;
            }

            Neighbour act_neigh = neighIdentification(to_do[i], &map);


            if(act_neigh.up_free){
                Points tmp;
                tmp.x = act_neigh.ref_pose.x;
                tmp.y = act_neigh.ref_pose.y + 1;

                if(!checkPresence(tmp, &to_do_next) && !checkPresence(tmp, &visited_pose)){
                    to_do_next.push_back(tmp);
                }
 
            }

            if(act_neigh.right_free){
                Points tmp;
                tmp.x = act_neigh.ref_pose.x + 1;
                tmp.y = act_neigh.ref_pose.y;
                
                if(!checkPresence(tmp, &to_do_next) && !checkPresence(tmp, &visited_pose)){
                    to_do_next.push_back(tmp);
                }

            }

            if(act_neigh.down_free){
                Points tmp;
                tmp.x = act_neigh.ref_pose.x;
                tmp.y = act_neigh.ref_pose.y - 1;
                
                if(!checkPresence(tmp, &to_do_next) && !checkPresence(tmp, &visited_pose)){
                    to_do_next.push_back(tmp);
                }

            }

            if(act_neigh.left_free){
                Points tmp;
                tmp.x = act_neigh.ref_pose.x - 1;
                tmp.y = act_neigh.ref_pose.y;
                
                if(!checkPresence(tmp, &to_do_next) && !checkPresence(tmp, &visited_pose)){
                    to_do_next.push_back(tmp);
                }

            }

        }

        if(!found_path){

            to_do.clear();
            to_do = to_do_next;
            to_do_next.clear();

            act_score++;

        }

    }


    if(to_do.size() == 0){

        std::cerr << "\nThere is no path that could lead to final position.\n";
        std::cerr << "Try with an another map\n";

        return;

    }

    PointScore<std::uint16_t> path_update;
    PointScore<std::uint16_t> act_point_score;

    act_point_score.pose = final_pose;
    act_point_score.score = final_point_score.score;

    while (act_point_score.pose != start_pose){

        path_update = backpropagation(act_point_score, &visited);

        if (path_update == PointScore<std::uint16_t>{} && act_point_score.score > 1){
            std::cerr << "Problem in recostructing the path during backpropagation.\nThere is an error in the algorithm!\n";
            return;
        } else {

            std::uint32_t from_idx = findArrayIdx(path_update.pose, &graph_mat.nodes_vec);
            std::uint32_t to_idx = findArrayIdx(act_point_score.pose, &graph_mat.nodes_vec);

            path.cost += graph_mat.weights_mat[from_idx][to_idx];

            path.nodes.push_back(act_point_score.pose);
            act_point_score = path_update;
        }

    }
    
    std::reverse(path.nodes.begin(), path.nodes.end());
    path.length = path.nodes.size();

}


/*  se act_pose.x - 1 = pose_in_visited.x && act.pose.y     = pose_in_visited.y && act_score - 1 = score_in_visited
        se act_pose.x + 1 = pose_in_visited.x && act.pose.y     = pose_in_visited.y && act_score - 1 = score_in_visited
        se act_pose.x     = pose_in_visited.x && act.pose.y + 1 = pose_in_visited.y && act_score - 1 = score_in_visited
        se act_pose.x     = pose_in_visited.x && act.pose.y - 1 = pose_in_visited.y && act_score - 1 = score_in_visited

        Praticamente ho bisogno di una funzione che prenda in input act_point_score e l'array (di PointScore) 
        visited; dovrà restituire un std::uint8_t che dice se quel act_point_score è presente nell'array o meno. In caso
        positivo, quel act_point_score dovrà essere aggiunto a un array "path" (di PointScore). 
        Dovrà essere chiamata 4 volte cambiando ciascuna volta la posa di act_pose (come nell'esempio sopra) e tra una chiamata 
        e l'altra ci deve essere una sorta di break tale che se viene trovato la prima volta, le altre 3 non dovranno essere
        eseguite.
    */ 