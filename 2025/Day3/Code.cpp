#include <fstream>
#include<iostream>
#include<vector>

using ulli = unsigned long long int;

int findLargestElementPosInRange(const std::vector<int>& data, int start, int end)
{

    if(start < 0 || end > data.size())
    {
        return -1;
    }
    int largestIdx = start;
    for(int i = start ; i < end; i++)
    {
        if(data[largestIdx] < data[i] )
        {
            largestIdx = i;
        }
    }

    return largestIdx;
}

int part1Algorithm(const std::vector<int>& data)
{   
    // std::cout <<"Running part 1 algorithm" <<std::endl;
    int largestIdx = findLargestElementPosInRange(data, 0,data.size()-1);
    int secondLargestIdx = findLargestElementPosInRange(data, largestIdx+1, data.size());

    return data[largestIdx]*10 + data[secondLargestIdx];
}

ulli part2Algorithm(const std::vector<int>& data, const int& size)
{
    std::cout <<"Running part 2 algorithm" <<std::endl;
    std::vector<ulli> indices{}; indices.resize(size+1,-1);
    
    for(int i=0; i<size; i++)
    {
        indices[i+1] = findLargestElementPosInRange(data, indices[i]+1,data.size() - size +i+ 1);
    }

    ulli retVal = 0;
    for(int i = 1; i<=size; i++)
    {
        retVal += ulli(round(pow(10,size - i )* data[indices[i]]));
    }
    return retVal;
}

void stringDataToVector(std::vector<int>& output,const std::string& input)
{
    for(int i=0; input[i]!='\0'; i++)
    {
        output.push_back(input[i] - 0x30);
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
    ulli part2Answer = 0;
    while(std::getline(inputFile,line))
    {
        //Read the data 
        // convert to vector
        std::vector<int> batteries{};
        std::cout << "Parsing data to array"<<std::endl;
        stringDataToVector(batteries, line);
        // pass the vector to the algorithm to check the logic
        part1Answer += part2Algorithm(batteries,2);

        ulli bankJoltage = part2Algorithm(batteries,12);
        std::cout << "Bank Joltage: " << bankJoltage<<std::endl;
        part2Answer += bankJoltage;


    }

    std::cout << "Part1 Sum : " << part1Answer <<std::endl;
    std::cout << "Part2 Sum : " << part2Answer <<std::endl;

    return 0;
}