#include<string>
#include<fstream>
#include<iostream>

constexpr char ALIVE {'@'};
constexpr char DEAD  {'.'};
constexpr char GOING_TO_DIE {'X'};
constexpr int BORDER_SIZE {1};
constexpr int SURVIVAL_CONSTANT {4};

int isAlive(char input)
{
    return 1 ? input == ALIVE : 0;
}

void printGrid(const std::vector<std::string>& grid)
{
    for(auto iter = grid.begin(); iter != grid.end(); iter++)
    {
        std::cout << *iter <<std::endl;
    }
}

void generateFromOutputGrid(std::vector<std::string>& inputGrid, std::vector<std::string>& outputGrid)
{
    for(auto i = BORDER_SIZE; i < outputGrid.size()-BORDER_SIZE; i++)
    {
        for(auto j=BORDER_SIZE; j<outputGrid[i].size() - BORDER_SIZE;j++)
        {
            if(outputGrid[i][j] == GOING_TO_DIE)
            {
                inputGrid[i][j] = DEAD;
            }
        }
    }
}

bool canLive(const std::vector<std::string>& inputGrid, int x, int y)
{
    int numAlive = 0;
    bool status = false;
    
    numAlive += isAlive(inputGrid[x-1][y-1]);
    numAlive += isAlive(inputGrid[x][y-1]);
    numAlive += isAlive(inputGrid[x+1][y-1]);

    numAlive += isAlive(inputGrid[x-1][y+1]);
    numAlive += isAlive(inputGrid[x][y+1]);
    numAlive += isAlive(inputGrid[x+1][y+1]);

    numAlive += isAlive(inputGrid[x-1][y]);
    numAlive += isAlive(inputGrid[x+1][y]);

    // std::cout<<numAlive <<std::endl;

    if(numAlive >= SURVIVAL_CONSTANT)
    {
        status = true;
    }
    return status;
}

int simulateLife(std::vector<std::string>& inputGrid, std::vector<std::string>& outputGrid, int iter = -1)
{
    int count = 0;
    int cycle = 0 ? iter > -1 : iter - 1;
    bool noDeath = false; 
    // std::cout << cycle << " "<<iter <<std::endl;
    // do no iterate further if no death is going to occur
    while(cycle < iter && noDeath == false){
        std::cout << "Simulating life On " <<std::endl;
        printGrid(outputGrid);
        // make inputGrid = ouptut grid
        generateFromOutputGrid(inputGrid,outputGrid);
       
        noDeath = true;
        for(auto i = BORDER_SIZE; i < inputGrid.size()-BORDER_SIZE; i++)
        {
            for(auto j=BORDER_SIZE; j<inputGrid[i].size() - BORDER_SIZE;j++)
            {
                if(isAlive(inputGrid[i][j]) && !canLive(inputGrid, i,j))
                {
                    outputGrid[i][j] = GOING_TO_DIE;
                    count++;
                    noDeath = false;
                }
                else
                {
                    outputGrid[i][j] = inputGrid[i][j];
                }
            }
        }
        if(iter >= 0)
        {
            cycle++;
        }
    }
    return count;
}

void addLineToGrid(std::vector<std::string>& inputGrid, std::string line)
{
    int vectorLastElem = inputGrid.size() -1;
    int idx = BORDER_SIZE;
    for(auto chrIter = line.begin(); chrIter != line.end(); chrIter++)
    {
        if(idx > inputGrid[vectorLastElem].size())
        {   
            break;
        }
        
        if(inputGrid[vectorLastElem][idx] != (*chrIter))
        {
            inputGrid[vectorLastElem][idx] = (*chrIter);
        }
        idx++;
    }
}

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        return 1;
    }

    std::string filename = argv[1];

    std::ifstream inputFile(filename);

    if(!inputFile.is_open())
    {
        std::cerr << "Error:: Unable to open file"<<std::endl;
        return 1;
    }

    std::string line;
    int part1Answer = 0;
    std::vector<std::string> inputGrid;
    std::vector<std::string> outputGrid;
    std::getline(inputFile,line);

    int rowLength = line.length()+BORDER_SIZE*2;
    std::string raw_data (rowLength,DEAD);
    for(int i = 0; i<BORDER_SIZE; i++)
    {
        inputGrid.push_back(raw_data);
        outputGrid.push_back(raw_data);
    }

    inputGrid.push_back(raw_data);
    outputGrid.push_back(raw_data);
    addLineToGrid(inputGrid,line);
    addLineToGrid(outputGrid,line);


    while(std::getline(inputFile,line))
    {
        //Read the data 
        // convert to vector
        inputGrid.push_back(raw_data);
        outputGrid.push_back(raw_data);

        addLineToGrid(inputGrid,line);
        addLineToGrid(outputGrid,line);

    }

    for(int i = 0; i<BORDER_SIZE; i++)
    {
        inputGrid.push_back(raw_data);
        outputGrid.push_back(raw_data);

    }
    std::cout <<"INPUT GRID" << std::endl;
    printGrid(inputGrid);
    std::cout <<"OUPTUT Grid Before process"<<std::endl;
    printGrid(outputGrid);
    std::cout<<std::endl;

    // part1Answer = simulateLife(inputGrid,outputGrid,1);
    // std::cout << "Part 1 Answer: " << part1Answer<<std::endl;

    //1739 is too high

    int part2Answer = simulateLife(inputGrid, outputGrid);
    std::cout<<"Part 2 Answer: " << part2Answer + part1Answer<<std::endl;
    //7067 too low

    return 0;
}