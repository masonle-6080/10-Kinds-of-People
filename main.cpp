#include <iostream>
#include <vector>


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
            std::cout << "ch: " << ch <<std::endl;
            std::cout << "map: " << map[i][j];
        }
    }
    std::cout << std::endl;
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
            
            std::cout << i << j;
            int current = map[i][j]; // current node
            std::cout << "CURRENT: " << current  << "|TROMATO" << map[0][0] << map[0][1] << map[0][2] << map[0][3];

            //NOTE: CORNERS DONT ALWAYS NEED TO BE RAN(EX TOP RIGHT WHEN NUMBER OF COLS IS ODD AND START AT COL 0 BUT DOESNT RLLY MATTER)

            //Edge: if only one row or col
            if(rows == 1){
                // top left
                if(i == 0 && j == 0){
                    // right
                    std::cout << "idfasgh";
                    std::cout << "map[i][j+1]: " << map[i][j+1] << "current: " << current;
                    if(map[i][j+1] == current){
                        std::cout << "top left: " << j + i*cols << ", " << j + 1 + i*cols << std::endl;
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
        std::cout << i << ": ";
        for(int j = 0; j < adjList[i].size(); j++){
            std::cout << adjList[i][j] << ", ";
        }
        std::cout << std::endl;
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
// SCC (more like cc, bc if connected w it then it connected w u -- was gonna do Kosarajus but dont think that I need to)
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

void exploreAndUpdate(int i, std::vector<std::vector<int>> adjList, std::vector<int> &neighbors, std::vector<std::vector<int>> &sccs, std::vector<bool> &visited, int sccNumber){
    visited[i] = true;
    // neighbor number is not correct
    for(int i = 0; i < neighbors.size(); i++){
        std::cout << " neighbors[i]" << neighbors[i]<< std::endl;
        sccs[sccNumber].push_back(neighbors[i]); //SEG FAULT
        if(visited[neighbors[i]] == false){
            exploreAndUpdate(neighbors[i], adjList, adjList[neighbors[i]], sccs, visited, sccNumber);
        }
    }
}

std::vector<std::vector<int>> sccs(int rows, int cols, std::vector<std::vector<int>> &adjList){
    std::cout<<"START OF SCCS-------------------------------------------------------------------------------------------------------------------------------------------- \n";
    std::vector<bool> visited(rows*cols, false);
    std::vector<std::vector<int>> sccs(rows*cols);
    int sccNumber = -1;
    for(int i = 0; i < visited.size(); i++){
        std::cout<<std::endl;
        if(!visited[i]) {
            std::cout << "current node" << i;
            sccNumber++;
            std::cout << " current sccNumber" << sccNumber;

            exploreAndUpdate(i, adjList,adjList[i], sccs, visited, sccNumber);
        }
    }
    std::cout<<"--------------------------------------------------------------------------------------------------------------------------------------------";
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
    
    std::cout << std::endl;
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
        std::cout << "valid locs";
    }

    std::vector<std::vector<int>> sccsList;
    sccsList = sccs(rows, cols, adjList); // cuasing seg fault

    printAdjList(sccsList);
    

    return 0;
}