#include <iostream>
#include <vector>
#include <fstream>
#include <string>
std::ofstream outFile("output.txt");


// ----------------------------------------------------------------------------------------------------
// CONVERTING THE MAP TO ADJ LIST
// ----------------------------------------------------------------------------------------------------


// input: # of rows and cols for the map, and the 2D vector to populate
// output: the 2D vector is populated by reference

void getMap(int rows, int cols, std::vector<std::vector<int>> &map) {   
    char ch;
    for(int i = 0; i < rows; i++) {
        std::cin.ignore();
        for(int j = 0; j < cols; j++) {
            std::cin.get(ch);
            if(ch == '0'){
                map[i][j] = 0;
            } else {
                map[i][j] = 1;
            }
        }
    }
}


void addToAdjList(int node, int neighbor, std::vector<std::vector<int>> &adjList){
    adjList[node].push_back(neighbor);
    adjList[neighbor].push_back(node);

}




// input: the map
// output: the adjacency list by reference
void getAdjList(int rows, int cols, std::vector<std::vector<int>> &map, std::vector<std::vector<int>> &adjList){
    // loop through all the rows
        // loop through all the cols (skip every other col -- because it is undirected so if your are neighbor of me, then I am neighbor of you)
    bool startAtFirst = true;
    // rows ------------------------>
    for(int i = 0; i < rows; i++){
        // everyother col
        int startingJ = 0;
        if(!startAtFirst){
            startingJ = 1;
        }
        startAtFirst = !startAtFirst;

        // cols \/
        for(int j = startingJ; j < cols; j+=2){
            
            int current = map[i][j]; // current node

            //NOTE: CORNERS DONT ALWAYS NEED TO BE RAN(EX TOP RIGHT WHEN NUMBER OF COLS IS ODD AND START AT COL 0 BUT DOESNT RLLY MATTER)

            //Edge: if only one row or col
            if(rows == 1){
                // top left
                if(i == 0 && j == 0){
                    // right
                    
                    if(map[i][j+1] == current){
                        addToAdjList(j + i*cols, j + 1 + i*cols, adjList);
                    }
                }
                
                // top row (dont need to check j>0 but make more sense)
                if(i == 0 && (j>0 && j < cols-1)){
                    // left
                    if(map[i][j-1] == current){
                        addToAdjList(j + i*cols, j - 1 + i*cols, adjList);
                    }
                    // right
                    if(map[i][j+1] == current){
                        addToAdjList(j + i*cols, j + 1 + i*cols, adjList);
                    }
                }
            } else if (cols == 1){
                // top left
                if(i == 0 && j == 0){
                    // down
                    if(map[i+1][j] == current){
                        addToAdjList(j + i*cols, j + (i+1)*cols, adjList);
                    }
                }
                // left col
                if((i > 0 && i < rows-1) && j == 0){
                    // down
                    if(map[i+1][j] == current){
                        addToAdjList(j + i*cols, j + (i+1)*cols, adjList);
                    }
                    // up
                    if(map[i-1][j] == current){
                        addToAdjList(j + i*cols, j + (i-1)*cols, adjList);
                    }
                }

            } else {
                // if not on the edge of the map see if up down right left are neighbors
                if(i>0 && i < rows-1 && j>0 && j < cols-1){
                    // up
                    if(map[i-1][j] == current){
                        addToAdjList(j + i*cols, j + (i-1)*cols, adjList);
                    }
                    // down
                    if(map[i+1][j] == current){
                        addToAdjList(j + i*cols, j + (i+1)*cols, adjList);
                    }
                    // left
                    if(map[i][j-1] == current){
                        addToAdjList(j + i*cols, j - 1 + i*cols, adjList);
                    }
                    // right
                    if(map[i][j+1] == current){
                        addToAdjList(j + i*cols, j + 1 + i*cols, adjList);
                    }
                }            
                // top left
                if(i == 0 && j == 0){
                    // down
                    if(map[i+1][j] == current){
                        addToAdjList(j + i*cols, j + (i+1)*cols, adjList);
                    }
                    // right
                    if(map[i][j+1] == current){
                        addToAdjList(j + i*cols, j + 1 + i*cols, adjList);
                    }
                }
                
                // top row (dont need to check j>0 but make more sense)
                if(i == 0 && (j>0 && j < cols-1)){
                    // down
                    if(map[i+1][j] == current){
                        addToAdjList(j + i*cols, j + (i+1)*cols, adjList);
                    }
                    // left
                    if(map[i][j-1] == current){
                        addToAdjList(j + i*cols, j - 1 + i*cols, adjList);
                    }
                    // right
                    if(map[i][j+1] == current){
                        addToAdjList(j + i*cols, j + 1 + i*cols, adjList);
                    }
                }
                

                // left col
                if((i > 0 && i < rows-1) && j == 0){
                    // down
                    if(map[i+1][j] == current){
                        addToAdjList(j + i*cols, j + (i+1)*cols, adjList);
                    }
                    // up
                    if(map[i-1][j] == current){
                        addToAdjList(j + i*cols, j + (i-1)*cols, adjList);
                    }
                    // right
                    if(map[i][j+1] == current){
                        addToAdjList(j + i*cols, j + 1 + i*cols, adjList);
                    }
                }

                // bottom left
                if(i==rows-1 && j == 0){
                    // up
                    if(map[i-1][j] == current){
                        addToAdjList(j + i*cols, j + (i-1)*cols, adjList);
                    }
                    // right
                    if(map[i][j+1] == current){
                        addToAdjList(j + i*cols, j + 1 + i*cols, adjList);
                    }
                }

                // bottom row 
                if(i == rows-1 && (j>0 && j < cols-1)){
                    // up
                    if(map[i-1][j] == current){
                        addToAdjList(j + i*cols, j + (i-1)*cols, adjList);
                    }
                    // left
                    if(map[i][j-1] == current){
                        addToAdjList(j + i*cols, j - 1 + i*cols, adjList);
                    }
                    // right
                    if(map[i][j+1] == current){
                        addToAdjList(j + i*cols, j + 1 + i*cols, adjList);
                    }
                }

                // bottom right 
                if(i == rows-1 && j == cols-1){
                    // up
                    if(map[i-1][j] == current){
                        addToAdjList(j + i*cols, j + (i-1)*cols, adjList);
                    }
                    // left
                    if(map[i][j-1] == current){
                        addToAdjList(j + i*cols, j - 1 + i*cols, adjList);
                    }
                }

                // top right
                if(i == 0 && j == cols-1){
                    // down
                    if(map[i+1][j] == current){
                        addToAdjList(j + i*cols, j + (i+1)*cols, adjList);
                    }
                    // left
                    if(map[i][j-1] == current){
                        addToAdjList(j + i*cols, j - 1 + i*cols, adjList);
                    }
                }

                // bottom row 
                if((i > 0 && i < rows-1) && j == cols-1){
                    // up
                    if(map[i-1][j] == current){
                        addToAdjList(j + i*cols, j + (i-1)*cols, adjList);
                    }
                    // left
                    if(map[i][j-1] == current){
                        addToAdjList(j + i*cols, j - 1 + i*cols, adjList);
                    }
                    // down
                    if(map[i+1][j] == current){
                        addToAdjList(j + i*cols, j + (i+1)*cols, adjList);
                    }
                }
            }

            

        }
    }
}

void printAdjList(std::vector<std::vector<int>> adjList){
    for(int i = 0; i < adjList.size(); i++){
        outFile << i << ": ";
        for(int j = 0; j < adjList[i].size(); j++){

            outFile << adjList[i][j] << ", ";
        }
        outFile << std::endl;
    }
}



// ----------------------------------------------------------------------------------------------------
// CHECKING THE START AND STOP LOCS
// ----------------------------------------------------------------------------------------------------

bool checkLocs(std::vector<int> &paths, int &rows, int &cols){
    bool row =  true;
    for(int locs : paths ){
        if(row){
            if (locs > rows){
                return false;
            }
        } else {
            if (locs > cols){
                return false;
            }
        }
        row = !row;
    }
    return true;
}


// ----------------------------------------------------------------------------------------------------
// SCC (more like cc, bc if connected w it then it connected w u -- was gonna do Kosarajus but dont think that I need to) MORE: REDO WITH IT AS A NODE MAKES SEARCH QUICKER SO DONT HAVE GO THROUGH ALL
// ----------------------------------------------------------------------------------------------------

/*
std::vector<std::vector<int>> reverseG(int rows, int cols, std::vector<std::vector<int>> adjList){
    std::vector<std::vector<int>> reverseAdjList(rows*cols);
    for(int i = 0; i < adjList.size(); i++){
        for(int j = 0; j < adjList[i].size(); j++){
            std::cout << adjList[i][j] << ", ";
        }
        std::cout << std::endl;
    }

}*/

// LATEST ISSUE: SOMETHING IS WRONG THE VISITED SAME NODE APPEARING MULTIPLED TIMES IN THE SAME SCC (including itself)
// SOME HOW SOME NODES HAVE A LOT OF NEIGHBORS
void exploreAndUpdate(int i, std::vector<std::vector<int>> adjList, std::vector<int> &neighbors, std::vector<std::vector<int>> &sccs, std::vector<bool> &visited, int sccNumber){
    outFile << "\n current node" << i << "\n";

    visited[i] = true; 
    outFile << "ALL NEIGHBORS: ";
    for(int j = 0; j < neighbors.size(); j++){
        if(visited[neighbors[j]] == true){
            outFile << "|" <<neighbors[j] << "|, ";

        } else {
        outFile << neighbors[j] << ", ";
        }
    }
    outFile << std::endl;
    // neighbor number is not correct ()
    for(int j = 0; j < neighbors.size(); j++){
        if(visited[neighbors[j]] == false){
            outFile << " neighbors[i]" << neighbors[j]<< std::endl;
            sccs.back().push_back(neighbors[j]); 
            
            exploreAndUpdate(neighbors[j], adjList, adjList[neighbors[j]], sccs, visited, sccNumber);
        }
    }
}

std::vector<std::vector<int>> sccs(int rows, int cols, std::vector<std::vector<int>> &adjList){
    outFile<<"START OF SCCS-------------------------------------------------------------------------------------------------------------------------------------------- \n";
    std::vector<bool> visited(rows*cols, false);
    std::vector<std::vector<int>> sccs;
    int sccNumber = -1;
    for(int i = 0; i < visited.size(); i++){
        outFile<<std::endl;
        if(!visited[i]) {
            sccNumber++;
            sccs.push_back({i});
            outFile << " current sccNumber" << sccNumber;
            
            exploreAndUpdate(i, adjList,adjList[i], sccs, visited, sccNumber);
        }
    }
    outFile<<"-------------------------------------------------------------------------------------------------------------------------------------------- \n";
    return sccs;
}



int main() {


    // get the rows and cols
    int rows, cols;
    std::cin >> rows >> cols;
    
    // create the 2D vector
    std::vector<std::vector<int>> map(rows, std::vector<int>(cols));
    // populate the 2D vector with the map input
    getMap(rows, cols, map);

    
    // get the adjacency list from the map
    std::vector<std::vector<int>> adjList(rows * cols);
    getAdjList(rows, cols, map, adjList);
    
    outFile << std::endl;
    printAdjList(adjList);

    
    // get the number of paths to check
    int numPathChecks;
    std::cin >> numPathChecks;

    std::vector<int> paths;
    int inputs;
    for(int i = 0; i < numPathChecks; i++){
        std::cin >> inputs;
        paths.push_back(inputs);
    }

    if(!checkLocs(paths, rows, cols)){
        std::cerr << "invalid inputs";
        std::exit(1);
    } else {
        outFile << "valid locs";
    }

    std::vector<std::vector<int>> sccsList;
    sccsList = sccs(rows, cols, adjList); // cuasing seg fault

    printAdjList(sccsList);

    


    return 0;
}